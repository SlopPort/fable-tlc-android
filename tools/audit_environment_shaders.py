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


def main():
    root=Path(__file__).resolve().parents[1]
    path=root/'../data/shaders/pc/shaders.big'
    dll_path=Path('C:/Windows/System32/d3dx9_43.dll')
    dll=c.WinDLL(str(dll_path));disassemble=dll.D3DXDisassembleShader
    disassemble.argtypes=[c.POINTER(c.c_uint32),c.c_int,c.c_char_p,c.POINTER(c.c_void_p)]
    disassemble.restype=c.c_long
    results=[]
    with path.open('rb') as bank:
        for entry in entries(path):
            if entry['name'] not in ('PSHADER_TEXTURE_DIFFUSE_ENV_FOG','PSHADER_TEXTURE_DIFFUSE_ENV_BUMP_FOG','VSHADER_STATIC_ENV_DIRLIGHT_FOG','VSHADER_STATIC_ENV_BUMP_DIRLIGHT_FOG'):continue
            if entry['bank'] not in ('PIXEL_SHADERS','SHADERS_STATIC') or entry['bytes']>65536:raise ValueError('Unexpected shader profile')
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
            if not operations or operations[0] not in ('ps_1_1','vs_1_1'):raise ValueError('Unexpected shader version')
            if entry['name']=='PSHADER_TEXTURE_DIFFUSE_ENV_FOG':
                if operations!=['ps_1_1','tex t0','tex t1','mul r0, v0, c0','mul r0.w, t0, r0','mul r1.xyz, t1, c1','mul_x2 r0.xyz, t0, r0','add r0.xyz, r0, r1']:raise ValueError('Environment equation changed')
            if entry['name']=='PSHADER_TEXTURE_DIFFUSE_ENV_BUMP_FOG':
                if operations!=['ps_1_1','tex t0','tex t1','texbem t2, t1','mul r0, v0, c0','mul r0.w, t0, r0','mul_x2_sat r1.xyz, t2, c1','mul_x2_sat r0.xyz, t0, r0','add_sat r0.xyz, r0, r1']:raise ValueError('Bump environment equation changed')
            coordinate=1 if '_BUMP_' not in entry['name'] else 2
            if entry['bank']=='SHADERS_STATIC':
                if operations[-3:]!=[f'dp4 oT{coordinate}.x, r2, c9',f'dp4 oT{coordinate}.y, r2, c10',f'mov oT{coordinate}.zw, c0.y']:raise ValueError('Environment coordinate path changed')
                if 'mov r2, v1' not in operations:raise ValueError('Missing source normal')
            metadata=raw[4+size:]
            if len(metadata)<4:raise ValueError('Missing constant metadata')
            count=struct.unpack_from('<I',metadata)[0]
            constants=[v.decode('ascii') for v in metadata[4:].split(b'\0') if v]
            if entry['bank']=='PIXEL_SHADERS' and count!=len(constants):raise ValueError('Constant metadata count differs')
            if entry['bank']=='SHADERS_STATIC' and (count!=0 or constants!=['LayoutLightsBones']):raise ValueError('Unexpected vertex constant layout')
            (root/'build/materials'/f"{entry['name']}.asm").write_text(text,encoding='utf-8')
            results.append({'name':entry['name'],'payload_bytes':len(raw),'code_bytes':size,
                            'payload_sha256':hashlib.sha256(raw).hexdigest(),'code_sha256':hashlib.sha256(code).hexdigest(),
                            'disassembly_sha256':hashlib.sha256(text.encode()).hexdigest(),
                            'metadata_count':count,'named_constants':constants,'operations':operations})
    if len(results)!=4:raise ValueError('Missing selected shaders')
    report={'schema':1,'status':'pass','archive_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),
            'system_disassembler_sha256':hashlib.sha256(dll_path.read_bytes()).hexdigest(),
            'shaders':[{k:v for k,v in item.items() if k!='operations'} for item in results],
            'observations':{'environment_rgb':'2 * texture0.rgb * vertexDiffuse.rgb * c0.rgb + texture1.rgb * c1.rgb',
                            'environment_alpha':'texture0.a * vertexDiffuse.a * c0.a',
                            'static_environment_uv':'dot(float4(normal.xyz, normal.w), c9), dot(float4(normal.xyz, normal.w), c10)',
                            'bump_sampling':'texbem samples texture2 using texture1 and externally supplied bump matrix',
                            'binding_status':'c9/c10 construction, normal.w and texture-stage bump matrix not yet proven'},
            'limitations':['Disassembly only; no new Android acceptance or original GPU comparison.',
                           'Register constant binding and reflection coordinates require further analysis.']}
    (root/'docs/evidence/week-017-environment-shaders.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    for item in results:print(item['name'],item['named_constants'],'\n'+'\n'.join(item['operations']))

if __name__=='__main__':main()
