"""Verify original resolver precedence with bounded authored world/map fixtures."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 rows=[list(map(int,r.split())) for r in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==33
 names=['HERO','hero','Hero','Theresa','theresa','NOVI_Theresa','UNKNOWN','',None]
 cases=[]
 for q,binding,valid,identity,hero,world,lookup,resource in rows:
  name=names[q];is_hero=name=='HERO';registered=not is_hero and name==('HERO' if binding else 'Theresa') and valid
  expected=[100,1,0,0,0] if is_hero else ([200,0,0,1,1] if registered else [300,0,1,1,0])
  assert [identity,hero,world,lookup,resource]==expected
  cases.append({'query':name,'bound_name':'HERO' if binding else 'Theresa','resource_present':bool(valid),'result_identity':identity,'hero_calls':hero,'world_calls':world,'map_calls':lookup,'resource_calls':resource})
 pe=Pe(a.exe);assert pe.string(0x12d97e0)=='Theresa';assert pe.string(0x1255174)=='HERO'
 blocks=[(0xcbf9de,0xcbfab8),(0xcd2b86,0xcd2be2),(0x42aab3,0x42aadc),(0x429950,0x4299a8),(0x411570,0x411598),(0xcd23b9,0xcd23c2),(0xdbb1a6,0xdbb23d),(0xcc667d,0xcc66a5),(0xcc6d79,0xcc6dbb)]
 result={'status':'pass','scope':'Original complete actor resolver branches, original tree lookup/key ordering, case-sensitive HERO comparator and resource-presence predicate executed with authored one-node tree, world, entity and ownership spies. No full engine or controller lifecycle acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'cases':cases,'static_findings':['Theresa quest inserts incoming map key Theresa before calling scene; actor resolver receives this incoming map at EBP+0x24','RegisterActor inserts into separate local collection EBP-0xbb8, which is queried during RemoveExtras','RegisterActor does not supply the incoming Theresa binding'],'original_blocks':[{'start':hex(start),'end_exclusive':hex(end),'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()} for start,end in blocks],'limitations':['Original tree search executed against authored one-node trees only; allocation/balancing and large trees not exercised','World lookup returns an authored entity regardless of name; its matching semantics remain open','Resource presence means original field+8 nonzero; not general actor visibility or health','Reference counting, allocations and destructor bodies replaced; no ownership acceptance','Static caller binding does not prove complete creation of controller or script ownership']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-actor-oracle.cpp','tools/verify_cutscene_actor_trace.py','verify-cutscene-actor-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS: 33 original actor-resolution traces, HERO case and map/world precedence')
if __name__=='__main__':main()
