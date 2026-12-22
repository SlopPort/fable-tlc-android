"""Own ENVIRONMENT containers and malformed variants, no retail payloads."""
from pathlib import Path
import json,struct,subprocess,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from make_engine_policy_fixtures import container,tag
root=Path(__file__).resolve().parents[1];folder=Path(sys.argv[1]);folder.mkdir(parents=True,exist_ok=True)
revision=subprocess.check_output(['git','-C',str(root/'upstream/FableDecomp'),'rev-parse','HEAD'],text=True).strip()
if revision!='3a03a83e406951c6c3d87b0ba03946b02676ad71':raise ValueError('Schema revision differs')
fields=json.loads(subprocess.check_output(['git','-C',str(root/'upstream/FableDecomp'),'show','HEAD:ghidra_out/def_schema.json']))['CEnvironmentDef']['fields']
def payload(texture='own_lighting.tga',rows=(1,2,3,5)):
 result=bytearray([1,0,1,0,0]);offsets=[]
 for i,field in enumerate(fields):
  result+=struct.pack('<I',tag(field['name']));offsets.append(len(result))
  result+=(texture.encode()+b'\0') if i==0 else struct.pack('<I',rows[i-1] if i<=4 else 0)
 return result,offsets
entry=struct.pack('<I',tag('ENVIRONMENT'))+b'ENVIRONMENT\0';names=struct.pack('<5I',0x7ab1e,0xa8e36c34,1,len(entry)+4,0)+entry
(folder/'environment-names.bin').write_bytes(names);bad=bytearray(names);bad[20]^=1;(folder/'environment-bad-names.bin').write_bytes(bad)
valid,offsets=payload();(folder/'environment-game.bin').write_bytes(container(valid))
bad=bytearray(valid);bad[offsets[-1]-4]^=1;(folder/'environment-bad-tag.bin').write_bytes(container(bad))
(folder/'environment-bad-trailing.bin').write_bytes(container(valid+b'x'))
(folder/'environment-bad-zlib.bin').write_bytes(container(valid,b'x'))
bad,_=payload('../escape.tga');(folder/'environment-bad-path.bin').write_bytes(container(bad))
bad,_=payload(rows=(1,2,3,1024));(folder/'environment-bad-row.bin').write_bytes(container(bad))
bad=bytearray(valid);i=next(i for i,f in enumerate(fields) if f['type']=='float');struct.pack_into('<I',bad,offsets[i],0x7fc00000);(folder/'environment-bad-float.bin').write_bytes(container(bad))
print('Generated own ENVIRONMENT definitions and seven malformed variants')
