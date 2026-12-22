"""Check bounded original PC53/64 facing observations against authored arithmetic."""
import argparse,hashlib,json,math,struct
from pathlib import Path
from prologue_code_anchors import Pe

def scalar(bits):return struct.unpack('<f',struct.pack('<I',bits))[0]
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 rows=[list(map(int,s.split())) for s in a.trace.read_text(encoding='utf-8-sig').splitlines()]
 cases=json.loads((a.trace.parent/'cases.json').read_text(encoding='utf-8'));assert len(cases)==1976 and len(rows)==3952
 errors=[0.0]*9;exact=[0]*9;precision_differences=0
 for i,c in enumerate(cases):
  pair=rows[2*i:2*i+2];assert [r[:2] for r in pair]==[[i,53],[i,64]]
  if pair[0][2:11]!=pair[1][2:11]:precision_differences+=1
  c['references']=[]
  for r in pair:
   assert len(r)==20 and all(0<=v<=0xffffffff for v in r[2:])
   for k,(x,y) in enumerate(zip(r[2:11],r[11:20])):
    xf,yf=scalar(x),scalar(y);assert math.isfinite(xf) and math.isfinite(yf)
    difference=abs(xf-yf);errors[k]=max(errors[k],difference);exact[k]+=x==y
    assert difference<=1e-12 if k<6 else x==y,(i,r[1],k,xf,yf)
   c['references'].append({'precision':r[1],'rhs':r[2:8],'angles':r[8:11]})
 pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 sources=['native/cutscene-facing.hpp','native/cutscene-facing-equations.inc','tools/generate_cutscene_facing.py','tools/windows-cutscene-facing-oracle.cpp','tools/make_cutscene_facing_inputs.py','tools/verify_cutscene_facing_trace.py','verify-cutscene-facing-oracle.ps1']
 report={'status':'pass','scope':'Finite own Euler grid and original StartOakVale placement bases. Original constructor and yaw/pitch/roll getters; bounded modulo-one and host acos substitutes preserve x87 argument ABI. No teleport/controller effects.','cases':cases,'observations':len(rows),'max_absolute_error':errors,'bit_exact_counts':exact,'precision_different_cases':precision_differences,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'asset_sources':json.loads((a.trace.parent/'sources.json').read_text(encoding='utf-8')),'original_blocks':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in [(0xa229e0,0xa22c91),(0x723b30,0x723b87),(0x723b90,0x723bfe),(0xa22ca0,0xa22e10),(0xa14440,0xa1447d),(0xa0db60,0xa0dbba)]],'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources}}
 a.output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print('PASS:3952 paired facing observations; max errors',errors)
if __name__=='__main__':main()
