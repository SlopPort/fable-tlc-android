"""Original DP3 bump pixel shaders on D3D9 HAL, with own synthetic inputs only."""
import csv,hashlib,io,json,math,struct,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries

def main():
 root=Path(__file__).resolve().parents[1];folder=root/'build/bump-shader-oracle';folder.mkdir(parents=True,exist_ok=True)
 source=root/'../data/shaders/pc/shaders.big'
 identities=[('PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW','1fa013ebdaad80db5c03cd3f76e7aeae6bc12675242f70c6bab9b4e83cbd715b'),('PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW_OUTPUT_FACTOR','930884cfeb366b547f170ff67ec94432c5eae6902274054e2f16e13d05b2bc97')]
 selected={}
 with source.open('rb') as bank:
  for entry in entries(source):
   for i,(name,digest) in enumerate(identities):
    if entry['name']!=name:continue
    bank.seek(entry['offset']);raw=bank.read(entry['bytes']);size=struct.unpack_from('<I',raw)[0];code=raw[4:4+size]
    if size!=(156 if i else 140) or hashlib.sha256(code).hexdigest()!=digest or i in selected:raise ValueError('Unexpected bump shader identity')
    selected[i]=code;(folder/f'shader{i}.bin').write_bytes(code)
 if len(selected)!=2:raise ValueError('Missing bump shaders')
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-bump-shader-oracle.ps1'),'-ShaderInput',str(folder),'-ObservationOutput',str(folder/'windows.tsv')],check=True,timeout=120,cwd=root)
 rows=[{k:int(v) for k,v in row.items()} for row in csv.DictReader(io.StringIO((folder/'windows.tsv').read_text(encoding='utf-8-sig')),delimiter='\t')]
 corpus=[(v,n,l,s,a) for v in range(2) for n in range(8) for l in range(8) for s in range(4) for a in [255,128]]
 if [(r['variant'],r['normal'],r['light'],r['shadow'],r['draw_alpha']) for r in rows]!=corpus:raise ValueError('Incomplete bump shader corpus')
 normals=[[128,128,255],[255,128,128],[128,255,128],[0,128,128],[128,0,128],[128,128,0],[255,255,255],[128,128,128]]
 lights=[[.5,.5,1],[1,.5,.5],[.5,1,.5],[0,.5,.5],[.5,0,.5],[.5,.5,0],[1,1,1],[.5,.5,.5]]
 shadows=[[0,0,0],[64,128,192],[128,128,128],[255,255,255]];maximum=0
 for r in rows:
  dot=min(1,max(0,sum((n/255*2-1)*(l*2-1) for n,l in zip(normals[r['normal']],lights[r['light']]))))
  expected=[]
  for channel,(base,ambient,direct,factor) in enumerate(zip([120,150,180],[20,30,40],[80,100,120],[.5,.75,.25])):
   lit=min(1,max(0,ambient/255+dot*dot*shadows[r['shadow']][channel]/255*direct/255))
   expected.append(math.floor(min(1,max(0,2*base/255*lit*(factor if r['variant'] else 1)))*255+.5))
  expected.append(r['draw_alpha']);maximum=max(maximum,max(abs(r[k]-v) for k,v in zip(['r','g','b','a'],expected)))
 if maximum>1:raise ValueError(f'Original bump shader differs from independent equation: {maximum}')
 report={'schema':1,'status':'pass','scope':'Original DP3 bump pixel shader variants on Windows HAL; own 1x1 textures and constant tangent-light coordinates, not full source material',
         'shaders':[{'name':n,'sha256':h} for n,h in identities],'helper_source_sha256':hashlib.sha256((root/'tools/windows-bump-shader-oracle.cpp').read_bytes()).hexdigest(),'helper_exe_sha256':hashlib.sha256((folder/'oracle.exe').read_bytes()).hexdigest(),
         'cases':len(rows),'cpu_maximum_channel_delta':maximum,'normals':normals,'encoded_light_coordinates':lights,'shadow_rgb':shadows,'observations':rows,
         'limitations':['No vertex tangent-frame computation or original source lighting inputs.','Point-sampled 1x1 textures only; no real shadow map, projection, cutout or blending acceptance.','No Android GPU acceptance in this host report.']}
 (folder/'expected.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
 (root/'docs/evidence/week-017-bump-pixel-oracle.json').write_text(json.dumps({k:v for k,v in report.items() if k!='observations'},indent=2)+'\n',encoding='utf-8')
 print(f'PASS: {len(rows)} original bump pixel-shader cases, independent equation max channel delta {maximum}')

if __name__=='__main__':main()
