"""Capture paired original screen fade states, without original game payloads."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=[list(map(int,s.split('\t'))) for s in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==8192
 values=[0,.5,-1,.00005,.0001,2,1e20,1.40129846e-45];cases=[]
 for scenario in range(256):
  group=rows[scenario*32:(scenario+1)*32];first=group[:16];second=group[16:]
  for step,(x,y) in enumerate(zip(first,second)):
   assert x[:3]==[scenario,53,step] and y[:3]==[scenario,64,step] and x[3:]==y[3:]
  cases.append({'first':values[scenario//32],'second':values[(scenario//4)%8],'allow':bool((scenario//2)%2),'black':bool(scenario%2),'steps':[{'accepted':r[3],'state':r[4:]} for r in first]})
 pe=Pe(a.exe);spans=[(0x434c00,0x434c90),(0x6e7370,0x6e73a5),(0x890820,0x890870),(0x434c90,0x434ccb),(0x434870,0x4348cf),(0x4348d0,0x43491f),(0x8907e0,0x89081b),(0x88e4c0,0x88e4cf),(0x6e7270,0x6e7278)]
 result={'status':'pass','scope':'Original request gate, black/colored fade initialization and lock behavior, FadeIn core, delta update and float32 coverage observations, paired PC53/64. Script argument routing, global interruption effects and rendering are separate.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'cases':cases,'original_blocks':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in ['tools/windows-cutscene-screen-oracle.cpp','tools/verify_cutscene_screen_trace.py','verify-cutscene-screen-oracle.ps1']}}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:8192 original fade observations;256 paired PC53/64 sequences')
if __name__=='__main__':main()
