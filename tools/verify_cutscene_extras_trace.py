"""Validate authored RemoveExtras callback/state observations from the original body."""
import argparse,hashlib,json
from pathlib import Path

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==2448
 firsts=['true','TRUE','True','false','FALSE','False','0','1','','yes','no',' false ','truex','falsex','null','NULL',None];seconds=['','null','NULL','false','FALSE','limbo','LIMBO','return','RETURN','target','unknown',' limbo '];cases=[]
 for scenario in range(408):
  first=firsts[scenario//24];second=seconds[(scenario//2)%12];bounded=bool(scenario%2);steps=[]
  for step,line in enumerate(rows[scenario*6:(scenario+1)*6]):
   ident,action,count,events,state=line.split('\t');assert int(ident)==scenario and int(action)==step and int(count)==4
   event_list=events.split('|') if events else [];actors=[list(map(int,r.split(','))) for r in state.split(';')];assert len(actors)==9 and all(len(r)==8 for r in actors)
   for e in event_list:
    if e.startswith(('D:','L:','T:')):assert int(e.split(':')[1]) in [2,5,6,9]
   if step==0:assert sum(e=='A' or e.startswith('Q:') for e in event_list)==1
   else:assert not any(e=='A' or e.startswith('Q:') for e in event_list)
   steps.append({'selected':int(count),'events':event_list,'actors':actors})
  cases.append({'first':first,'second':second,'area':bounded,'steps':steps})
 report={'status':'pass','scope':'Original RemoveExtras body over authored creature population, pose snapshots, registered-name lookup, liveness and mutation spies. First and subsequent invocation branches, mode NULL versus FALSE, drawable/limbo and RETURN ordering. Engine component methods and later Remove comparison group are not executed.','exe_sha256':hashlib.sha256(a.exe.read_bytes()).hexdigest(),'body':json.loads(a.output.with_name('blocks.json').read_text(encoding='utf-8')),'cases':cases,'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in ['tools/windows-cutscene-extras-oracle.cpp','tools/prepare_cutscene_extras.py','tools/verify_cutscene_extras_trace.py','verify-cutscene-extras-oracle.ps1']}}
 a.output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print('PASS:408 original RemoveExtras sequences /2448 command observations')
if __name__=='__main__':main()
