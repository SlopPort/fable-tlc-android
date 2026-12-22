"""Read cutscene command-array metadata without exporting original command text."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.audit_engine_alpha import payload
from tools.make_engine_policy_fixtures import tag
from world_inventory import definition_index

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('data',type=Path);p.add_argument('--output',type=Path,required=True)
    a=p.parse_args();root=a.data/'CompiledDefs';source=(root/'script.bin').read_bytes()
    entry=definition_index(root/'names.bin',root/'script.bin')['definitions']['CS_OAKVALE_INTRO_THERESA']
    assert entry['class']=='CCutsceneDef'
    raw,_=payload(source,entry['global_index']);assert raw[:5]==bytes([1,0,1,0,0]);at=5;arrays=[]
    for name in ['Macro','SkipCond','SetupCond','Lights','LightScene','Sound','Answer0','Answer1']:
        field,count=struct.unpack_from('<II',raw,at);at+=8
        assert field==tag(name) and count<=4096
        commands=[]
        for _ in range(count):
            end=raw.index(0,at);assert end-at<=32768
            text=raw[at:end].decode('ascii');assert all(32<=ord(c)<=126 for c in text)
            commands.append(text);at=end+1
        verbs=Counter();actors=set()
        for text in commands:
            verb=text.split()[0]
            if '.' in verb:actor,verb=verb.split('.',1);actors.add(actor)
            verbs[verb]+=1
        arrays.append({'name':name,'tag':hex(field),'commands':count,'verbs':dict(sorted(verbs.items())),'actors':sorted(actors),'command_text_sha256':hashlib.sha256(b'\0'.join(c.encode('ascii') for c in commands)).hexdigest()})
    assert at==len(raw)
    result={'status':'pass','scope':'Strict tagged string-array inventory; no scene execution or skip behavior accepted','name':'CS_OAKVALE_INTRO_THERESA','definition':entry,'payload_bytes':len(raw),'payload_sha256':hashlib.sha256(raw).hexdigest(),'script_bin_sha256':hashlib.sha256(source).hexdigest(),'field_names_source':'Pinned FableDecomp 3a03a83 ghidra_out/def_schema.json CCutsceneDef; matched by CRC tags, donor offsets unused','arrays':arrays,'source_sha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest()}
    a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS: all eight cutscene arrays consumed exactly; command text excluded from report')

if __name__=='__main__':main()
