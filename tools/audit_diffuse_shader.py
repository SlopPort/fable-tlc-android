"""Read retail DX9 shaders through the installed system D3DX disassembler.

Only hashes and semantic observations are exported to evidence. Original shader
bytes and disassembly are retained under ignored build/, never shipped in APK.
"""
import ctypes as c
import hashlib
import json
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries
from tools.prologue_code_anchors import Pe


def main():
    root=Path(__file__).resolve().parents[1]
    path=root/'../data/shaders/pc/shaders.big'
    dll_path=Path('C:/Windows/System32/d3dx9_43.dll')
    dll=c.WinDLL(str(dll_path));disassemble=dll.D3DXDisassembleShader
    disassemble.argtypes=[c.POINTER(c.c_uint32),c.c_int,c.c_char_p,c.POINTER(c.c_void_p)]
    disassemble.restype=c.c_long
    results=[]
    expected=['ps_1_1','tex t0','mul r0, v0, c0','mul r0.w, t0, r0']
    with path.open('rb') as bank:
        for entry in entries(path):
            if entry['name'] not in ('PSHADER_TEXTURE_DIFFUSE','PSHADER_TEXTURE_DIFFUSE_FOG'):continue
            if entry['bank']!='PIXEL_SHADERS' or entry['bytes']>65536:raise ValueError('Unexpected shader profile')
            bank.seek(entry['offset']);raw=bank.read(entry['bytes'])
            size=struct.unpack_from('<I',raw)[0]
            if size%4 or size<8 or size>len(raw)-4:raise ValueError('Invalid shader code framing')
            code=raw[4:4+size]
            words=(c.c_uint32*(size//4)).from_buffer_copy(code);blob=c.c_void_p()
            status=disassemble(words,0,None,c.byref(blob))
            if status<0 or not blob:raise ValueError('System D3DX rejected selected shader')
            vtable=c.cast(blob,c.POINTER(c.POINTER(c.c_void_p))).contents
            try:
                pointer=c.WINFUNCTYPE(c.c_void_p,c.c_void_p)(vtable[3])(blob)
                length=c.WINFUNCTYPE(c.c_uint32,c.c_void_p)(vtable[4])(blob)
                if length>65536:raise ValueError('Disassembly exceeds limit')
                text=c.string_at(pointer,length).rstrip(b'\0').decode('ascii')
            finally:c.WINFUNCTYPE(c.c_uint32,c.c_void_p)(vtable[2])(blob)
            operations=[' '.join(line.strip().lstrip('+').split()) for line in text.splitlines() if line.strip() and not line.strip().startswith('//')]
            if operations[:4]!=expected or len(operations)!=5:raise ValueError('Unexpected selected shader instructions')
            if operations[4] not in ('mul_x2 r0.xyz, t0, r0','mul_x2 r0.xyz, r0, t0'):raise ValueError('Unexpected RGB operation')
            if raw[4+size:]!=struct.pack('<I',1)+b'PSCONST_OUTPUT_FACTOR\0\0':raise ValueError('Unexpected named shader constant metadata')
            (root/'build/materials'/f"{entry['name']}.asm").write_text(text,encoding='utf-8')
            results.append({'name':entry['name'],'payload_bytes':len(raw),'code_bytes':size,
                            'payload_sha256':hashlib.sha256(raw).hexdigest(),'code_sha256':hashlib.sha256(code).hexdigest(),
                            'disassembly_sha256':hashlib.sha256(text.encode()).hexdigest(),
                            'named_constants':['PSCONST_OUTPUT_FACTOR'],
                            'alpha_semantics':'texture0.a * vertexDiffuse.a * pixelConstant0.a',
                            'rgb_semantics':'2 * texture0.rgb * vertexDiffuse.rgb * pixelConstant0.rgb'})
    if len(results)!=2:raise ValueError('Missing selected shaders')
    pe=Pe(root/'../Fable.exe')
    if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unexpected executable')
    report={'schema':1,'status':'pass','archive_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),
            'system_disassembler_sha256':hashlib.sha256(dll_path.read_bytes()).hexdigest(),
            'executable_sha256':pe.identity['sha256'],'shaders':results,
            'binding_anchors':{'diffuse_name_string':'0x012a1960','diffuse_init_reference':'0x00b348b2',
                               'diffuse_shader_wrapper_offset':'0xf4','normal_mode_2_apply':'0x00ba263c',
                               'initialization_window_sha256':hashlib.sha256(pe.read(0xb348b0,0x54)).hexdigest()},
            'limitations':['System disassembly, not original GPU execution or Android equivalence.',
                           'Only two diffuse shaders; other material/lighting/fog modes are not covered.',
                           'Vertex diffuse alpha and constant layout binding need explicit integration.',
                           'Existing viewer geometric lighting is not the original RGB shading.']}
    (root/'docs/evidence/week-017-diffuse-shader-alpha.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print('PASS: 2 retail diffuse shader alpha equations decoded by system D3DX; hashes saved')


if __name__=='__main__':main()
