"""Find bounded static reflection candidates; metadata only, not renderer acceptance."""
import argparse,hashlib,importlib.util,json,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--bump',action='store_true',help='Inventory bump + reflection material prefixes without assuming a shader feature mask');args=parser.parse_args()
 root=Path(__file__).resolve().parents[1];folder=root/'build/mesh'
 spec=importlib.util.spec_from_file_location('reflection_reference',folder/'reference_core.py');ref=importlib.util.module_from_spec(spec);sys.modules[spec.name]=ref;spec.loader.exec_module(ref);ref._load_readers(str(folder))
 archive=root/'../data/graphics/graphics.big';candidates=[];scanned=0;rejected=0
 with archive.open('rb') as f:
  for entry in entries(archive):
   if entry['kind']!=1 or len(entry['info'])<52:continue
   size=struct.unpack_from('<I',entry['info'],48)[0]
   if size<100 or size>8*1024*1024:continue
   f.seek(entry['offset']);raw=f.read(size);scanned+=1
   try:
    c=ref._Cur(raw);name=c.s()
    if name!=entry['name'] or c.u8():continue
    c.raw(40);h,d,n,v,g=[c.u16() for _ in range(5)]
    if max(h,d,n,v,g)>4096:raise ValueError('Prefix limit')
    for count,stride in [(h,20),(d,56),(n,1)]:
     if count:_,c.i=ref._lzo_fable(raw,c.i,count*stride)
    for _ in range(v):
     c.u32();c.s();planes=c.u32()
     if planes>4096:raise ValueError('Planes limit')
     if planes:_,c.i=ref._lzo_fable(raw,c.i,planes*16)
    for _ in range(g):c.raw(48);c.i32();c.s();c.u32();c.u8()
    mats,prims,bones,names=[c.u32() for _ in range(4)];cloth=c.u8();c.u16();animated=c.u16()
    if not 0<mats<=256 or not 0<prims<=256 or bones>512 or names>65536 or cloth or animated:continue
    if bones:
     c.raw(bones*2)
     for length in [names,bones*60,bones*48,bones*64]:_,c.i=ref._lzo_fable(raw,c.i,length)
    matrix=struct.unpack('<12f',c.raw(48))
    if matrix!=(1,0,0,0,1,0,0,0,1,0,0,0):continue
    material=[]
    for slot in range(mats):
     c.u32();c.s();maps=[c.u32() for _ in range(5)];features=c.u32();c.u32();flags=[c.u8() for _ in range(4)]
     if c.u8():
      for _ in range(4):c.s()
     selected=bool(maps[1] and maps[2] and maps[3] and not (maps[0] or maps[4])) if args.bump else features==5 and maps[1] and maps[3] and not (maps[0] or maps[2] or maps[4])
     if selected and not flags[3]:material.append({'slot':slot,'maps':maps,'features':features,'two_sided':bool(flags[0]),'transparent':bool(flags[1]),'boolean_alpha':bool(flags[2])})
    if material:candidates.append({'name':name,'lod0_bytes':size,'material_count':mats,'primitive_count':prims,'reflection_materials':material})
   except (ValueError,IndexError,struct.error):rejected+=1
 candidates.sort(key=lambda x:x['lod0_bytes'])
 report={'schema':1,'status':'pass','profile':'bump + reflection maps' if args.bump else 'feature 5 ordinary reflection','archive_sha256':hashlib.sha256(archive.read_bytes()).hexdigest(),'reference_source_sha256':hashlib.sha256((folder/'reference_core.py').read_bytes()).hexdigest(),'scanned_kind1':scanned,'parse_rejected':rejected,'candidate_count':len(candidates),'smallest_candidates':candidates[:12],'limitations':['Material-prefix inventory only; geometry, textures and native renderer acceptance still required.','Bump candidates do not establish feature-mask semantics or sampler/matrix bindings.' if args.bump else 'Feature 5 is selected profile, not all reflection modes.']}
 (root/('docs/evidence/week-017-bump-candidates.json' if args.bump else 'docs/evidence/week-017-reflection-candidates.json')).write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps(report,indent=2))
if __name__=='__main__':main()
