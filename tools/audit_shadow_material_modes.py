"""Verify why feature7 has several retail rendering modes; export metadata only."""
import hashlib, json, os, re, struct, sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.prologue_code_anchors import Pe, disassemble


def main():
    root=Path(__file__).resolve().parents[1];pe=Pe(root/'../Fable.exe')
    if pe.identity['sha256']!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':
        raise ValueError('Unexpected executable')
    obj=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk/ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin/llvm-objdump.exe'
    folder=root/'build/material-mode-oracle';folder.mkdir(parents=True,exist_ok=True);anchors=[]
    for name,start,end,terms in [
        ('shadow_flag_gate',0xba177a,0xba17a9,['0x1b(%esp)','0x1436e60','0x8(%edx)','0x4694(%ecx)','$0x200, %ebx','$0x2, %edx','$0x10, %ebx']),
        ('mode11_shadow',0xba2ecd,0xba2fcb,['0x234(%ecx)','0x238(%edx)','0x988140','0xb4fc40','$0x3, %ebp','pushl\t%ebp']),
        ('mode13_shadow_reflection',0xba307b,0xba31de,['0xba9830','0x3d04(%edi)','0x22c(%edx)','$0x2, %ebp','0xb4fc40','0xb47390']),
        ('shadow_shader_aliases',0xb35c0e,0xb35c68,['0x11c(%esi)','0x224(%esi)','0x12c(%esi)','0x22c(%esi)','0x13c(%esi)','0x234(%esi)','0x144(%esi)','0x238(%esi)']),
    ]:
        text=disassemble(obj,pe,start,end)
        if any(t not in text for t in terms):raise ValueError('Changed anchor '+name)
        anchors.append({'name':name,'va':hex(start),'bytes':end-start,'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()})
        (folder/(name+'.asm')).write_text(text,encoding='utf-8')
    bindings=[]
    for start,end,offset,expected in [
        (0xb3556e,0xb355c1,0x140,'PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW'),
        (0xb355f6,0xb35649,0x148,'PSHADER_TEXTURE_DIFFUSE_DP3_BUMP_FOG_SHADOW_OUTPUT_FACTOR'),
        (0xb3567e,0xb356d1,0x130,'PSHADER_TEXTURE_DIFFUSE_ENV_FOG_SHADOW'),
    ]:
        text=disassemble(obj,pe,start,end)
        strings=[pe.string(int(m,16)) for m in re.findall(r'pushl\s+\$0x([0-9a-f]+)',text)]
        if expected not in strings or f'0x{offset:x}(%esi)' not in text:raise ValueError('Shader binding differs: '+expected)
        bindings.append({'name':expected,'resource_offset':hex(offset),'wrapper_offset':hex(offset-4),'va':hex(start),'bytes':end-start,'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()})
    for mode,target in [(11,0xba2ecd),(13,0xba307b)]:
        if struct.unpack('<I',pe.read(0xba48a8+(mode-1)*4,4))[0]!=target:raise ValueError('Mode jump differs')
    report={'schema':1,'status':'pass','executable_sha256':pe.identity['sha256'],'scope':'Static condition, shader alias and texture binding evidence, not full shadow rendering acceptance','anchors':anchors,'shader_bindings':bindings,
            'observations':{'runtime_0x200':'Requires precomputed per-object eligibility byte and manager-global enable byte at +8; not a direct material bump-enable bit.',
                            'runtime_0x10':'Also set when lighting manager state +0x4694 equals2.',
                            'feature7_mode11':'With the verified initial aliases, shadow path selects DP3_BUMP_FOG_SHADOW or its OUTPUT_FACTOR variant and calls shadow render-state setup with stage3.',
                            'feature7_mode13':'Reflection bound on sampler1; Initial alias +0x22c selects ENV_FOG_SHADOW; shadow setup on stage2 plus spotlight setup.',
                            'ordinary_feature7':'Previously executed selector chooses mode8 and diffuse-only pixel shader; ENV_BUMP availability does not establish its use.'},
            'limitations':['Initial shader aliases are verified; later alias changes are not exhaustively audited. Per-object eligibility computation, all material passes and actual runtime lighting states remain to be reconstructed.',
                           'This does not prove ENV_BUMP is unused throughout the game.',
                           'DP3 bump interpretation, shadow textures/matrices and GPU comparison remain open.']}
    (root/'docs/evidence/week-017-shadow-material-modes.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print('PASS: feature7 alternate modes11/13 traced to distinct shadow shader paths')


if __name__=='__main__':main()
