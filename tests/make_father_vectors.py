"""Validate observed Windows rows and bind them to the exact original code blocks."""
import argparse
import hashlib
import json
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from prologue_code_anchors import Pe

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('input',type=Path);parser.add_argument('--output',type=Path,required=True)
parser.add_argument('--exe',type=Path,required=True);parser.add_argument('--report',type=Path,required=True)
args=parser.parse_args();data=(lambda b:b.decode('utf-16') if b[:2] in (b'\xff\xfe',b'\xfe\xff') else b.decode('utf-8-sig'))(args.input.read_bytes());rows=[];keys=set()
for line in data.splitlines():
    row=tuple(map(int,line.split('\t')))
    if len(row)!=5:raise ValueError('Malformed Windows oracle row')
    flag,reached,needed,after,needed_after=row
    if not (0<=flag<=255 and reached in (0,1) and needed in (0,1) and 0<=after<=255 and needed_after in (0,1)):raise ValueError('Out-of-range Windows observation')
    if (flag,reached) in keys:raise ValueError('Duplicate Windows input')
    keys.add((flag,reached));rows.append(row)
if keys!={(flag,reached) for flag in range(256) for reached in (0,1)}:raise ValueError('Missing Windows observations')
args.output.parent.mkdir(parents=True,exist_ok=True)
canonical=''.join('\t'.join(map(str,row))+'\n' for row in rows)
args.output.write_text(canonical,encoding='utf-8',newline='\n')
pe=Pe(args.exe)
report={'schema':1,'status':'pass','rows':len(rows),'host':'native x86 Windows process',
        'executable_sha256':pe.identity['sha256'],'observations_sha256':hashlib.sha256(args.output.read_bytes()).hexdigest(),
        'entity_binding':'NOVI_LiveFather','quest':'Q_NewOakValeIntro','function':'0x00DB86B0',
        'blocks':[{'address':hex(address),'bytes':size,'sha256':hashlib.sha256(pe.read(address,size)).hexdigest()} for address,size in ((0x00db878a,14),(0x00db891e,7))],
        'limits':['Only two original basic blocks execute; exits return through authored test stubs.','Surrounding engine calls, dialogue, scheduling, cancellation and full gameplay are not executed.','reached_commit_boundary is a test boundary input, not a recovered dialogue-success event.']}
args.report.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS: 512 observed native Windows rows; exact executable and two source block hashes recorded')
