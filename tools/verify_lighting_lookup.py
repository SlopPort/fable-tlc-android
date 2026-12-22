"""Resolve retail reflection lookup data and compare original Windows conversion."""
import hashlib,json,struct,subprocess,sys,zlib,math
from pathlib import Path
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
from tools.prologue_code_anchors import Pe

def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def f32(value):return struct.unpack('<f',struct.pack('<f',value))[0]
def main():
 root=Path(__file__).resolve().parents[1];defs=root/'../data/CompiledDefs';game=(defs/'game.bin').read_bytes();record=definition_index(defs/'names.bin',defs/'game.bin')['definitions']['ENVIRONMENT'];raw,chunk=payload(game,record['global_index'])
 if raw[:5]!=bytes([1,0,1,0,0]):raise ValueError('Unsupported definition prefix')
 names=['ColourLookupTexture','DiffuseLookupRow','AmbientLookupRow','BacklightLookupRow','ReflectionLookupRow'];values={};at=5
 for name in names:
  tag=struct.unpack_from('<I',raw,at)[0];at+=4
  if tag!=zlib.crc32(name.encode(),0xffffffff)^0xffffffff:raise ValueError('Environment field tag differs')
  if name=='ColourLookupTexture':
   end=raw.index(0,at)
   if end-at>128:raise ValueError('Lookup name limit')
   values[name]=raw[at:end].decode('ascii');at=end+1
  else:values[name]=struct.unpack_from('<i',raw,at)[0];at+=4
 if values['ColourLookupTexture']!='lighting_colours.tga' or values['ReflectionLookupRow']!=4:raise ValueError('Selected retail lookup profile differs')
 schema_raw=subprocess.check_output(['git','-C',str(root/'upstream/FableDecomp'),'show','HEAD:ghidra_out/def_schema.json']);schema=json.loads(schema_raw)['CEnvironmentDef']['fields']
 if [(f['name'],f['retail_off']) for f in schema[:5]]!=list(zip(names,[60,64,68,72,76])):raise ValueError('Schema offsets differ')
 at=5
 for field in schema:
  tag=struct.unpack_from('<I',raw,at)[0];at+=4
  if tag!=zlib.crc32(field['name'].encode(),0xffffffff)^0xffffffff:raise ValueError('Full environment tag order differs')
  if field['type']=='CCharString':at=raw.index(0,at)+1
  else:
   if field['type']=='float' and not math.isfinite(struct.unpack_from('<f',raw,at)[0]):raise ValueError('Nonfinite environment field')
   at+=4
 if len(schema)!=62 or at!=len(raw):raise ValueError('Environment schema length differs')
 image_path=root/'../data/LightingTable/lighting_colours.tga';image=Image.open(image_path).convert('RGBA')
 if image.size!=(190,21):raise ValueError('Selected dimensions differ')
 folder=root/'build/lighting-lookup-oracle';folder.mkdir(parents=True,exist_ok=True)
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-lighting-lookup-oracle.ps1'),'-TgaInput',str(image_path),'-PixelOutput',str(folder/'pixels.bgra'),'-FloatOutput',str(folder/'reflection.f32')],check=True,timeout=120,cwd=root)
 rgba=image.tobytes();bgra=bytearray(len(rgba))
 for i in range(0,len(rgba),4):bgra[i:i+4]=bytes([rgba[i+2],rgba[i+1],rgba[i],rgba[i+3]])
 if (folder/'pixels.bgra').read_bytes()!=bgra:raise ValueError('Original D3DX orientation/pixels differ from Pillow')
 row=[image.getpixel((x,4)) for x in range(190)];expected=b''.join(struct.pack('<4f',*[f32((v+0.5)/255) for v in pixel]) for pixel in row)
 if (folder/'reflection.f32').read_bytes()!=expected:raise ValueError('Original lookup float conversion differs')
 pe=Pe(root/'../Fable.exe')
 if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unexpected EXE')
 report={'schema':1,'status':'pass','executable_sha256':pe.identity['sha256'],'game_sha256':sha(defs/'game.bin'),'names_sha256':sha(defs/'names.bin'),'definition':record,'chunk':chunk,'ordered_prefix_tags_verified':5,'ordered_tags_verified':62,'schema_sha256':hashlib.sha256(schema_raw).hexdigest(),'fields':values,
 'image':{'width':190,'height':21,'sha256':sha(image_path),'decoded_rgba_sha256':hashlib.sha256(rgba).hexdigest(),'original_d3dx25_all_pixels_match':True},
 'reflection':{'row':4,'columns':190,'unique_rgba_colours':len(set(row)),'exact_float32_samples':190,'float32_sha256':hashlib.sha256(expected).hexdigest(),'conversion':'float32((byte + 0.5) / 255), retaining double precision before final store'},
 'functions':[{'va':hex(a),'bytes':n,'sha256':hashlib.sha256(pe.read(a,n)).hexdigest()} for a,n in [(0x4558df,830),(0x8860d0,134),(0xb484b0,1177),(0x6b42f0,1536)]],
 'helper_source_sha256':sha(root/'tools/windows-lighting-lookup-oracle.cpp'),'helper_exe_sha256':sha(folder/'oracle.exe'),'d3dx25_sha256':sha('C:/Windows/SysWOW64/d3dx9_25.dll'),
 'limitations':['Original Windows data/lookup proof, no new Android implementation or device acceptance.','Runtime time/theme column and channel selection remain to integrate.','Full material shading and world lighting not accepted.']}
 (root/'docs/evidence/week-017-lighting-lookup.json').write_text(json.dumps(report,indent=2)+'\n');print('PASS: five tagged ENV fields; all 3990 pixels match original D3DX25; 190 reflection colours exactly match original float32 lookup')
if __name__=='__main__':main()
