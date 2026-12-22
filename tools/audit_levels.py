"""Compare own framing inventory with the pinned independent upstream prefix reader."""
import hashlib
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from level_inventory import inspect_level
from world_inventory import Wad

def main():
    root=Path(__file__).resolve().parents[1];out=root/'build/levels';out.mkdir(parents=True,exist_ok=True)
    upstream=root/'upstream/FableDecomp'
    commit=subprocess.check_output(['git','-C',str(upstream),'rev-parse','HEAD'],text=True).strip()
    if commit!='3a03a83e406951c6c3d87b0ba03946b02676ad71':raise ValueError('Unexpected upstream revision')
    source=subprocess.check_output(['git','-C',str(upstream),'show','HEAD:tools/lev_rw.py'])
    path=out/'reference-lev-rw.py';path.write_bytes(source)
    spec=importlib.util.spec_from_file_location('slopport_lev_reference',path);reference=importlib.util.module_from_spec(spec);spec.loader.exec_module(reference)
    wad=Wad(root/'../data/Levels/FinalAlbion.wad');accepted=[];unsupported=[];compared=0
    for name in wad.entries:
        if not name.endswith('.lev'):continue
        data=wad.read(name);ref=reference.parse(data);compared+=1
        try:result=inspect_level(data)
        except ValueError as error:unsupported.append({'name':name,'reason':str(error)});continue
        grid=next(s for s in result['spans'] if s['kind']=='cell_grid')
        assert (result['width'],result['height'],result['uid'],result['sub_version'],result['theme_count'],result['cell_count'],grid['offset'],grid['length'])==(ref.width,ref.height,str(ref.uid),ref.sub_version,ref.theme_count,ref.cell_count,ref._prefix_len,len(ref.cells)),name
        accepted.append({'name':name,'sha256':hashlib.sha256(data).hexdigest(),'bytes':len(data),'nav_sections':len(result['navigation'])})
    target={'startoakvalewest.lev','startoakvaleeast.lev','startoakvalememorialgarden.lev'}
    assert len([a for a in accepted if a['name'].split('/')[-1] in target])==3
    result={'schema':1,'status':'pass','scope':'Independent prefix/cell boundary agreement; our nav framing additionally validated, nav node semantics not compared','upstream_commit':commit,'reference_source_sha256':hashlib.sha256(source).hexdigest(),'reference_parsed':compared,'own_framing_accepted':len(accepted),'unsupported_count':len(unsupported),'unsupported':unsupported,'accepted':accepted}
    (out/'audit.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print(f'PASS: independent prefix comparison {len(accepted)}/{compared}; unsupported framing {len(unsupported)}')

if __name__=='__main__':main()
