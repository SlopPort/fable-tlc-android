"""Bounded original clock-mode GamePause sequences with explicit double clock values."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe
WORDS=['clock','CLOCK','Clock',' clock ','clockx','0','',None]
def number(bits):return struct.unpack('<d',struct.pack('<Q',bits))[0]
def signed(value):return (value+2**31)%2**32-2**31
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();modes=[];cases={};observations=0
 for row in a.trace.read_text(encoding='utf-8-sig').splitlines():
  f=row.split('\t')
  if f[0]=='mode':i,result=map(int,f[1:]);assert result==int(i<3);modes.append({'token':WORDS[i],'clock':bool(result)});continue
  assert len(f)==17
  i,precision,fixture,enabled,initial,stop,ending,seconds_bits,deadline_bits,pumps,sounds,checks,final,reads=map(int,f[1:15]);times=list(map(int,f[15].split(',')));events=f[16].split(';') if f[16] else [];start=number(times[0]);seconds=struct.unpack('<f',struct.pack('<I',seconds_bits))[0];deadline=start+seconds;assert struct.pack('<d',deadline)==struct.pack('<Q',deadline_bits)
  expected=['T0'];cursor=1;count=0;skipChecks=0;timecode=initial
  while True:
   now=number(times[cursor]);expected.append('T'+str(cursor));cursor+=1
   if not now<deadline:break
   skipChecks+=1;skipped=stop>=0 and skipChecks>stop;expected.append('K1' if skipped else 'K0')
   if skipped:break
   if enabled:expected.append('F')
   expected.append('S:'+str(timecode));count+=1
   if timecode!=-1:timecode=signed(timecode+1)
   if ending>=0 and count>=max(1,ending):break
  assert [pumps,sounds,checks,final,reads,events]==[count*enabled,count,skipChecks,timecode,cursor,expected]
  case={'fixture':fixture,'enabled':bool(enabled),'initial_timecode':initial,'skip_after':stop,'end_after':ending,'seconds_bits':seconds_bits,'deadline_bits':deadline_bits,'time_bits':times,'script_pumps':pumps,'sound_pumps':sounds,'skip_checks':checks,'final_timecode':final,'time_reads':reads,'events':events}
  if i in cases:assert precision==64 and cases[i]==case
  else:assert precision==53;cases[i]=case
  observations+=1
 assert len(modes)==8 and len(cases)==960 and observations==1920
 pe=Pe(a.exe);assert pe.string(0x12c1ef0)=='clock'
 blocks=[(0xcc8987,0xcc89f4),(0xcc8940,0xcc8983),(0xcc8476,0xcc8478)]
 result={'status':'pass','scope':'Original clock-mode GamePause body under PC53/64 with authored double-valued timer, skip/coroutine flags and ordered script/sound spies. No actual GFGetTime timer implementation, game scheduler or full scene routing acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'precision_modes':[53,64],'observations':observations,'mode_words':modes,'cases':list(cases.values()),'original_blocks':[{'start':hex(s),'end_exclusive':hex(e),'sha256':hashlib.sha256(pe.read(s,e-s)).hexdigest()} for s,e in blocks],'limitations':['Finite explicit double clock values; original timer may return extended intermediates','Actual game active x87 mode and clock source not observed','Fixtures have identical deadlines/traces in tested PC53/64 modes; not a universal equivalence claim','No clock-mode checkpoint, frame-frequency or full SkipCond transition acceptance']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-clock-oracle.cpp','tools/verify_cutscene_clock_trace.py','verify-cutscene-clock-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:1920 original clock traces /960 paired cases and8 mode words')
if __name__=='__main__':main()
