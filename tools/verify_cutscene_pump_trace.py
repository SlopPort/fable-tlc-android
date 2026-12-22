"""Verify sequential original ScriptFrame/StartTimeCode/wait-body observations."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe
VALUES=['true','TRUE','True','false','FALSE','False','0','1','','yes','no',' false ','truex','falsex','null','NULL',None]
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==374;scenarios=[]
 for scenario in range(34):
  setting=VALUES[scenario//2];stop=[0,2][scenario%2];enabled=True;timecode=-1;actions=[]
  for step in range(11):
   fields=rows[scenario*11+step].split('\t');assert len(fields)==8;number,index,flag,observed,pumps,sounds,checks=map(int,fields[:7]);events=fields[7].split(';') if fields[7] else [];assert [number,index]==[scenario,step]
   action={};count=0;skip_checks=0
   if step in [0,3,6,7]:action={'kind':'frames','token':{0:'2',3:'2',6:'0',7:'1e2'}[step]};count={0:2,3:2,6:0,7:12}[step]
   elif step in [1,5]:value=setting if step==1 else 'true';action={'kind':'script','token':value};enabled=(value or '').lower()!='false'
   elif step in [2,8]:action={'kind':'start'};timecode=0
   else:
    seconds={4:.5,9:-1,10:1}[step];after=stop if step==10 else -1;action={'kind':'pause','seconds':seconds,'skip_after':after};count={4:9,9:1,10:1+stop}[step];skip_checks={4:8,9:0,10:stop+1}[step]
   expected=[]
   for _ in range(count):
    if enabled:expected.append('F')
    expected.append('S:'+str(timecode))
    if timecode!=-1:timecode+=1
   assert [flag,observed,pumps,sounds,checks,events]==[int(enabled),timecode,count*enabled,count,skip_checks,expected]
   action.update({'enabled':enabled,'timecode':timecode,'script_pumps':pumps,'sound_pumps':sounds,'skip_checks':checks,'events':events});actions.append(action)
  scenarios.append({'actions':actions})
 pe=Pe(a.exe);assert pe.read(0xcbfc65,4)==bytes.fromhex('c6456701')
 blocks=[(0xcc7173,0xcc7189),(0xcd13c3,0xcd13ca),(0xcc70d5,0xcc7122),(0xcc89f4,0xcc8a8a),(0xcbfc65,0xcbfc69)]
 result={'status':'pass','scope':'34 authored sequences/374 typed command bodies through original ScriptFrame,StartTimeCode,DoScriptFrame and non-clock GamePause blocks; ordered authored callbacks. No complete interpreter routing, real scheduling/audio or whole-scene acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'scenarios':scenarios,'original_blocks':[{'start':hex(s),'end_exclusive':hex(e),'sha256':hashlib.sha256(pe.read(s,e-s)).hexdigest()} for s,e in blocks],'limitations':['Command-body blocks invoked directly; normal routing/skip-array transition not executed','Host callbacks are observers and do not mutate controller state','String ownership and actual engine callback bodies replaced','No clock-mode pause, coroutine cancellation, scene snapshot or wall-clock frequency acceptance']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-pump-oracle.cpp','tools/verify_cutscene_pump_trace.py','verify-cutscene-pump-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:34 original stateful pump sequences /374 typed command bodies')
if __name__=='__main__':main()
