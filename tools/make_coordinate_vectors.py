"""Test-only inputs from prologue placements and bounded original PC math."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import random
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad, blocks, parse_tng
from prologue_code_anchors import Pe

def main():
    p=argparse.ArgumentParser();p.add_argument('--data',type=Path,default=Path('../data'));p.add_argument('--exe',type=Path,default=Path('../Fable.exe'));p.add_argument('--output',type=Path,required=True);args=p.parse_args()
    pe=Pe(args.exe)
    if hashlib.sha256(pe.data).hexdigest()!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unsupported executable')
    scale=struct.unpack('<f',pe.read(0x01230a5c,4))[0]
    if scale!=struct.unpack('<f',struct.pack('<f',0.01))[0]:raise ValueError('Unexpected model conversion')
    wad=Wad(args.data/'Levels/FinalAlbion.wad');maps=blocks((args.data/'Levels/FinalAlbion.wld').read_text(encoding='ascii'),'Map')
    cases=[];audit=[]
    region=next(r for r in blocks((args.data/'Levels/FinalAlbion.wld').read_text(encoding='ascii'),'Region') if r['fields'].get('RegionName')==['StartOakVale'])
    for level in region['fields']['ContainsMap']:
        suffix=level.replace('\\','/').split('/')[-1][:-4]
        found=[m for m in maps if m['fields']['LevelName'][0].replace('\\','/').split('/')[-1].lower()==suffix.lower()+'.lev']
        if len(found)!=1:raise ValueError('Missing or duplicate prologue map')
        m=found[0]['fields'];name='Data/Levels/'+m['LevelName'][0][:-4]+'.tng';entities=parse_tng(wad.read(name));origin=[float(m['MapX'][0]),float(m['MapY'][0]),0]
        oriented=0
        for e in entities:
            f=e['fields'];keys=[f'RHSet{v}{axis}' for v in ('Up','Forward') for axis in 'XYZ']
            if not all(k in f for k in keys):continue
            rhs=[float(f[k]) for k in keys];position=[a+b for a,b in zip(origin,e['position'])];instance=float(f.get('ObjectScale','1'))
            values=position+rhs+[instance*scale]
            if not all(math.isfinite(v) for v in values):raise ValueError('Non-finite map frame')
            cases.append(values);oriented+=1
        audit.append({'map':suffix,'entities':len(entities),'oriented':oriented,'position_only':len(entities)-oriented,'origin':origin,'tng_sha256':hashlib.sha256(wad.read(name)).hexdigest()})
    if len(cases)!=976:raise ValueError('Unexpected prologue frame count')
    real=len(cases);rng=random.Random(10)
    # Asymmetric, non-unit and mirrored bases test raw preservation, not just rotations.
    cases += [[0,0,0,0,0,1,0,1,0,1],[10,20,30,0,0,1,0,1,0,0],[1,2,3,1,2,3,4,5,6,-2]]
    for _ in range(128):cases.append([rng.uniform(-5000,5000) for _ in range(3)]+[rng.uniform(-2,2) for _ in range(6)]+[rng.uniform(-3,3)])
    args.output.mkdir(parents=True,exist_ok=True)
    data=struct.pack('<I',len(cases))+b''.join(struct.pack('<10f',*case) for case in cases)
    (args.output/'inputs.bin').write_bytes(data)
    anchors=[]
    for va,size,name in ((0x724290,300,'physics field serialization'),(0x723c80,458,'GetRHSet: first physics+0x50, second+0x5c'),(0x4bc750,175,'appearance scale call context')):
        anchors.append({'va':hex(va),'bytes':size,'sha256':hashlib.sha256(pe.read(va,size)).hexdigest(),'role':name})
    for va,name in ((0x1266154,'RHSetForwardX'),(0x1266128,'RHSetUpX')):
        if pe.string(va)!=name:raise ValueError('Unexpected orientation field name')
    report={'schema':1,'real_frames':real,'synthetic_frames':len(cases)-real,'cases':len(cases),'maps':audit,'inputs_sha256':hashlib.sha256(data).hexdigest(),'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'original_builder_va':'0x00A357B0','original_builder_bytes':318,'original_builder_sha256':hashlib.sha256(pe.read(0xa357b0,318)).hexdigest(),'conversion_va':'0x01230A5C','model_to_world_scale':scale,'packing':'Up then Forward; serialization maps Up to physics+0x50 and Forward to +0x5c; GetRHSet preserves this order','layout_anchors':anchors,'physical_metres_calibrated':False}
    (args.output/'inputs.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')

if __name__=='__main__':main()
