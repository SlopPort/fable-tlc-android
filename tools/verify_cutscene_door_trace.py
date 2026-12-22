"""Validate retail desired-door-state routing with authored world/component boundaries."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==408;cases=[]
 names=['','HERO','hero','OwnDoor'];tokens=['true','TRUE','True','false','FALSE','False','0','1','','yes','no',' false ','truex','falsex','null','NULL',None]
 for i,row in enumerate(rows):
  ident,n,v,kind,initial,h,w,o,c,state,notify=map(int,row.split('\t'));assert ident==i
  desired=v not in [3,4,5];active=n!=0
  assert [h,w,o,c]==[2*int(n==1),2*int(n>1),2*int(active and desired),2*int(active and not desired)]
  assert state==(int(desired) if active and kind==2 else initial)
  assert notify==int(active and kind==2 and desired!=bool(initial))
  cases.append({'name':names[n],'token':tokens[v],'kind':kind,'initial':bool(initial),'hero_calls':h,'world_calls':w,'open_calls':o,'close_calls':c,'open':bool(state),'notifications':notify})
 pe=Pe(a.exe);spans=[(0xcc8ae0,0xcc8c11),(0x895db0,0x895dd1),(0x895de0,0x895e01),(0x8ad530,0x8ad5be),(0x7305d0,0x7305ed),(0x4a93c0,0x4a93e2),(0x411570,0x411598)]
 out={'status':'pass','scope':'Original SetDoorOpen body, exact HERO/world selection, original OpenDoor/CloseDoor, component guard and explicit desired-state setter. Authored world, component lookup, CCharString storage/ownership and notification boundaries. Each case invokes command twice. No original animated door rendering or whole-scene acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'cases':cases,'original_blocks':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'sources_sha256':{str(x):hashlib.sha256(x.read_bytes()).hexdigest() for x in map(Path,['tools/windows-cutscene-door-oracle.cpp','tools/verify_cutscene_door_trace.py','verify-cutscene-door-oracle.ps1'])}}
 a.output.write_text(json.dumps(out,indent=2)+'\n',encoding='utf-8');print('PASS:408 original SetDoorOpen cases, twice each; desired state and change notification')
if __name__=='__main__':main()
