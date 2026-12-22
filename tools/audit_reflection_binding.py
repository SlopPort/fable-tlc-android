"""Audit the retail ordinary reflection path; export metadata, never retail bytes."""
import hashlib,json,os,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.prologue_code_anchors import Pe,disassemble

def main():
 root=Path(__file__).resolve().parents[1];pe=Pe(root/'../Fable.exe')
 if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unexpected EXE')
 obj=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk/ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin/llvm-objdump.exe'
 strings={0x12a1924:'PSHADER_TEXTURE_DIFFUSE_ENV_FOG',0x129a134:'PSCONST_INPUT_FACTOR_0',0x129a104:'PSCONST_OUTPUT_FACTOR'}
 for address,name in strings.items():
  if pe.string(address)!=name:raise ValueError('Shader name binding changed')
 if struct.unpack('<I',pe.read(0xba48a8+6*4,4))[0]!=0xba2b4f:raise ValueError('Mode 7 jump changed')
 ranges=[('normal_mode_selection',0xba17be,0xba182d,['0x20(%edi)','$0x1, %al','$-0x2','$0x7, %edi']),
         ('environment_wrapper',0xb349b3,0xb34a14,['$0x12a1924','0x108(%esi)']),
         ('mode7_reflection',0xba2b4f,0xba2c62,['0xba9830','0x3d04(%esi)','$0x1','0x70','0x30(%edx,%eax)','0x3cc(%eax)','$0x104','0x988140']),
         ('pixel_constant_names',0x98af93,0x98b00e,['$0x129a134','$0x129a104','0x98db20']),
         ('pixel_constant_upload',0x989bf0,0x989caa,['0x3cc(%','*0x1b4(','0x10'])]
 anchors=[]
 for name,start,end,terms in ranges:
  text=disassemble(obj,pe,start,end)
  for term in terms:
   if term not in text:raise ValueError(f'Missing {name}: {term}')
  (root/'build/materials'/f'{name}-binding-audit.asm').write_text(text)
  anchors.append({'name':name,'va':hex(start),'bytes':end-start,'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()})
 report={'schema':1,'status':'pass','executable_sha256':pe.identity['sha256'],'anchors':anchors,
 'observations':{'render_mode':7,'normal_mode_selection':'feature bit0 present and remaining bits exactly 4, without special runtime flag 0x200','pixel_shader':'PSHADER_TEXTURE_DIFFUSE_ENV_FOG','pixel_shader_wrapper_offset':'0x104','shader_resource_pointer_offset':'0x108',
 'reflection_sampler':1,'reflection_texture_source':'GetReflectionTexture(material maps[3])','input_factor_source':'lighting manager theme array + selected channel byte * 0x70 + 0x30',
 'input_factor_destination':'pixel constant logical slot 0 via manager +0x3cc; shader metadata maps INPUT_FACTOR_0 to c1',
 'output_factor_destination':'logical slot 2; shader metadata maps OUTPUT_FACTOR to c0'},
 'limitations':['Static binding evidence, not original GPU execution or Android reflection acceptance.',
                'Special runtime mode selection and source theme channel values remain open.',
                'Bump and alternative reflection modes not covered.']}
 (root/'docs/evidence/week-017-reflection-binding.json').write_text(json.dumps(report,indent=2)+'\n')
 print('PASS: ordinary reflection mode 7 sampler, shader wrapper and theme input-factor anchors')
if __name__=='__main__':main()
