"""Export and validate the compact Fit1 body / Fit3 extended-ledge pocket set.

Requires OpenSCAD CLI. Outputs stay in hardware/enclosure unless --output is
provided; diagnostic logs and empty-intersection checks stay in ignored build/.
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

ROOT=Path(__file__).resolve().parents[1]
SOURCE=ROOT/'hardware/enclosure/enclosure_compact_hidden_heltec.scad'
JOBS=[('front','compact-handheld-fit1-front.stl'),
      ('rear','compact-handheld-fit1-rear.stl'),
      ('pocket','compact-handheld-fit3-power-pocket.stl'),
      ('interference',None),('shell-interference',None)]


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--openscad',default=shutil.which('openscad.com') or
        str(Path(os.environ.get('ProgramFiles','C:/Program Files'))/'OpenSCAD/openscad.com'))
    parser.add_argument('--output',type=Path,default=ROOT/'hardware/enclosure')
    parser.add_argument('--preview',action='store_true',help='Also render three assembly/fit previews in docs/images.')
    args=parser.parse_args()
    out=args.output.resolve();out.mkdir(parents=True,exist_ok=True)
    work=ROOT/'build/compact-enclosure-fit1';work.mkdir(parents=True,exist_ok=True)
    source_hash=hashlib.sha256(SOURCE.read_bytes()).hexdigest()

    def export(job):
        part,filename=job
        target=out/filename if filename else work/(part+'.stl')
        # An empty OpenSCAD result does not overwrite a previous STL.
        target.unlink(missing_ok=True)
        command=[args.openscad,'--hardwarnings','--export-format','binstl',
                 '-D',f'part="{part}"','-o',str(target),str(SOURCE)]
        result=subprocess.run(command,capture_output=True,text=True)
        log=result.stdout+result.stderr;(work/(part+'.log')).write_text(log,encoding='utf-8')
        if 'WARNING:' in log or 'ERROR:' in log:
            raise RuntimeError(f'{part}: OpenSCAD warning/error. See {work / (part+".log")}')
        if filename is None:
            if 'Current top level object is empty' not in log:
                raise RuntimeError(f'{part}: unexpected intersection geometry; inspect {target}')
            print(f'{part}: empty, passed',flush=True)
            return part,{'empty':True}
        if result.returncode!=0 or not target.is_file():
            raise RuntimeError(f'{part}: export failed. See {work / (part+".log")}')
        clean(target)
        triangles=read_triangles(target);bodies=validate(triangles,1);lo,hi=bounds(triangles)
        if min(lo)<-0.001:raise RuntimeError(f'{part}: below bed or outside print origin')
        report={'part':part,'filename':filename,'source':SOURCE.name,
                'source_sha256':source_hash,'sha256':hashlib.sha256(target.read_bytes()).hexdigest(),
                'triangles':len(triangles),'closed_consistently_wound':True,
                'connected_components':1,'bounds_mm':[lo,hi],
                'size_mm':[round(hi[i]-lo[i],4) for i in range(3)],'bodies':bodies,
                'case_mm':[84,130,38],'maximum_depth_mm':51.5,
                'pocket_ledge_height_mm':5,'pocket_ledge_width_mm':8,
                'physical_fit_verified':False}
        print(f'{filename}: one closed solid, on bed',flush=True)
        return part,report

    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        results=dict(pool.map(export,JOBS))
    if hashlib.sha256(SOURCE.read_bytes()).hexdigest()!=source_hash:
        raise RuntimeError('Source changed during export; rerun before publishing reports')
    checks={'hardware_plastic_intersection_empty':results['interference']['empty'],
            'shell_intersection_empty':results['shell-interference']['empty'],
            'hardware_check_shrink_mm':0.02,'joint_check_separation_mm':0.02}
    for part,filename in JOBS[:3]:
        report={**results[part],**checks}
        (out/filename).with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    if args.preview:
        image_dir=ROOT/'docs/images';image_dir.mkdir(exist_ok=True)
        views=[('assembled','160,-180,-200,42,65,20'),
               ('front-deck','150,-170,250,42,65,14'),
               ('rear-deck','150,-170,-220,42,65,22')]
        for part,camera in views:
            target=image_dir/f'compact-handheld-fit1-{part}.png'
            result=subprocess.run([args.openscad,'--hardwarnings','--imgsize','1100,1300',
                '--colorscheme','Tomorrow','--projection','o','--viewall','--autocenter',
                '--camera',camera,'-D',f'part="{part}"','-o',str(target),str(SOURCE)],
                capture_output=True,text=True)
            log=result.stdout+result.stderr
            if result.returncode or 'WARNING:' in log or 'ERROR:' in log:
                raise RuntimeError(f'Preview failed: {part}')
    print('Compact Fit1 body / Fit3 pocket exports and geometry checks passed. Physical trial fitting remains necessary.')


if __name__=='__main__':
    main()
