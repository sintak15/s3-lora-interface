"""Export the Fit19 rotated-hole back; retain the original Fit18 pocket STL."""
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
SOURCE = FOLDER / 'enclosure_rear_power_pocket_fit19_rotated_back.scad'
WORK = ROOT / 'build/power-pocket-fit19'
SCAD = shutil.which('openscad.com') or 'C:/Program Files/OpenSCAD/openscad.com'
OUTPUT = FOLDER / 'rear-power-pocket-fit19-main.stl'


def main():
    WORK.mkdir(parents=True, exist_ok=True)
    source_hash = hashlib.sha256(SOURCE.read_bytes()).hexdigest()
    pocket = FOLDER / 'rear-power-pocket-fit18-battery.stl'
    pocket_hash = hashlib.sha256(pocket.read_bytes()).hexdigest()

    def render(part):
        target = WORK / (part + '.stl')
        target.unlink(missing_ok=True)
        result = subprocess.run([SCAD, '--hardwarnings', '--export-format', 'binstl',
                                 '-D', f'part="{part}"', '-o', str(target), str(SOURCE)],
                                capture_output=True, text=True)
        log = result.stdout + result.stderr
        (WORK / (part + '.log')).write_text(log, encoding='utf-8')
        if 'WARNING:' in log or 'ERROR:' in log:
            raise RuntimeError(f'{part}: inspect OpenSCAD log in {WORK}')
        if part != 'shell':
            if 'Current top level object is empty' not in log:
                raise RuntimeError(f'{part}: check must be empty')
            print(f'{part}: empty, passed', flush=True)
            return None
        if result.returncode or not target.exists():
            raise RuntimeError('Back export failed')
        clean(target)
        triangles = read_triangles(target)
        bodies = validate(triangles, 1)
        low, high = bounds(triangles)
        if min(low) < -0.001:
            raise RuntimeError('Back is outside print origin')
        return dict(part='back', filename=OUTPUT.name, source=SOURCE.name,
                    source_sha256=source_hash, sha256=hashlib.sha256(target.read_bytes()).hexdigest(),
                    triangles=len(triangles), connected_components=1, closed_edges=True,
                    bounds_mm=[low, high], size_mm=[round(high[i]-low[i], 4) for i in range(3)],
                    bodies=bodies, hole_pattern_rotation_deg=180,
                    hole_pattern_center_mm=[52,72], back_clearance_hole_mm=3.2,
                    back_hole_centres_mm=[[89.4,115.4],[8.6,115.4],[82.4,29.6],[21.6,29.6]],
                    unchanged_pocket=pocket.name, unchanged_pocket_sha256=pocket_hash,
                    checked_pocket_orientation_deg=180, physical_fit_verified=False)

    parts = ['shell', 'interference', 'fit-check', 'cable-check', 'hole-check', 'old-hole-check']
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        results = list(pool.map(render, parts))
    if hashlib.sha256(SOURCE.read_bytes()).hexdigest() != source_hash:
        raise RuntimeError('Source changed during export')
    if hashlib.sha256(pocket.read_bytes()).hexdigest() != pocket_hash:
        raise RuntimeError('Existing pocket was modified')
    report = results[0]
    report.update(shell_intersection_empty=True, hardware_intersection_empty=True,
                  cable_approach_intersection_empty=True, new_holes_clear=True,
                  old_holes_filled=True, check_tolerance_mm=0.02)
    shutil.copyfile(WORK / 'shell.stl', OUTPUT)
    OUTPUT.with_suffix('.json').write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')
    print('Fit19 back exported; existing Fit18 pocket STL unchanged.')


if __name__ == '__main__':
    main()
