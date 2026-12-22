"""Validate original entity-cache observations; retain metadata, never code bytes."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe
def main():
 p=argparse.ArgumentParser();p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 rows=[line.split() for line in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==22528
 cases=[]
 for i in range(1024):
  steps=[]
  for step in range(6):
   row=rows[i*6+step];assert row[0]=='P' and len(row)==11;r=list(map(int,row[1:]));assert r[:2]==[i,step]
   steps.append({'available':r[2],'calls':r[3:6],'pose':r[6:10]})
  cases.append({'flags':i//4,'present':bool(i&2),'physics':bool(i&1),'steps':steps})
 enumeration=[]
 for i,row in enumerate(rows[6144:]):
  assert row[0]=='E' and len(row)==4;flag,kind,selected=map(int,row[1:]);assert (flag,kind)==(i//64,i%64) and selected in [0,1];enumeration.append(selected)
 pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 result={'status':'pass','scope':'Original script-object availability and pose refresh with authored stable entity/physics/metadata callbacks; original single-node global creature-list traversal with spare output capacity. Not controller lifecycle or full world/area queries.','cases':cases,'enumeration':enumeration,'original_blocks':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in [(0x8d04b0,0x8d04d7),(0x8d0190,0x8d0200),(0x52b270,0x52b2f3)]],'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in ['tools/windows-cutscene-entity-oracle.cpp','tools/verify_cutscene_entity_trace.py','verify-cutscene-entity-oracle.ps1']}}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:6144 original pose-cache and16384 enumeration observations')
if __name__=='__main__':main()
