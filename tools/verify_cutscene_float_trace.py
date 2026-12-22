"""Retain x87 float32/extended observations and expose precision dependencies."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--metadata',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();meta=json.loads(a.metadata.read_text(encoding='utf-8'));cases=meta['cases'];seen=set()
 for line in a.trace.read_text(encoding='utf-8-sig').splitlines():
  number,precision,bits,extended,model=line.split('\t');i=int(number);mode=int(precision);value=int(bits);assert mode in [24,53,64] and (i,mode) not in seen;seen.add((i,mode));assert len(bytes.fromhex(extended))==10
  if mode==53:assert value==int(model),(i,hex(value),hex(int(model)))
  cases[i]['modeled53_bits']=int(model);cases[i].setdefault('results',{})[precision]={'float32_bits':value,'extended80_hex':extended}
 assert len(seen)==len(cases)*3
 for c in cases:assert set(c['results'])=={'24','53','64'};c['precision_invariant_float32']=len({r['float32_bits'] for r in c['results'].values()})==1
 known={None:0,'':0,'0':0,'-0':0x80000000,'0.5':0x3f000000,'1e2':struct.unpack('<I',struct.pack('<f',632.0))[0],'+2':struct.unpack('<I',struct.pack('<f',-48.0))[0]}
 for c in cases:
  if 'own' in c and c['own'] in known:assert all(r['float32_bits']==known[c['own']] for r in c['results'].values())
 shipped=[c for c in cases if 'shipped' in c];different=[c for c in cases if not c['precision_invariant_float32']];shipdiff=[c for c in shipped if not c['precision_invariant_float32']]
 pe=Pe(a.exe);assert pe.read(0xcc892f,6)[:2]==b'\x0f\x84' and pe.read(0xcc893d,3)==bytes.fromhex('d95d7c')
 result={'status':'pass','scope':'Original GFCharStringToFloat under x87 PC24/53/64 and round-to-nearest, including float32 caller storage. All shipped GamePause candidate lines lexed by original lexical block. No Android conversion or active game precision-mode acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'script_bin_sha256':meta['script_bin_sha256'],'scenes':meta['scenes'],'pause_lines':meta['pause_lines'],'unique_shipped_tokens':meta['unique_shipped_tokens'],'missing_duration_lines':meta['missing_duration_lines'],'observations':len(seen),'precision_dependent_tokens':len(different),'precision_dependent_shipped_tokens':len(shipdiff),'cases':cases,'original_function':{'start':'0x0099e690','end_exclusive':'0x0099e744','sha256':hashlib.sha256(pe.read(0x99e690,0xb4)).hexdigest()},'caller_guard_and_float32_store':{'start':'0x00cc8925','end_exclusive':'0x00cc8940','sha256':hashlib.sha256(pe.read(0xcc8925,0x1b)).hexdigest()},'limitations':['Original game active x87 control word not observed','String nodes/length are authored, no original allocation/interning','PC mode effects must be resolved before claiming a general Android replacement','Empty GamePause duration skips command; typed pause0 is a different case']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-float-oracle.cpp','tools/make_cutscene_float_inputs.py','tools/make_cutscene_float_tokens.py','tools/verify_cutscene_float_trace.py','verify-cutscene-float-oracle.ps1','native/cutscene-float.hpp']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(f'PASS:{len(seen)} original float observations; {len(shipdiff)} shipped token forms depend on precision')
if __name__=='__main__':main()
