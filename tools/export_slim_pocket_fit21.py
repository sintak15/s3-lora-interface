"""Export/check a separate narrow battery, MAX and power-board pocket concept.

The existing pocket and Fit20 case remain unchanged. This does not produce
a compatible main back; the narrow main enclosure remains a layout target.
"""
import argparse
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
SOURCE = FOLDER / 'enclosure_slim_power_pocket_fit21.scad'
WORK = ROOT / 'build/slim-pocket-fit21'
OUTPUT = FOLDER / 'slim-power-pocket-fit21.stl'
PRESERVE = [FOLDER / 'rear-power-pocket-fit18-battery.stl',
            FOLDER / 'enclosure_rear_power_pocket_fit18_lightweight.scad',
            FOLDER / 'handheld-fit20-front.stl', FOLDER / 'handheld-fit20-back.stl',
            FOLDER / 'enclosure_handheld_fit20_top_cyd.scad']
CHECKS = ['hardware-check', 'cable-check', 'screw-check']


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def diagram(target):
    # Dimensioned plan of the same envelopes as the SCAD; no physical-fit claim.
    scale = 6
    ox, oy = 140, 180
    def xy(x, y):
        return ox + x * scale, oy + (112 - y) * scale
    def rect(x, y, w, h, color, label, vertical=False):
        px, py = xy(x, y + h)
        cx, cy = xy(x + w / 2, y + h / 2)
        rotation = f' transform="rotate(-90 {cx} {cy})"' if vertical else ''
        return (f'<rect x="{px}" y="{py}" width="{w*scale}" height="{h*scale}" '
                f'rx="3" fill="{color}"/>'
                f'<text x="{cx}" y="{cy}" fill="white" text-anchor="middle" '
                f'dominant-baseline="middle" font-size="16" font-weight="600"{rotation}>{label}</text>')
    items = []
    items.append('<svg xmlns="http://www.w3.org/2000/svg" width="760" height="1060" viewBox="0 0 760 1060">')
    items.append('<rect width="760" height="1060" fill="#f7f9fb"/><g font-family="Segoe UI,Arial,sans-serif" fill="#20303f">')
    items.append('<text x="46" y="48" font-size="27" font-weight="700">Fit21 · narrower pocket concept</text>')
    items.append('<text x="46" y="79" font-size="17">66 × 112 × 25.5 mm · existing holder and intact power board</text>')
    # Dashed outline is a proposed case footprint, not an exported case.
    items.append(f'<rect x="{ox-30}" y="{oy-36}" width="456" height="744" rx="32" '
                 'fill="none" stroke="#8e9dab" stroke-width="2" stroke-dasharray="8 6"/>')
    items.append(f'<rect x="{ox}" y="{oy}" width="396" height="672" rx="24" fill="#dbe3e9" stroke="#54697b" stroke-width="2"/>')
    for args in [(4.2,9,30,70,'#238343','POWER · 30 × 70',True),
                 (39.2,9,22.6,76.4,'#aa497f','18650 HOLDER · 22.6 × 76.4',True),
                 (8.2,84,25.45,20.4,'#167c90','MAX',False),
                 (51.6,86.5,12,18,'#98542b','SWITCH',True)]:
        items.append(rect(*args))
    for x,y in [(3.5,3.5),(62.5,3.5),(3.5,108.5),(62.5,108.5)]:
        cx,cy=xy(x,y)
        items.append(f'<circle cx="{cx}" cy="{cy}" r="21" fill="none" stroke="#54697b" stroke-width="2"/>')
        items.append(f'<circle cx="{cx}" cy="{cy}" r="7.5" fill="#f7f9fb" stroke="#54697b" stroke-width="1.5"/>')
    # USB remains on the board's long side after the board rotates in-plane.
    ux,uy=xy(0,19.6)
    items.append(f'<path d="M {ux} {uy-39} V {uy+39}" stroke="#0676cb" stroke-width="7"/>')
    items.append(f'<path d="M {ux-15} {uy} H 55 M 55 {uy} l 10 -6 M 55 {uy} l 10 6" fill="none" stroke="#0676cb" stroke-width="2"/>')
    items.append(f'<text x="24" y="{uy-15}" font-size="16" fill="#0676cb">USB-C</text>')
    items.append(f'<path d="M {ox} 122 H {ox+396} M {ox} 115 V 135 M {ox+396} 115 V 135" stroke="#20303f" fill="none"/>')
    items.append('<text x="338" y="113" text-anchor="middle" font-size="18">66 mm</text>')
    items.append(f'<path d="M 585 {oy} V {oy+672} M 578 {oy} H 592 M 578 {oy+672} H 592" stroke="#20303f" fill="none"/>')
    items.append('<text x="615" y="516" text-anchor="middle" transform="rotate(-90 615 516)" font-size="18">112 mm</text>')
    items.append('<text x="46" y="934" font-size="17">Dashed outline: proposed 76 × 124 mm main case.</text>')
    items.append('<text x="46" y="964" font-size="17">Battery on floor · PCB on 5 mm ledges · 5 mm lane gap.</text>')
    items.append('<text x="46" y="994" font-size="17">Four internal M3 pilot posts; matching back still required.</text>')
    items.append('<text x="46" y="1024" font-size="15" fill="#607383">Component reserves shown. Confirm actual ports, pins and wire bends.</text>')
    items.append('</g></svg>')
    target.write_text('\n'.join(items)+'\n', encoding='utf-8')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--openscad', default=shutil.which('openscad.com') or 'C:/Program Files/OpenSCAD/openscad.com')
    args=parser.parse_args()
    WORK.mkdir(parents=True,exist_ok=True)
    source_hash=digest(SOURCE)
    saved={p.name:digest(p) for p in PRESERVE}

    def render(part):
        target=WORK/(part+'.stl');target.unlink(missing_ok=True)
        result=subprocess.run([args.openscad,'--hardwarnings','--export-format','binstl',
            '-D',f'part="{part}"','-o',str(target),str(SOURCE)],capture_output=True,text=True)
        log=result.stdout+result.stderr
        (WORK/(part+'.log')).write_text(log,encoding='utf-8')
        if 'WARNING:' in log or 'ERROR:' in log:raise RuntimeError(f'{part}: inspect log in {WORK}')
        if part in CHECKS:
            if 'Current top level object is empty' not in log:
                raise RuntimeError(f'{part}: expected empty intersection; inspect {target}')
            print(f'{part}: empty, passed',flush=True)
            return part,True
        if result.returncode or not target.exists():raise RuntimeError('Pocket export failed')
        clean(target);triangles=read_triangles(target);bodies=validate(triangles,1)
        low,high=bounds(triangles);size=[round(high[i]-low[i],4) for i in range(3)]
        if min(low)<-0.001 or size!=[66,112,25.5]:raise RuntimeError(f'Unexpected bounds: {low}, {high}')
        return part,dict(triangles=len(triangles),bounds_mm=[low,high],size_mm=size,bodies=bodies)

    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        results=dict(pool.map(render,['pocket',*CHECKS]))
    if digest(SOURCE)!=source_hash or any(digest(p)!=saved[p.name] for p in PRESERVE):
        raise RuntimeError('Source or preserved design changed during export')
    shutil.copyfile(WORK/'pocket.stl',OUTPUT)
    old=json.loads((FOLDER/'rear-power-pocket-fit18-battery.json').read_text())
    report={**results['pocket'],'filename':OUTPUT.name,'source':SOURCE.name,'source_sha256':source_hash,
        'sha256':digest(OUTPUT),'closed_consistently_wound':True,'connected_components':1,
        **{name.replace('-','_')+'_empty':results[name] for name in CHECKS},
        'check_tolerance_mm':0.02,'preserved_sha256':saved,
        'old_pocket_footprint_mm':old['size_mm'][:2],
        'overall_width_reduction_percent':round(100*(old['size_mm'][0]-66)/old['size_mm'][0],2),
        'cavity_xy_mm':[61.2,107.2],'floor_mm':1.6,'nominal_wall_mm':2.4,'relieved_wall_mm':1.6,
        'power_xyz_mm':[30,70,15],'holder_xyz_mm':[22.6,76.4,20.9],
        'max_xyz_mm':[25.45,20.4,11.35],'max_seat_mm':4.4,
        'max_hole_pitch_mm':[20.45,15.4],'max_pilot_diameter_mm':1.6,'max_pilot_depth_mm':3.2,
        'board_ledge_height_mm':5,'board_end_bearing_mm':3,'holder_on_floor':True,
        'lane_gap_mm':5,'holder_to_switch_y_gap_mm':1.1,
        'rim_clearance_mm':{'holder':3,'power':3.9,'max':9.75},
        'usb_wall':'left (-X)','usb_centre_y_mm':19.6,'usb_opening_mm':[13,12.9],
        'switch_wall':'right (+X)','switch_opening_mm':[14.3,8.85],
        'mounts_xy_mm':[[3.5,3.5],[62.5,3.5],[3.5,108.5],[62.5,108.5]],
        'pocket_pilot_mm':2.5,'pocket_pilot_depth_mm':8,'matching_back_clearance_mm':3.2,
        'suggested_case_xy_mm':[76,124],'matching_back_generated':False,
        'main_case_fit_verified':False,'physical_fit_verified':False,'prototype_only':True}
    OUTPUT.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    images=ROOT/'docs/images'
    diagram(images/'slim-pocket-fit21-plan.svg')
    for part,camera,size in [('layout','155,-155,205,33,56,12','1200,1400'),
                              ('empty','155,-155,205,33,56,12','1200,1400')]:
        target=images/f'slim-pocket-fit21-{part}.png'
        result=subprocess.run([args.openscad,'--hardwarnings','--imgsize',size,'--colorscheme','Tomorrow',
            '--projection','o','--viewall','--autocenter','--camera',camera,'-D',f'part="{part}"',
            '-o',str(target),str(SOURCE)],capture_output=True,text=True)
        log=result.stdout+result.stderr;(WORK/(part+'-preview.log')).write_text(log,encoding='utf-8')
        if result.returncode or 'WARNING:' in log or 'ERROR:' in log:raise RuntimeError(f'{part}: preview failed')
    print('Fit21 narrow pocket concept exported; original case/pocket preserved. Matching back still required.')


if __name__=='__main__':main()
