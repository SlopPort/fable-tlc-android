"""Audit the retail PC sphere-coordinate binding without executing the game."""
import argparse
import subprocess
import hashlib
import json
import math
import os
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.prologue_code_anchors import Pe,disassemble

def main():
 parser=argparse.ArgumentParser(description=__doc__)
 parser.add_argument('--verify-original',action='store_true')
 args=parser.parse_args()
 root=Path(__file__).resolve().parents[1]
 pe=Pe(root/'../Fable.exe')
 if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unexpected EXE')
 obj=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk/ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin/llvm-objdump.exe'
 windows=[('sphere_update',0x988e80,917,['0x9c(%edx)','*0x178(%ecx)','0x13ce558','0x122ded4','0x122f59c']),
          ('base_layout',0xbdbb70,909,['$0x9, %ecx','$0x2, %eax','0x9c(%esi)','0xa0(%esi)']),
          ('table_initializer_prefix',0xa0db60,90,['fsqrt','0x1237f00','0x13ce558','0x13ce658','$0xff']),
          ('view_transform',0x988350,154,['0x230(%ecx)','0x240(%ecx)','0x3d8(%ecx)'])]
 anchors=[]
 for name,va,size,required in windows:
  text=disassemble(obj,pe,va,va+size)
  for term in required:
   if term not in text:raise ValueError(f'Missing {name} anchor {term}')
  (root/'build/materials'/f'{name}-audit.asm').write_text(text)
  anchors.append({'name':name,'va':hex(va),'bytes':size,'sha256':hashlib.sha256(pe.read(va,size)).hexdigest()})
 if struct.unpack('<d',pe.read(0x1237f00,8))[0]!=1.0 or struct.unpack('<f',pe.read(0x122ded4,4))[0]!=3.0 or struct.unpack('<f',pe.read(0x122f59c,4))[0]!=0.5:raise ValueError('Unexpected arithmetic constants')
 table=[]
 for i in range(128):
  x=struct.unpack('<f',struct.pack('<I',(i|0x1f80)<<17))[0]
  bits=struct.unpack('<I',struct.pack('<f',1/math.sqrt(x)))[0]
  table.append(((bits+0x2000)>>15)&255)
 table[64]=255
 report={'schema':1,'status':'pass','executable_sha256':pe.identity['sha256'],'anchors':anchors,
         'observations':{'constant_registers':[9,10],'constant_count':2,'world_matrix_offset':'0x1f0','view_matrix_offset':'0x230',
                         'coordinate_rule':'half-normalized first row of view*world, half-normalized negative second row; both w=0.5',
                         'normalization':'lookup reciprocal sqrt seed plus one Newton step; not exact sqrt',
                         'table_entries':128,'table_overwrite_index':64,'table_overwrite_value':255},
         'candidate_reconstructed_table_sha256':hashlib.sha256(struct.pack('<128I',*table)).hexdigest(),
         'limitations':['Static binding audit, not original function execution or Android acceptance.',
                        'Candidate table uses host sqrt and remains unverified against original x87 execution.',
                        'Reflection strength, normal w and shader selection remain separate integration gates.']}
 if args.verify_original:
  output=root/'build/sphere-table-oracle/table.bin'
  subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-sphere-table-oracle.ps1'),'-TableOutput',str(output)],check=True,timeout=120)
  original=output.read_bytes()
  reconstructed=struct.pack('<128I',*table)
  if original!=reconstructed:raise ValueError('Original x87 table differs from reconstruction')
  report['original_table_verification']={'status':'pass','exact_entries':128,'table_sha256':hashlib.sha256(original).hexdigest(),
    'helper_source_sha256':hashlib.sha256((root/'tools/windows-sphere-table-oracle.cpp').read_bytes()).hexdigest(),
    'helper_exe_sha256':hashlib.sha256((root/'build/sphere-table-oracle/oracle.exe').read_bytes()).hexdigest()}
  report['limitations']=['Table exactness verified against original x87 initializer; sphere update itself not yet executed.',
                        'Reflection strength, normal w, shader selection and Android integration remain open.']
 (root/'docs/evidence/week-017-sphere-mapping.json').write_text(json.dumps(report,indent=2)+'\n')
 print('PASS: sphere mapping static anchors'+ ('; all 128 table entries exactly match original x87' if args.verify_original else '; candidate table remains unverified'))
if __name__=='__main__':main()
