"""Export the matched Fit18 back and power/18650 pocket after mesh/fit checks."""
import concurrent.futures
import hashlib
import json
from pathlib import Path
import shutil
import subprocess

from clean_enclosure_stl import clean
from layout_enclosure_plate import bounds, read_triangles, validate

ROOT = Path(__file__).resolve().parents[1]
FOLDER = ROOT / 'hardware/enclosure'
SOURCE = FOLDER / 'enclosure_rear_power_pocket_fit18_lightweight.scad'
WORK = ROOT / 'build/power-pocket-fit18'
SCAD = shutil.which('openscad.com') or 'C:/Program Files/OpenSCAD/openscad.com'
PARTS = {'shell': 'rear-power-pocket-fit18-main.stl',
         'cup': 'rear-power-pocket-fit18-battery.stl'}


def main():
    WORK.mkdir(parents=True, exist_ok=True)
    source_hash = hashlib.sha256(SOURCE.read_bytes()).hexdigest()

    def render(part):
        target = WORK / (part + '.stl')
        target.unlink(missing_ok=True)
        result = subprocess.run([SCAD, '--hardwarnings', '--export-format', 'binstl',
                                 '-D', f'part="{part}"', '-o', str(target), str(SOURCE)],
                                capture_output=True, text=True)
        log = result.stdout + result.stderr
        (WORK / (part + '.log')).write_text(log, encoding='utf-8')
        if 'WARNING:' in log or 'ERROR:' in log:
            raise RuntimeError(f'{part}: OpenSCAD warning/error; inspect {WORK}')
        if part not in PARTS:
            if 'Current top level object is empty' not in log:
                raise RuntimeError(f'{part}: intersection must be empty')
            print(f'{part}: empty, passed', flush=True)
            return part, None
        if result.returncode or not target.exists():
            raise RuntimeError(f'{part}: export failed')
        clean(target)
        triangles = read_triangles(target)
        bodies = validate(triangles, 1)
        low, high = bounds(triangles)
        if min(low) < -0.001:
            raise RuntimeError(f'{part}: outside print origin')
        report = dict(part=part, filename=PARTS[part], source=SOURCE.name,
                      source_sha256=source_hash,
                      sha256=hashlib.sha256(target.read_bytes()).hexdigest(),
                      triangles=len(triangles), closed_edges=True,
                      connected_components=1, bounds_mm=[low, high], bodies=bodies,
                      size_mm=[round(high[i]-low[i], 4) for i in range(3)],
                      cavity_mm=[80, 76], pocket_projection_mm=25.5,
                      maximum_depth_mm=57.5, holder_reserve_mm=[76.4, 22.6, 20.9],
                      holder_on_floor=True, holder_support_ledges=False,
                      power_ledge_mm=[8, 34, 5],
                      board_end_bearing_mm=[3, 3], holder_end_clearance_mm=[1.8, 1.8], usb_window_mm=[13, 12.9], usb_open_at_rim=True,
                      usb_lower_fill_mm=11, usb_upper_fill_mm=0,
                      switch_slot_mm=[14.3, 8.85], switch_wall='high X',
                      switch_center_y_mm=74.5, pocket_screws=4,
                      pocket_screw_centres_mm=[[14.6,28.6],[95.4,28.6],[21.6,114.4],[82.4,114.4]],
                      usb_cable_approach_mm=[30,20,14], lower_post_usb_approach_gap_mm=0.5,
                      pocket_post_bore_mm=2.5, back_clearance_hole_mm=3.2,
                      middle_mounts_removed=True,
                      physical_fit_verified=False)
        baseline_name = 'rear-power-pocket-fit17-' + ('main' if part == 'shell' else 'battery') + '.json'
        baseline = json.loads((FOLDER / baseline_name).read_text(encoding='utf-8'))
        baseline_volume = sum(body['volume_mm3'] for body in baseline['bodies'])
        new_volume = sum(body['volume_mm3'] for body in bodies)
        if new_volume >= baseline_volume:
            raise RuntimeError(f'{part}: no material reduction')
        report.update(minimum_relieved_wall_mm=1.6, floor_mm=1.6,
                      nominal_wall_mm=2.4, baseline_filename=baseline_name,
                      baseline_volume_mm3=baseline_volume,
                      solid_volume_reduction_percent=round(100*(baseline_volume-new_volume)/baseline_volume,2),
                      print_time_verified=False)
        print(f'{part}: one closed solid; {report["solid_volume_reduction_percent"]}% less solid volume', flush=True)
        return part, report

    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        reports = dict(pool.map(render, [*PARTS, 'interference', 'fit-check', 'cable-check']))
    if hashlib.sha256(SOURCE.read_bytes()).hexdigest() != source_hash:
        raise RuntimeError('Source changed during export')
    for part, filename in PARTS.items():
        report = reports[part]
        report.update(shell_intersection_empty=True, hardware_intersection_empty=True,
                      cable_approach_intersection_empty=True,
                      interference_tolerance_mm=0.02)
        shutil.copyfile(WORK / (part + '.stl'), FOLDER / filename)
        (FOLDER / filename).with_suffix('.json').write_text(
            json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print('Fit18 matched back/pocket exported. Physical trial fitting remains necessary.')


if __name__ == '__main__':
    main()
