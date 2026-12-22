"""Validate bounded radius-2 marker cases executed by the original x86 helper."""
import argparse
import hashlib
import json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True)
    a=p.parse_args();rows=[list(map(int,r.split())) for r in a.trace.read_text(encoding='utf-8-sig').splitlines()]
    expected=[]
    for mode in [0x10000,0]:
        for flags in range(4):
            for index in range(8):expected.append([mode,flags,index,int(flags==3 and index in [0,1,4,7])])
    assert rows==expected, 'Original marker radius/validity trace differs'
    pe=Pe(a.exe)
    d={'status':'pass','scope':'Original helper with authored validity/position methods at real outro marker coordinates; bounded cases, not general x87 equivalence','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'function':{'address':'0x00cbe2ff','bytes':114,'sha256':hashlib.sha256(pe.read(0xcbe2ff,114)).hexdigest()},'cases':64,'precision_modes':['x87_53','x87_64'],'radius':2,'offsets':[[0,0,0],[1,0,0],[2,0,0],[3,0,0],[0,0,1],[0,0,2],[0,2,0],[1,1,1]],'both_valid_results':[True,True,False,False,True,False,False,True],'invalid_object_results':False,'trace_sha256':hashlib.sha256(a.trace.read_bytes()).hexdigest(),'limitations':['Finite selected positions and radius2 only','No full outro script, scene playback or original physics execution']}
    d['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-marker-distance-oracle.cpp','tools/verify_marker_distance_trace.py','verify-marker-distance-oracle.ps1']}
    a.output.write_text(json.dumps(d,indent=2)+'\n',encoding='utf-8');print('PASS: 64 original x86 marker proximity cases across both precision modes')

if __name__=='__main__':main()
