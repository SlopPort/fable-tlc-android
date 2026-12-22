"""Recover bounded, observed quest-registration anchors, without executing Fable.exe.

Addresses originate in the pinned FableDecomp QUEST_SCRIPTS.md. This tool verifies
their bytes/mappings in the supplied PE and retains derived metadata, not code dumps.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fingerprint import fingerprint


class Pe:
    def __init__(self, path):
        self.path=Path(path); self.data=self.path.read_bytes(); self.identity=fingerprint(self.data)
        pe=struct.unpack_from('<I',self.data,60)[0]; optional=pe+24
        self.base=struct.unpack_from('<I',self.data,optional+28)[0]
        table=optional+struct.unpack_from('<H',self.data,pe+20)[0]
        self.sections=[]
        for i in range(struct.unpack_from('<H',self.data,pe+6)[0]):
            _,_,rva,size,offset=struct.unpack_from('<8sIIII',self.data,table+40*i)
            self.sections.append((self.base+rva,size,offset))
    def read(self,va,length):
        for start,size,offset in self.sections:
            if start<=va and va-start+length<=size:
                result=self.data[offset+va-start:offset+va-start+length]
                if len(result)==length:return result
        raise ValueError('Address outside file-backed PE sections')
    def string(self,va):
        try:
            out=bytearray()
            for i in range(128):
                c=self.read(va+i,1)[0]
                if c==0:return out.decode('ascii')
                if c<32 or c>126:return None
                out.append(c)
        except ValueError:return None
        return None


def disassemble(objdump,pe,start,end):
    return subprocess.run([str(objdump),'--disassemble','--no-show-raw-insn',f'--start-address={hex(start)}',f'--stop-address={hex(end)}',str(pe.path)],check=True,capture_output=True,text=True,timeout=30).stdout


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe',type=Path);parser.add_argument('--objdump',type=Path,required=True);parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args();pe=Pe(args.exe)
    text=disassemble(args.objdump,pe,0x00cd52d0,0x00cdb356)
    records=[];name=None;allocator=None;allocation_site=None
    for line in text.splitlines():
        instruction=re.match(r'\s*([0-9a-f]+):\s*(.*)',line)
        if not instruction:continue
        address,body=int(instruction[1],16),instruction[2]
        push=re.search(r'pushl\s+\$0x([0-9a-f]+)',body)
        if push:
            literal=pe.string(int(push[1],16))
            if literal and re.match(r'^(Q_|QS_|V_|Global_|Personal|CS_|Expression_|Hero)',literal):name=literal
        allocation=re.search(r'movl\s+\$0x([0-9a-f]+),\s*0x20\(%esp\)',body)
        if allocation:allocator=int(allocation[1],16);allocation_site=address
        if re.search(r'calll\s+0xcb5c90\b',body):
            if name and allocator:records.append({'name':name,'allocator':allocator,'allocation_assignment':allocation_site,'registration_call':address})
            name=None;allocator=None
    selected=[]
    for record in records:
        if not re.search(r'Sunnyvale|NewOakValeIntro',record['name'],re.I):continue
        code=disassemble(args.objdump,pe,record['allocator'],record['allocator']+128)
        vtable=re.search(r'movl\s+\$0x([0-9a-f]+),\s*\(%esi\)',code)
        item={k:hex(v) if isinstance(v,int) else v for k,v in record.items()}
        if not vtable:
            calls=[int(x,16) for x in re.findall(r'calll\s+0x([0-9a-f]+)',code)]
            candidates=[x for x in calls if x!=0xbfea1a]
            if candidates:
                constructor=candidates[0]
                constructor_code=disassemble(args.objdump,pe,constructor,constructor+512)
                vtable=re.search(r'movl\s+\$0x([0-9a-f]+),\s*\(%(?:esi|edi|ebx|ebp)\)',constructor_code)
                item['constructor_candidate']=hex(constructor)
        if vtable:
            address=int(vtable[1],16);pointers=struct.unpack('<5I',pe.read(address,20))
            for pointer in pointers:pe.read(pointer,1)
            item['vtable']=hex(address)
            item['lifecycle_slots']=[hex(p) for p in pointers]
            item['slot_roles_from_upstream']=['destructor','RegisterMain','Main','Init','OnPersist']
            item['main_prefix_sha256']=hashlib.sha256(pe.read(pointers[2],32)).hexdigest()
        selected.append(item)
    report={'schema':1,'executable_sha256':pe.identity['sha256'],'method':'Local LLVM disassembly, mapped string references and vtable reads; target never executed',
            'registration_function':'0x00cd52d0','add_script':'0x00cb5c90','recognized_registrations':len(records),'prologue_registrations':selected,
            'limitations':['Lifecycle roles rely on pinned upstream evidence; raw slot pointers are locally verified.','No reconstruction or behavioral equivalence is established.','Virtual dispatches in Main still require object/type recovery.']}
    args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(report,indent=2))


if __name__=='__main__':main()
