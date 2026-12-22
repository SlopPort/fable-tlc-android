"""Recover bounded tangent layout and bump shader input semantics from user data."""
import ctypes as c
import hashlib,json,os,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.prologue_code_anchors import Pe,disassemble
from tools.make_mesh_manifest import entries


def main():
 root=Path(__file__).resolve().parents[1];pe=Pe(root/'../Fable.exe')
 if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unexpected EXE')
 folder=root/'build/materials';folder.mkdir(parents=True,exist_ok=True)
 obj=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk/ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin/llvm-objdump.exe'
 layout=disassemble(obj,pe,0xa90560,0xa90623)
 for term in ['testb\t$0x2, %bl','andl\t$0x4, %esi','pushl\t$0xb','pushl\t$0x3','0xab3810']:
  if term not in layout:raise ValueError('Tangent layout anchor changed')
 if pe.read(0x129ef88,4)!=struct.pack('<f',1/32768):raise ValueError('Original short4 scale changed')
 dllpath=Path('C:/Windows/System32/d3dx9_43.dll');dll=c.WinDLL(str(dllpath));decode=dll.D3DXDisassembleShader
 decode.argtypes=[c.POINTER(c.c_uint32),c.c_int,c.c_char_p,c.POINTER(c.c_void_p)];decode.restype=c.c_long
 source=root/'../data/shaders/pc/shaders.big';shaders=[]
 selected={'PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW':140,'PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW_OUTPUT_FACTOR':156,'VSHADER_STATIC_DP3_BUMP_DIRLIGHT_FOG_SHADOW':772}
 with source.open('rb') as bank:
  for entry in entries(source):
   if entry['name'] not in selected:continue
   bank.seek(entry['offset']);raw=bank.read(entry['bytes']);size=struct.unpack_from('<I',raw)[0]
   if size!=selected[entry['name']]:raise ValueError('Shader size changed')
   code=raw[4:4+size];words=(c.c_uint32*(size//4)).from_buffer_copy(code);blob=c.c_void_p()
   if decode(words,0,None,c.byref(blob))<0 or not blob:raise ValueError('D3DX rejected shader')
   vt=c.cast(blob,c.POINTER(c.POINTER(c.c_void_p))).contents
   try:
    pointer=c.WINFUNCTYPE(c.c_void_p,c.c_void_p)(vt[3])(blob);length=c.WINFUNCTYPE(c.c_uint32,c.c_void_p)(vt[4])(blob)
    if not 0<length<=65536:raise ValueError('Shader disassembly size')
    text=c.string_at(pointer,length).rstrip(b'\0').decode('ascii')
   finally:c.WINFUNCTYPE(c.c_uint32,c.c_void_p)(vt[2])(blob)
   operations=[' '.join(line.strip().lstrip('+').split()) for line in text.splitlines() if line.strip() and not line.strip().startswith('//')]
   required=['dp3_sat r0, t1_bx2, t2_bx2','mul_sat r0, r0, r0','mul_sat r0, r0, t3','mad_sat r0.xyz, r0, v1, v0'] if entry['name'].startswith('PSHADER') else ['mul r3, r3, v3.w','dp3 r4.x, c19, v3','dp3 r4.y, c19, r3','dp3 r4.z, c19, r2','mad oT2, r4.xyzz, c0.w, c0.w']
   if any(term not in operations for term in required):raise ValueError('Bump shader input path changed')
   (folder/(entry['name']+'.asm')).write_text(text,encoding='utf-8')
   shaders.append({'name':entry['name'],'bank':entry['bank'],'code_bytes':size,'code_sha256':hashlib.sha256(code).hexdigest(),'payload_sha256':hashlib.sha256(raw).hexdigest()})
 if len(shaders)!=3:raise ValueError('Missing selected shaders')
 report={'schema':1,'status':'pass','scope':'Static original tangent layout/converter scale and shader input semantics; not GPU or Android acceptance','executable_sha256':pe.identity['sha256'],
         'layout':{'va':'0x00a90560','bytes':195,'sha256':hashlib.sha256(pe.read(0xa90560,195)).hexdigest(),'tangent_present_flag':2,'compressed_flag':4,'tangent_stream_slot':3,'compressed_type':11,'uncompressed_type':3,'short4_scale':1/32768,'scale_va':'0x0129ef88'},
         'shaders':shaders,'archive_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'system_disassembler_sha256':hashlib.sha256(dllpath.read_bytes()).hexdigest(),
         'observations':{'vertex_inputs':'normal.xyz and tangent.xyzw; bitangent = cross(normal,tangent.xyz) * tangent.w; directional light projected onto tangent frame and biased into texture coordinate2.',
                         'pixel_weight':'clamp(dot(2*bump.rgb-1,2*coord2.rgb-1),0,1) squared, then multiplied by shadow texture3 before ambient/direct combination.',
                         'short4_extrema':'-32768 -> -1 exactly; 32767 -> 0.999969482421875. No division by32767 or renormalization.'},
         'limitations':['Static shader instructions only; precision, texture sampling, projection and full source lighting still need GPU comparison.',
                        'The ordinary non-shadow feature7 mode does not use this DP3 shader.',
                        'Tangent frame observation does not prove all vertex declarations and material passes.']}
 (root/'docs/evidence/week-017-bump-inputs.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
 print('PASS: tangent type11 uses signed short4 /32768; DP3 shadow shader requires tangent frame and squared lighting weight')


if __name__=='__main__':main()
