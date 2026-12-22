"""Validate the original non-clock GamePause pump trace; no scene playback claim."""
import argparse,hashlib,json,math,struct
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 rows=[list(map(int,line.split())) for line in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==84
 cases=[]
 for bits,enabled,stop,initial,pumps,sounds,checks,final in rows:
  seconds=struct.unpack('<f',struct.pack('<I',bits))[0];threshold=struct.unpack('<f',struct.pack('<f',seconds*15))[0]
  additional=max(0,math.ceil(threshold));expected_sounds=1+(min(additional,stop) if stop>=0 else additional)
  expected_checks=min(additional,stop+1) if stop>=0 else additional
  assert [pumps,sounds,checks,final]==[expected_sounds*enabled,expected_sounds,expected_checks,initial if initial==-1 else initial+expected_sounds]
  cases.append({'duration_bits':bits,'script_frames_enabled':bool(enabled),'skip_after':stop,'initial_timecode':initial,'expected':[pumps,sounds,checks,final]})
 pe=Pe(a.exe);d={'status':'pass','scope':'Original non-clock GamePause block executed with authored script-frame, sound and skip spies; not general cutscene execution','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'original_block':{'start':'0x00cc89f4','end_exclusive':'0x00cc8a8a','sha256':hashlib.sha256(pe.read(0xcc89f4,0x96)).hexdigest()},'cases':cases,'limitations':['clock mode not executed','Game scheduling frequency is not established by the factor15','Scene setup, animation and sound bodies are authored spies']}
 d['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-pause-oracle.cpp','tools/verify_cutscene_pause_trace.py','verify-cutscene-pause-oracle.ps1']}
 a.output.write_text(json.dumps(d,indent=2)+'\n',encoding='utf-8');print('PASS: 84 original non-clock GamePause traces')

if __name__=='__main__':main()
