"""Independent selected CCutsceneDef hashes; excludes all original command text."""
from pathlib import Path
import hashlib,json,struct,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
from tools.make_engine_policy_fixtures import tag

root=Path(sys.argv[1])/'CompiledDefs';output=Path(sys.argv[2]);output.parent.mkdir(parents=True,exist_ok=True)
source=(root/'script.bin').read_bytes();catalog=definition_index(root/'names.bin',root/'script.bin')['definitions'];records=[]
for name in ['CS_OAKVALE_INTRO_THERESA','CS_OAKVALE_INTRO_THERESA_MEET','CS_OAKVALE_INTRO_THERESA_MEET_YES','CS_ARENA_ROUND_1']:
    entry=catalog[name];assert entry['class']=='CCutsceneDef';raw,_=payload(source,entry['global_index'])
    assert raw[:5]==bytes([1,0,1,0,0]);at=5;arrays=[]
    for field in ['Macro','SkipCond','SetupCond','Lights','LightScene','Sound','Answer0','Answer1']:
        ident,count=struct.unpack_from('<II',raw,at);at+=8;assert ident==tag(field) and count<=4096;commands=[]
        for _ in range(count):
            end=raw.index(0,at);value=raw[at:end];assert len(value)<=32768 and all(c==9 or 32<=c<=126 for c in value);commands.append(value);at=end+1
        arrays.append({'name':field,'count':count,'sha256':hashlib.sha256(b'\0'.join(commands)).hexdigest()})
    assert at==len(raw)
    records.append({'name':name,'global_index':entry['global_index'],'payload_sha256':hashlib.sha256(raw).hexdigest(),'arrays':arrays})
output.write_text(json.dumps({'script_bin_sha256':hashlib.sha256(source).hexdigest(),'records':records},indent=2)+'\n',encoding='utf-8')
print('Generated four independent cutscene array manifests; original command text excluded')
