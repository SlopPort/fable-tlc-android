"""Corroborate LEV grid orientation with existing TNG placements, not collision rules."""
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,parse_tng

def main():
    root=Path(__file__).resolve().parents[1];folder=root/'build/terrain';source=folder/'reference.py'
    spec=importlib.util.spec_from_file_location('terrain_axis_reference',source);ref=importlib.util.module_from_spec(spec);spec.loader.exec_module(ref)
    wad=Wad(root/'../data/Levels/FinalAlbion.wad');results=[]
    for level,script in [('StartOakValeWest','NOVI_LiveFather'),('StartOakValeEast','NOVI_Bully')]:
        raw=wad.read('Data/Levels/FinalAlbion/'+level+'.lev');lev=ref.parse(raw);tng=wad.read('Data/Levels/FinalAlbion/'+level+'.tng')
        entity=next(e for e in parse_tng(tng) if e['fields']['ScriptName']==script);x,y,z=entity['position']
        def sample(x,y):
            ix,iy=int(x),int(y);fx,fy=x-ix,y-iy
            return sum(lev.cell(ix+dx,iy+dy).height*(fx if dx else 1-fx)*(fy if dy else 1-fy) for dx in (0,1) for dy in (0,1))
        direct,flipped=sample(x,y),sample(x,lev.height-y)
        if abs(direct-z)>0.01 or abs(direct-z)>=abs(flipped-z):raise ValueError('Known TNG anchor does not corroborate +Y terrain grid')
        results.append({'map':level,'script':script,'uid':entity['uid'],'position':entity['position'],'bilinear_z':direct,'reversed_y_bilinear_z':flipped,'lev_sha256':hashlib.sha256(raw).hexdigest(),'tng_sha256':hashlib.sha256(tng).hexdigest()})
    (folder/'axes.json').write_text(json.dumps({'schema':1,'status':'pass','scope':'Two placement corroborations only; bilinear is a diagnostic, not recovered collision interpolation','anchors':results},indent=2)+'\n',encoding='utf-8')
    print('PASS: two original TNG anchors corroborate +Y grid orientation')
if __name__=='__main__':main()
