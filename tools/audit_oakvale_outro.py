"""Bounded local evidence for the Oakvale outro; never exports retail code or assets."""
import argparse
import hashlib
import json
import re
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prologue_code_anchors import Pe
from world_inventory import Wad,parse_tng
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from capstone.x86_const import X86_OP_MEM,X86_OP_IMM

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe',type=Path)
    parser.add_argument('data',type=Path)
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    pe=Pe(args.exe)
    digest=hashlib.sha256(pe.data).hexdigest()
    if digest!='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':raise ValueError('Unsupported executable')
    md=Cs(CS_ARCH_X86,CS_MODE_32);md.detail=True
    factory=0xdac420;vtable=0x12d83a4;main_address=0xdb97a0
    assert struct.unpack('<I',pe.read(vtable+4,4))[0]==main_address
    factory_stores=[]
    for ins in md.disasm(pe.read(factory,160),factory):
        if ins.mnemonic=='mov' and len(ins.operands)==2:
            a,b=ins.operands
            if a.type==X86_OP_MEM and a.mem.disp==0 and b.type==X86_OP_IMM and b.imm==vtable:factory_stores.append(hex(ins.address))
    assert factory_stores==['0xdac454']
    binding_name=list(md.disasm(pe.read(0xdabb48,5),0xdabb48))[0]
    assert pe.string(binding_name.operands[0].imm)=='NOVI_Theresa'
    binding_factory=list(md.disasm(pe.read(0xdabb6f,7),0xdabb6f))[0]
    assert binding_factory.operands[1].imm==factory
    strings=[];commit=[]
    for ins in md.disasm(pe.read(main_address,7010),main_address):
        for operand in ins.operands:
            if operand.type==X86_OP_IMM:
                text=pe.string(operand.imm&0xffffffff)
                if text in ['M_TriggerOutro','CS_OAKVALE_INTRO_THERESA','Data\\Video\\1_raid_on_oak_vale_comp.xmv']:
                    strings.append({'instruction':hex(ins.address),'name':text})
        if ins.address==0xdbb2a7:
            assert ins.mnemonic=='mov' and ins.operands[0].mem.disp==0x50 and ins.operands[1].imm==1
            commit.append({'instruction':hex(ins.address),'quest_byte_offset':'0x50','value':1})
    assert len(strings)==3 and len(commit)==1
    wad=Wad(args.data/'Levels/FinalAlbion.wad')
    raw=wad.read('Data/Levels/FinalAlbion/StartOakValeWest.tng')
    markers=[r for r in parse_tng(raw) if r['fields']['ScriptName']=='M_TriggerOutro']
    assert len(markers)==1
    marker=markers[0]
    qst=(args.data/'Levels/FinalAlbion.qst').read_bytes()
    quest_names=['Q_NewOakValeIntro','Q_NewOakValeIntro_PreAttack','Q__OakValeIntro_PostAttack']
    registrations={name:re.findall(r'AddQuest\("'+re.escape(name)+r'",\s*(TRUE|FALSE)\);',qst.decode('ascii')) for name in quest_names}
    assert all(flags==['FALSE'] for flags in registrations.values())
    result={'status':'pass','scope':'Static binding, marker and flag-store evidence; not execution of the full Theresa script or attack','exe_sha256':digest,'theresa_binding':{'script_name':'NOVI_Theresa','factory_assignment':'0x00dabb6f','factory':hex(factory),'vtable':hex(vtable),'slot_1':hex(main_address),'body_bytes':7010,'body_sha256':hashlib.sha256(pe.read(main_address,7010)).hexdigest()},'outro_marker':{'uid':marker['uid'],'section':marker['section'],'map_local_position':marker['position'],'tng_sha256':hashlib.sha256(raw).hexdigest()},'relevant_string_immediates':strings,'phase_commit':commit,'qst_registrations':registrations,'qst_sha256':hashlib.sha256(qst).hexdigest(),'proximity_call':{'site':'0x00dba3f9','function':'0x00cbe2ff','radius_float_bits':'0x40000000','static_analysis':'Both objects must be valid; strict squared XYZ distance comparison; body not executed in this audit'},'limitations':['Marker coordinates are local to the TNG map','Other gates, coroutine state and script cancellation remain unresolved','The commit follows scene/movie call sites; blocking and completion semantics of those calls remain unverified']}
    result['audit_source_sha256']=hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    args.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('PASS: Theresa binding, outro marker, raid scene/movie references and phase commit mapped')

if __name__=='__main__':main()
