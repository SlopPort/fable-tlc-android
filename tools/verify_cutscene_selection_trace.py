"""Check bounded original cutscene vector selection, without full scene execution."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 rows=[line.split() for line in a.trace.read_text(encoding='utf-8-sig').splitlines()]
 initial=[list(map(int,r[1:])) for r in rows if r[0]=='initial']
 transition=[list(map(int,r[1:])) for r in rows if r[0]=='transition']
 layout=[list(map(int,r[1:])) for r in rows if r[0]=='layout']
 assert len(initial)==4 and len(transition)==48 and len(layout)==8 and len(rows)==60
 assert len({tuple(r[:3]) for r in transition})==48
 for mode,offset in initial:assert offset==(0x6c if mode==1 else 0x3c)
 for mode,count,index,selected,clears,preloads,final_mode,final_index in transition:
  change=mode==1 and (count==0 or index==count-1)
  assert [selected,clears,preloads,final_mode,final_index]==([0x3c,1,1,0,-1] if change else [0,0,0,mode,index])
 offsets=[0x3c,0x48,0x6c,0x54,0x60,0x78,0x84,0x90]
 assert layout==list(map(list,enumerate(offsets)))
 pe=Pe(a.exe)
 # Retail prologue locates EBP at entry ESP-0x6c; +0x78 is the third stack argument.
 assert pe.read(0xcbfb7d,10)==bytes.fromhex('55b8dc1800008d6c2498')
 assert pe.read(0xdbb228,8)==bytes.fromhex('6a016a006a006a00')
 assert pe.string(0x12d97c4)=='CS_OAKVALE_INTRO_THERESA'
 assert pe.string(0x12fb758)=='CCutsceneDef'
 assert pe.read(0xf2a164,8)==bytes.fromhex('c7442410d0a0f200')
 assert pe.read(0xf2a0e3,5)==bytes.fromhex('e918fcffff')
 assert pe.read(0xf29d29,6)==bytes.fromhex('c706e0b62f01')
 assert struct.unpack('<I',pe.read(0x12fb6e0+18*4,4))[0]==0xf2a1d0
 assert pe.read(0xdbb238,5)==bytes.fromhex('e84049f0ff')
 blocks=[(0xcbfd95,0xcbfdce),(0xcd17fd,0xcd1844),(0xf2a1d0,0xf2a23b),(0xcbfb7d,0xcbfb8c),(0xdbb218,0xdbb23d),(0xf2a13f,0xf2a171),(0xf29d00,0xf29d90)]
 result={'status':'pass','scope':'Original x86 initial vector selection, setup-to-macro transition and eight field-transfer addresses executed with authored vector/clear/preloader/transfer spies; static retail Theresa call argument audit. No full interpreter or original actor creation acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'initial_cases':initial,'transition_cases':transition,'transfer_offsets_serialized_order':offsets,'field_mapping':dict(zip(['Macro','SkipCond','SetupCond','Lights','LightScene','Sound','Answer0','Answer1'],offsets)),'mapping_basis':'Retail CCutsceneDef factory/constructor/vtable transfer order correlated with independently parsed tagged payload order; actual string deserializer was replaced with a recording spy.','theresa_call':{'site':'0x00dbb238','name':'CS_OAKVALE_INTRO_THERESA','stack_arguments':[0,0,0,1],'initial_vector_offset':60,'setup_mode':False},'original_blocks':[{'start':hex(start),'end_exclusive':hex(end),'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()} for start,end in blocks],'limitations':['No full engine scene call executed','No audio, rendering, actor/controller creation or command execution','Setup mode only matches byte1; remaining mode meanings unresolved','Normal Theresa call starts Macro; SetupCond is not automatically prepended by this call']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-selection-oracle.cpp','tools/verify_cutscene_selection_trace.py','verify-cutscene-selection-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS: 4 initial selections, 48 transition cases, 8 transfer addresses; Theresa starts Macro')
if __name__=='__main__':main()
