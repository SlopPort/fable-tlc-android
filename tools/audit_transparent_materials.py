"""Read original static material flags to choose real blend/cutout test cases."""
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries

def main():
    root=Path(__file__).resolve().parents[1];out=root/'build/material-audit';out.mkdir(parents=True,exist_ok=True)
    commit=subprocess.check_output(['git','-C',str(root/'upstream/FableDecomp'),'rev-parse','HEAD'],text=True).strip()
    if commit!='3a03a83e406951c6c3d87b0ba03946b02676ad71':raise ValueError('Unexpected reference revision')
    source_hashes={}
    for filename,path in [('reference.py','tools/blender_addon/io_scene_fable/fable_core.py')]+[(n,'tools/'+n) for n in ['parse_bigb.py','parse_mesh.py','parse_texture.py','lionhead_lz.py']]:
        source=subprocess.check_output(['git','-C',str(root/'upstream/FableDecomp'),'show','HEAD:'+path]);(out/filename).write_bytes(source);source_hashes[path]=hashlib.sha256(source).hexdigest()
    spec=importlib.util.spec_from_file_location('material_audit_reference',out/'reference.py');ref=importlib.util.module_from_spec(spec);sys.modules[spec.name]=ref;spec.loader.exec_module(ref);ref._load_readers(str(out))
    archive=root/'../data/graphics/graphics.big';results=[]
    with archive.open('rb') as file:
        for e in entries(archive):
            if e['kind']!=1 or not any(token in e['name'] for token in ['GLASS','WINDOW','LEAF','WATER','CURTAIN']):continue
            lod=struct.unpack_from('<I',e['info'],48)[0]
            if lod>8*1024*1024:raise ValueError('Selected LOD exceeds audit limit')
            file.seek(e['offset']);raw=file.read(lod);c=ref._Cur(raw);name=c.s();animated=c.u8();c.raw(40);hp,du,pn,volumes,generators=(c.u16() for _ in range(5))
            for count,stride in ((hp,20),(du,56),(pn,1)):
                if count:_,c.i=ref._lzo_fable(raw,c.i,count*stride)
            for _ in range(volumes):
                c.u32();c.s();count=c.u32()
                if count:_,c.i=ref._lzo_fable(raw,c.i,count*16)
            for _ in range(generators):c.raw(48);c.i32();c.s();c.u32();c.u8()
            mats,prims,bones,names=(c.i32() for _ in range(4));c.u8();c.u16();c.u16()
            if bones:
                c.raw(bones*2)
                for length in (names,bones*60,bones*48,bones*64):_,c.i=ref._lzo_fable(raw,c.i,length)
            c.raw(48);materials=[]
            for slot in range(mats):
                start=c.i;ident=c.i32();material_name=c.s();maps=[c.i32() for _ in range(5)];map_flags=c.i32();illum=c.i32();flags=[c.u8() for _ in range(5)]
                if flags[4]:
                    for _ in range(4):c.s()
                materials.append({'slot':slot,'id':ident,'name':material_name,'maps':maps,'map_flags':map_flags,'self_illumination':illum,'two_sided_raw':flags[0],'transparent_raw':flags[1],'boolean_alpha_raw':flags[2],'degenerate_raw':flags[3],'record_offset':start,'record_bytes':c.i-start})
            results.append({'name':name,'id':e['id'],'lod0_bytes':lod,'lod0_sha256':hashlib.sha256(raw).hexdigest(),'animated_flag':animated,'primitives':prims,'bones':bones,'materials':materials})
    texture_ids={m['maps'][1] for e in results for m in e['materials'] if m['transparent_raw'] and not m['degenerate_raw'] and m['maps'][1]}
    textures=[]
    for e in entries(root/'../data/graphics/pc/textures.big'):
        if e['id'] not in texture_ids:continue
        textures.append({'id':e['id'],'name':e['name'],'width':struct.unpack_from('<H',e['info'])[0],'height':struct.unpack_from('<H',e['info'],2)[0],'format':struct.unpack_from('<I',e['info'],12)[0]})
    transparent=[e['name'] for e in results if any(m['transparent_raw'] and not m['degenerate_raw'] for m in e['materials'])]
    report={'schema':1,'status':'pass','scope':'Observed material flags only; no blend rule inferred from flags','reference_commit':commit,'reference_sources_sha256':source_hashes,'meshes':results,'transparent_meshes':transparent,'transparent_diffuse_textures':textures}
    (out/'inventory.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(f'Audited {len(results)} selected type-1 meshes; {len(transparent)} contain transparent materials')
    for e in results:
        for m in e['materials']:
            if m['transparent_raw'] and not m['degenerate_raw']:print(e['name'],m['slot'],m['name'],'maps',m['maps'],'flags',m['two_sided_raw'],m['transparent_raw'],m['boolean_alpha_raw'])
if __name__=='__main__':main()
