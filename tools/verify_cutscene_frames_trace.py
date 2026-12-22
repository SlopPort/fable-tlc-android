"""Validate original integer tokens and bounded DoScriptFrame observations."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe
VALUES=[None,'','0','1','-1','+2','1.9','.9','1e2','a1b2','0x10','1 2','--2','1-2','abc','-','+','2147483647','2147483648','4294967295','4294967296','-2147483648','-4294967295','999999999999999999999999999999','01','2x0',' 3 ','+3','-0','1\t2','12.-3']
def signed(value):return (value+2**31)%2**32-2**31
def token(value):
 value=(value or '').split('.')[0];number=0
 for c in value:
  if '0'<=c<='9':number=(number*10+int(c))%2**32
 return signed(-number if '-' in value else number)
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();integers=[];frames=[]
 for line in a.trace.read_text(encoding='utf-8-sig').splitlines():
  fields=line.split('\t');kind=fields[0];row=list(map(int,fields[1:]))
  if kind=='int':
   i,value=row;assert value==token(VALUES[i]);integers.append({'token':VALUES[i],'value':value})
  else:
   i,enabled,initial,pumps,sounds,final=row;count=max(0,1 if not VALUES[i] else token(VALUES[i]));expected_timecode=initial
   for _ in range(count):
    if expected_timecode!=-1:expected_timecode=signed(expected_timecode+1)
   assert [pumps,sounds,final]==[count*enabled,count,expected_timecode]
   frames.append({'token':VALUES[i],'enabled':bool(enabled),'initial_timecode':initial,'script_pumps':pumps,'sound_pumps':sounds,'final_timecode':final})
 assert len(integers)==31 and len(frames)==80
 pe=Pe(a.exe);thunk=pe.read(0xbfeda6,6);assert thunk[:2]==b'\xff\x25';iat=struct.unpack_from('<I',thunk,2)[0];rva=struct.unpack('<I',pe.read(iat,4))[0];assert pe.string(pe.base+rva+2)=='isdigit'
 blocks=[(0x99e7f0,0x99e86a),(0xcc70d5,0xcc7122),(0xcc669b,0xcc66a5),(0xcc7081,0xcc7084)]
 result={'status':'pass','scope':'Original integer conversion and DoScriptFrame body executed with authored CCharString nodes, script-pump/sound spies and same ASCII isdigit API. No real coroutine scheduling or complete command routing acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'integers':integers,'frames':frames,'isdigit_import':{'thunk':hex(0xbfeda6),'iat':hex(iat),'name':'isdigit'},'original_blocks':[{'start':hex(s),'end_exclusive':hex(e),'sha256':hashlib.sha256(pe.read(s,e-s)).hexdigest()} for s,e in blocks],'limitations':['ASCII conversion only; original CRT DLL/locale not tested','Frame loop observes bounded counts only; no wall-clock frequency inferred','Other handlers/control flow after DoScriptFrame not executed','Sound and script-frame callback bodies are authored spies']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-frames-oracle.cpp','tools/verify_cutscene_frames_trace.py','verify-cutscene-frames-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:31 original integer tokens and80 DoScriptFrame traces')
if __name__=='__main__':main()
