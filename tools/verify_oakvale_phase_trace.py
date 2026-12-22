"""Check a bounded original x86 API trace; no claim about unexecuted engine methods."""
import argparse
import hashlib
import json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('trace',type=Path)
    parser.add_argument('--exe',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    expected=[(0x450,'Q__OakValeIntro_PostAttack',0),(0x460,'Q_NewOakValeIntro_PreAttack',0),(0xa18,'',0x41b80000),(0xa40,'ENVIRONMENT_OV_POSTATTACK',0)]
    rows=[line.split('\t') for line in args.trace.read_text(encoding='utf-8-sig').splitlines()]
    assert len(rows)==12
    for repeat in range(3):
        for index,(slot,text,value) in enumerate(expected):
            assert rows[repeat*4+index]==list(map(str,[repeat,index,slot,text,value]))
    pe=Pe(args.exe)
    start,end=0xdbe3c0,0xdbe456
    result={'status':'pass','scope':'Original x86 prefix invocation with authored string and API stubs; records call arguments/order only','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'original_prefix':{'start':hex(start),'end_exclusive':hex(end),'bytes':end-start,'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()},'repetitions':3,'trace':[{'slot':hex(slot),'text':text,'value_bits':value} for slot,text,value in expected],'trace_sha256':hashlib.sha256(args.trace.read_bytes()).hexdigest(),'limitations':['Original section/time/environment method bodies were replaced by recording stubs','Objective, cutscene and subsequent function suffix were not executed','No original trigger or campaign progression accepted']}
    result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-oakvale-phase-oracle.cpp','tools/verify_oakvale_phase_trace.py','verify-oakvale-phase-oracle.ps1']}
    args.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('PASS: 3 identical original x86 phase-prefix API traces (4 calls each)')

if __name__=='__main__':
    main()
