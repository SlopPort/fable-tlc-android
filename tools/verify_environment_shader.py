"""Capture original ENV pixel-shader output using only own synthetic inputs."""
import csv,hashlib,io,json,math,struct,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries

def main():
 root=Path(__file__).resolve().parents[1];folder=root/'build/environment-shader-oracle';folder.mkdir(parents=True,exist_ok=True);source=root/'../data/shaders/pc/shaders.big';codes=[]
 with source.open('rb') as file:
  for e in entries(source):
   if e['name']!='PSHADER_TEXTURE_DIFFUSE_ENV_FOG':continue
   file.seek(e['offset']);raw=file.read(e['bytes']);size=struct.unpack_from('<I',raw)[0];codes.append(raw[4:4+size])
 if len(codes)!=1 or len(codes[0])!=104 or hashlib.sha256(codes[0]).hexdigest()!='179b22db86781579f0a248d8e829c58120b1be3ad09ea92983478694e933b21c':raise ValueError('Unexpected ENV shader identity')
 (folder/'environment.bin').write_bytes(codes[0]);subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-environment-shader-oracle.ps1'),'-ShaderInput',str(folder/'environment.bin'),'-ObservationOutput',str(folder/'windows.tsv')],check=True,timeout=120,cwd=root)
 rows=[{k:int(v) for k,v in r.items()} for r in csv.DictReader(io.StringIO((folder/'windows.tsv').read_text(encoding='utf-8-sig')),delimiter='\t')]
 if [(r['factor'],r['draw_alpha'],r['texture_alpha']) for r in rows]!=[(f,a,t) for f in range(8) for a in [255,128,64,1] for t in [0,128,238,239,240,241,255]]:raise ValueError('Incomplete ENV oracle corpus')
 for r in rows:
  if r['alpha_ref']!=(240*r['draw_alpha'])>>8 or any(not 0<=r[k]<=255 for k in ['r','g','b','a']):raise ValueError('Invalid ENV observation')
  if r['texture_alpha']==0 and [r[k] for k in ['r','g','b','a']]!=[0,0,255,255]:raise ValueError('Zero-alpha control differs')
 factors=[[0,0,0],[.25,.25,.25],[.5,.5,.5],[1,1,1],[.2,.6,.9],[17.5/255,101.5/255,233.5/255],[2,1.5,.5],[-.5,.25,-.25]]
 full={r['factor']:r for r in rows if r['draw_alpha']==255 and r['texture_alpha']==255}
 if [full[6][k] for k in ['r','g','b']]!=[full[3]['r'],full[3]['g'],full[2]['b']]:raise ValueError('Upper factor clamp observation changed')
 report={'schema':1,'status':'pass','scope':'Original ENV pixel shader on Windows D3D9 HAL; own 1x1 diffuse/reflection textures and pretransformed vertices, not full material or Android acceptance',
 'shader_sha256':hashlib.sha256(codes[0]).hexdigest(),'helper_source_sha256':hashlib.sha256((root/'tools/windows-environment-shader-oracle.cpp').read_bytes()).hexdigest(),'helper_exe_sha256':hashlib.sha256((folder/'oracle.exe').read_bytes()).hexdigest(),
 'upper_factor_clamp_observed':True,'tested_factor_component_range':[-0.5,2.0],'diffuse_rgb':[120,50,30],'reflection_rgb':[100,160,220],'vertex_rgb_byte':128,'output_rgb_factor':.5,'input_factors':factors,'cases':len(rows),'observations':rows,
 'limitations':['Point sampling and constant 1x1 textures only.','Reflection UV/camera, filtering and actual source lighting factors are not covered.','No new Android shader implementation or acceptance.']}
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-environment-shader-oracle.ps1'),'-ShaderInput',str(folder/'environment.bin'),'-ObservationOutput',str(folder/'sampling.tsv'),'-Sampling'],check=True,timeout=120,cwd=root)
 samples=[{k:int(v) for k,v in r.items()} for r in csv.DictReader(io.StringIO((folder/'sampling.tsv').read_text(encoding='utf-8-sig')),delimiter='\t')]
 coordinates=[[.125,.125],[.875,.125],[.125,.875],[.875,.875],[.25,.5],[.5,.25],[-.25,.375],[1.25,.625],[.375,-.25],[.625,1.25],[-.125,1.125],[1.125,-.125]]
 if [(r['filter'],r['wrap'],r['coordinate']) for r in samples]!=[(f,w,i) for f in range(2) for w in range(2) for i in range(12)]:raise ValueError('Incomplete ENV sampling corpus')
 def pixel(unit,x,y,wrap):
  x=x%4 if wrap else min(3,max(0,x));y=y%4 if wrap else min(3,max(0,y))
  return [12+13*x+9*y,18+5*x+23*y,22+19*x+3*y] if unit else [20+31*x+7*y,15+11*x+29*y,10+17*x+13*y]
 def sample(unit,u,v,linear,wrap):
  if not linear:return pixel(unit,math.floor(u*4),math.floor(v*4),wrap)
  x=u*4-.5;y=v*4-.5;ix=math.floor(x);iy=math.floor(y);fx=x-ix;fy=y-iy
  return [sum(pixel(unit,ix+dx,iy+dy,wrap)[c]*wx*wy for dx,wx in [(0,1-fx),(1,fx)] for dy,wy in [(0,1-fy),(1,fy)]) for c in range(3)]
 maximum=0
 for r in samples:
  u,v=coordinates[r['coordinate']];base=sample(0,v,u,r['filter'],r['wrap']);env=sample(1,u,v,r['filter'],r['wrap'])
  expected=[math.floor(base[c]*128/255+env[c]*[.25,.5,.75][c]+.5) for c in range(3)]+[255]
  maximum=max(maximum,max(abs(r[k]-value) for k,value in zip(['r','g','b','a'],expected)))
 if maximum>1:raise ValueError(f'Original ENV sampling differs from independent bilinear/point model: {maximum}')
 report['sampling']={'scope':'Own 4x4 asymmetric textures; independent point/bilinear model; explicit clamp/repeat states, not evidence of retail sampler selection','cases':48,'coordinates':coordinates,'cpu_maximum_channel_delta':maximum,'observations':samples}
 (folder/'expected.json').write_text(json.dumps(report,indent=2)+'\n');(root/'docs/evidence/week-017-environment-pixel-oracle.json').write_text(json.dumps({k:v for k,v in report.items() if k not in ['observations','sampling']},indent=2)+'\n')
 (root/'docs/evidence/week-017-environment-sampling-oracle.json').write_text(json.dumps(report['sampling'],indent=2)+'\n')
 print('PASS: 224 original ENV pixel-shader observations captured')
 for row in rows:
  if row['draw_alpha']==255 and row['texture_alpha']==255:print(row)
if __name__=='__main__':main()
