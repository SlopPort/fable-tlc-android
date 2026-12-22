"""Execute the verified original static ENV vertex shader with controlled declarations."""
import csv,hashlib,io,json,struct,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries
from tools.prologue_code_anchors import Pe

def main():
 root=Path(__file__).resolve().parents[1];folder=root/'build/normal-w-oracle';folder.mkdir(parents=True,exist_ok=True)
 source=root/'../data/shaders/pc/shaders.big';selected=[]
 with source.open('rb') as f:
  for e in entries(source):
   if e['name']!='VSHADER_STATIC_ENV_DIRLIGHT_FOG':continue
   f.seek(e['offset']);raw=f.read(e['bytes']);size=struct.unpack_from('<I',raw)[0];selected.append(raw[4:4+size])
 if len(selected)!=1 or len(selected[0])!=392 or hashlib.sha256(selected[0]).hexdigest()!='c99e0d50be8e9ea2f5adb60b1b296e0644a61b5ca34ac252ddf31df34d1e2903':raise ValueError('Original shader identity mismatch')
 (folder/'static-env.bin').write_bytes(selected[0])
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-normal-w-oracle.ps1'),'-ShaderInput',str(folder/'static-env.bin'),'-ObservationOutput',str(folder/'windows.tsv')],check=True,timeout=120,cwd=root)
 rows=[{k:int(v) for k,v in row.items()} for row in csv.DictReader(io.StringIO((folder/'windows.tsv').read_text(encoding='utf-8-sig')),delimiter='\t')]
 if [(r['declaration'],r['normal'],r['offset']) for r in rows]!=[(m,n,o) for m in range(3) for n in range(7) for o in range(3)]:raise ValueError('Incomplete declaration corpus')
 normals=[(0,0),(1,0),(-1,0),(0,1),(0,-1),(0,0),(0,0)];maximum=0
 for r in rows:
  w=0 if r['declaration']==1 else 1;nx,ny=normals[r['normal']];offset=0.125+0.375*r['offset']
  expected=[round(max(0,min(1,v))*255) for v in (nx*0.25+w*offset,-ny*0.25+w*offset,0,1)]
  delta=max(abs(r[k]-v) for k,v in zip(['r','g','b','a'],expected));maximum=max(maximum,delta)
  if delta>1:raise ValueError('Unexpected original normal W behavior')
 pe=Pe(root/'../Fable.exe');mapping=struct.unpack('<14i',pe.read(0x129e9cc,56))
 if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10' or mapping[2]!=2 or mapping[12]!=-1:raise ValueError('Retail declaration mapping changed')
 report={'schema':1,'status':'pass','original_vertex_shader_sha256':hashlib.sha256(selected[0]).hexdigest(),'executable_sha256':pe.identity['sha256'],'declaration_mapping_sha256':hashlib.sha256(pe.read(0x129e9cc,56)).hexdigest(),
 'cases':len(rows),'maximum_channel_error':maximum,'observations_sha256':hashlib.sha256((folder/'windows.tsv').read_bytes()).hexdigest(),'helper_source_sha256':hashlib.sha256((root/'tools/windows-normal-w-oracle.cpp').read_bytes()).hexdigest(),
 'observations':{'float3_normal_w':1,'explicit_float4_w0_control':True,'explicit_float4_w1_control':True,'retail_float3_type':2,'retail_packed12_declaration':-1},
 'scope':'Original static ENV vertex shader on Windows D3D9 HAL with HARDWARE_VERTEXPROCESSING; own UV readout pixel shader, not original complete material draw',
 'limitations':['No new Android acceptance.','Source packed normals must be unpacked; exact runtime declaration binding still needs end-to-end confirmation.','Lighting factor and full reflection texture rendering remain open.']}
 (root/'docs/evidence/week-017-normal-w.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
if __name__=='__main__':main()
