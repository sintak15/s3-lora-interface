"""Export Fit20 front/back/internal carrier; preserve the existing Fit18 pocket.

Print outputs are staged in build/ until all solid and interference checks pass.
The unchanged pocket and its source are hashed before and after the operation.
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess

from clean_enclosure_stl import clean
from layout_enclosure_plate import bounds, read_triangles, validate

ROOT = Path(__file__).resolve().parents[1]
FOLDER = ROOT / 'hardware/enclosure'
SOURCE = FOLDER / 'enclosure_handheld_fit20_top_cyd.scad'
WORK = ROOT / 'build/handheld-fit20'
PARTS = {'front': 'handheld-fit20-front.stl', 'back': 'handheld-fit20-back.stl',
         'carrier': 'handheld-fit20-carrier.stl'}
CHECKS = ['hardware-check', 'joint-check', 'cable-check', 'pocket-interface-check']
DEPENDENCIES = [SOURCE,
    FOLDER / 'enclosure_rear_power_pocket_fit19_rotated_back.scad',
    FOLDER / 'enclosure_rear_power_pocket_fit18_lightweight.scad',
    FOLDER / 'rear-power-pocket-fit18-battery.stl']


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--openscad', default=shutil.which('openscad.com') or
        str(Path(os.environ.get('ProgramFiles', 'C:/Program Files')) / 'OpenSCAD/openscad.com'))
    parser.add_argument('--preview', action='store_true')
    args = parser.parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    hashes = {p.name: digest(p) for p in DEPENDENCIES}

    def render(part):
        target = WORK / (part + '.stl')
        target.unlink(missing_ok=True)
        result = subprocess.run([args.openscad, '--hardwarnings', '--export-format', 'binstl',
            '-D', f'part="{part}"', '-o', str(target), str(SOURCE)], capture_output=True, text=True)
        log = result.stdout + result.stderr
        (WORK / (part + '.log')).write_text(log, encoding='utf-8')
        if 'WARNING:' in log or 'ERROR:' in log:
            raise RuntimeError(f'{part}: inspect OpenSCAD log in {WORK}')
        if part in CHECKS:
            if 'Current top level object is empty' not in log:
                raise RuntimeError(f'{part}: expected an empty intersection; inspect {target}')
            print(f'{part}: empty, passed', flush=True)
            return part, {'empty': True}
        if result.returncode or not target.is_file():
            raise RuntimeError(f'{part}: export failed')
        clean(target)
        triangles = read_triangles(target)
        bodies = validate(triangles, 1)
        low, high = bounds(triangles)
        if min(low) < -0.001:
            raise RuntimeError(f'{part}: outside print origin')
        report = dict(part=part, filename=PARTS[part], dependencies_sha256=hashes,
            sha256=digest(target), triangles=len(triangles), connected_components=1,
            closed_consistently_wound=True, bounds_mm=[low, high],
            size_mm=[round(high[i] - low[i], 4) for i in range(3)], bodies=bodies,
            case_mm=[104, 124, 32], maximum_depth_mm=57.5,
            cyd_xy_mm=[27, 24], cyd_move_from_v4_mm=[20, 13], cyd_hole_pitch_mm=[42, 78],
            lower_front_margin_to_screen_mm=31.87, cyd_pcb_seat_mm=5.7,
            heltec_envelope_mm=[25.7, 52, 15.3], heltec_rear_clearance_mm=1.6,
            gps_receiver_provisional_envelope_mm=[36.58, 25.93, 11.15],
            patch_faces='top (+Y)',
            unchanged_pocket='rear-power-pocket-fit18-battery.stl',
            pocket_position_changed=False, pocket_rotation_deg=180,
            pocket_holes_mm=[[89.4,115.4],[8.6,115.4],[82.4,29.6],[21.6,29.6]],
            pocket_back_holes_mm=3.2, pocket_post_pilots_mm=2.5,
            physical_fit_verified=False, max_in_pocket_position_not_remodeled=True)
        print(f'{part}: one closed solid on bed', flush=True)
        return part, report

    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        results = dict(pool.map(render, [*PARTS, *CHECKS]))
    if any(digest(p) != hashes[p.name] for p in DEPENDENCIES):
        raise RuntimeError('A source or preserved pocket changed during export')
    checks = {part.replace('-', '_') + '_empty': results[part]['empty'] for part in CHECKS}
    for part, filename in PARTS.items():
        shutil.copyfile(WORK / (part + '.stl'), FOLDER / filename)
        report = {**results[part], **checks, 'interference_tolerance_mm': 0.02}
        (FOLDER / filename).with_suffix('.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    if args.preview:
        image_dir = ROOT / 'docs/images'
        views = [('front-view', '52,62,-280,52,62,12', '1100,1300'),
                 ('internal', '145,-160,230,52,62,17', '1200,1300'),
                 ('exploded', '112,-140,340,112,62,16', '2000,900')]
        for part, camera, size in views:
            target = image_dir / f'handheld-fit20-{part}.png'
            result = subprocess.run([args.openscad, '--hardwarnings', '--imgsize', size,
                '--colorscheme', 'Tomorrow', '--projection', 'o', '--viewall', '--autocenter',
                '--camera', camera, '-D', f'part="{part}"', '-o', str(target), str(SOURCE)],
                capture_output=True, text=True)
            log = result.stdout + result.stderr
            (WORK / (part + '-preview.log')).write_text(log, encoding='utf-8')
            if result.returncode or 'WARNING:' in log or 'ERROR:' in log:
                raise RuntimeError(f'Preview failed: {part}')
            print(f'Preview: {target.name}', flush=True)
    print('Fit20 exported. Existing pocket unchanged. Physical fit remains unverified.')


if __name__ == '__main__':
    main()
