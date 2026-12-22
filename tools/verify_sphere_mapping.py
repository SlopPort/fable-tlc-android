"""Compare reconstructed reflection coordinates against the original bounded PC function."""
import hashlib,json,math,random,struct,subprocess,sys
from pathlib import Path

def f32(x):return struct.unpack('<f',struct.pack('<f',x))[0]
def bits(x):return struct.unpack('<I',struct.pack('<f',x))[0]
def main():
 root=Path(__file__).resolve().parents[1];folder=root/'build/sphere-table-oracle';folder.mkdir(parents=True,exist_ok=True)
 subprocess.run(['python',str(root/'tools/audit_sphere_mapping.py'),'--verify-original'],check=True,timeout=120,cwd=root)
 table=struct.unpack('<128I',(folder/'table.bin').read_bytes())
 rng=random.Random(17098880);cases=[]
 identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]
 for angle in [0,0.2,0.7,1.57,2.8]:
  for scale in [0.03125,0.25,1,3,32]:
   c,s=math.cos(angle),math.sin(angle)
   world=[scale*c,scale*s,0,4,-scale*s,scale*c,0,5,0,0,scale,6,0,0,0,1]
   cases.append(world+identity)
 for _ in range(512):
  matrices=[]
  for __ in range(2):
   m=[rng.uniform(-4,4) for i in range(16)]
   m[12]=m[13]=m[14]=0;m[15]=1
   matrices.extend(m)
  cases.append(matrices)
 raw=b''.join(struct.pack('<32f',*case) for case in cases);(folder/'matrices.bin').write_bytes(raw)
 # Use the float32 corpus actually supplied to the original, not host doubles.
 cases=list(struct.iter_unpack('<32f',raw))
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-sphere-oracle.ps1'),'-TableInput',str(folder/'table.bin'),'-MatrixInput',str(folder/'matrices.bin'),'-FloatOutput',str(folder/'sphere.bin')],check=True,timeout=120,cwd=root)
 output=(folder/'sphere.bin').read_bytes()
 if len(output)!=len(cases)*2*32:raise ValueError('Original result size differs')
 original=list(struct.iter_unpack('<8f',output));maximum=0;exact=0
 for mode in range(2):
  for index,case in enumerate(cases):
   world,view=case[:16],case[16:];expected=[]
   for row,sign in [(0,1),(1,-1)]:
    axis=[f32(sum(view[row*4+k]*world[k*4+j] for k in range(4))) for j in range(3)]
    axis=[sign*x for x in axis]
    square=f32(sum(x*x for x in axis));word=bits(square)
    seed=struct.unpack('<f',struct.pack('<I',(((380-((word>>23)&255))*0x400000)&0xff800000)|(table[(word>>17)&127]<<15)))[0]
    reciprocal=f32((3-seed*seed*square)*seed*0.5)
    expected.extend([f32(x*reciprocal*0.5) for x in axis]+[0.5])
   actual=original[mode*len(cases)+index]
   if not all(math.isfinite(v) for v in actual):raise ValueError('Nonfinite original coordinate')
   error=max(abs(a-b) for a,b in zip(actual,expected));maximum=max(maximum,error)
   if error>0.000001:raise ValueError(f'Coordinate mismatch mode={mode} case={index} error={error}')
   exact+=struct.pack('<8f',*expected)==struct.pack('<8f',*actual)
 sys.path.insert(0,str(root))
 from tools.prologue_code_anchors import Pe
 retail=Pe(root/'../Fable.exe')
 report={'schema':1,'status':'pass','scope':'Bounded original PC sphere coordinate preparation versus reconstructed arithmetic, scalar and SSE selection; no Android rendering acceptance',
 'matrix_layout':'row-major, translation in indices 3/7/11, final row 0/0/0/1','original_matrix_setter_executions':len(cases)*4,'matrices':len(cases),'executions':len(original),'exact_float32_vectors':exact,'maximum_absolute_error':maximum,'absolute_tolerance':0.000001,
 'table_sha256':hashlib.sha256((folder/'table.bin').read_bytes()).hexdigest(),'matrix_corpus_sha256':hashlib.sha256(raw).hexdigest(),'original_output_sha256':hashlib.sha256(output).hexdigest(),
 'matrix_setters':[{'va':hex(a),'bytes':n,'sha256':hashlib.sha256(retail.read(a,n)).hexdigest()} for a,n in [(0x9881f0,160),(0x988350,154)]],
 'helper_source_sha256':hashlib.sha256((root/'tools/windows-sphere-oracle.cpp').read_bytes()).hexdigest(),'helper_exe_sha256':hashlib.sha256((root/'build/sphere-oracle/oracle.exe').read_bytes()).hexdigest(),
 'limitations':['Finite nondegenerate affine inputs only; singular/zero axes not covered.','Host arithmetic prototype, not Android implementation.','Reflection strength and material binding still open.']}
 (root/'docs/evidence/week-017-sphere-oracle.json').write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps(report,indent=2))
if __name__=='__main__':main()
