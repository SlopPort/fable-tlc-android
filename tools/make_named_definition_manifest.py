"""Independent selected definition payload hashes and own named/anonymous fixtures."""
import hashlib,json,struct,sys,zlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Cursor,definition_index
from tools.audit_engine_alpha import payload
from tools.make_engine_policy_fixtures import tag
from tools.object_definition import parse_object
from tools.make_mesh_manifest import entries as mesh_entries

def container(rows,payloads,tail=b'',reverse=False):
 offsets=[];at=len(rows)*2
 for raw in payloads:offsets.append(at);at+=len(raw)
 if reverse:offsets[1]=offsets[0]-1
 raw=struct.pack('<'+'H'*len(offsets),*offsets)+b''.join(payloads);packed=zlib.compress(raw)+tail
 return b'\0'+struct.pack('<III',0,0xa8e36c34,len(rows))+b''.join(struct.pack('<III',*r) for r in rows)+struct.pack('<I5I',2,0,0,len(rows),len(packed),len(packed))+packed

def main():
 data=Path(sys.argv[1]);folder=Path(sys.argv[2]);folder.mkdir(parents=True,exist_ok=True);names=(data/'CompiledDefs/names.bin').read_bytes();game=(data/'CompiledDefs/game.bin').read_bytes();c=Cursor(names);c.take(8);count=c.u32();c.take(8);strings={}
 for _ in range(count):
  c.u32();ref=c.pos-20;end=names.index(0,c.pos);strings[ref]=c.take(end-c.pos).decode('ascii');c.take(1)
 meshes=list(mesh_entries(data/'graphics/graphics.big'));mesh_by_id={r['id']:r for r in meshes if r['bank']=='MBANK_ALLMESHES'}
 catalog=definition_index(data/'CompiledDefs/names.bin',data/'CompiledDefs/game.bin')['definitions'];records=[];indices=[catalog[n]['global_index'] for n in ['ENGINE','ENVIRONMENT','OBJECT_OAKVALE_FENCE_01','OBJECT_SHOP_SIGN_TAVERN','CREATURE_HERO_FATHER']]+[9136,9132,0,struct.unpack_from('<I',game,9)[0]-1]
 for index in indices:
  type_ref,name_ref,local=struct.unpack_from('<iiI',game,13+index*12);raw,chunk=payload(game,index);records.append({'name':strings.get(name_ref,''),'type':strings[type_ref],'global_index':index,'class_index':local,'payload_bytes':len(raw),'payload_sha256':hashlib.sha256(raw).hexdigest(),'chunk':chunk,**({'object_parameters':parse_object(raw),'mesh_binding':{k:v for k,v in mesh_by_id[parse_object(raw)['Graphic']['bank_index']].items() if k!='info'}} if strings[type_ref]=='OBJECT' else {})})
 entries=bytearray();refs={}
 for name in ['OBJECT','OWN_OBJECT','CREATURE','SECOND_OBJECT']:
  refs[name]=len(entries)+4;entries+=struct.pack('<I',tag(name))+name.encode()+b'\0'
 own_names=struct.pack('<5I',0x7ab1e,0xa8e36c34,4,len(entries)+4,0)+entries
 rows=[(refs['OBJECT'],refs['OWN_OBJECT'],7),(refs['OBJECT'],0xffffffff,8),(refs['CREATURE'],refs['SECOND_OBJECT'],0xffffffff),(refs['OBJECT'],refs['OBJECT'],1)]
 bodies=[b'own-object\0',b'own-anonymous\0',b'own-creature\0',b'own-class\0'];valid=container(rows,bodies);(folder/'definition-names.bin').write_bytes(own_names);(folder/'definition-game.bin').write_bytes(valid)
 bad_names=bytearray(own_names);bad_names[20]^=1;(folder/'definition-bad-names.bin').write_bytes(bad_names)
 bad=[]
 def save(label,rows_=rows,bodies_=bodies,**kwargs):
  name='definition-'+label+'.bin';(folder/name).write_bytes(container(rows_,bodies_,**kwargs));bad.append(name)
 save('bad-type-ref',[(0xfffffffe,*rows[0][1:])]+rows[1:]);save('bad-name-ref',[rows[0],(refs['OBJECT'],0xfffffffe,8)]+rows[2:]);save('ambiguous',[rows[0],(refs['OBJECT'],refs['OWN_OBJECT'],8)]+rows[2:]);save('wrong-class',[(refs['CREATURE'],refs['OWN_OBJECT'],7)]+rows[1:]);save('trailing-zlib',tail=b'extra');save('unordered',reverse=True);save('oversized',bodies_=bodies[:3]+[b'X'*65536])
 def own_mesh_bank(groups):
  body=bytearray(b'\0'*16);directory=[]
  for bank,records in groups:
   body+=b'x';payload_offset=len(body)-1;toc=bytearray()
   for name,kind in records:
    text=name.encode()+b'\0';toc+=struct.pack('<6I',42,7704,kind,1,payload_offset,0)+struct.pack('<I',len(text))+text+struct.pack('<3I',0,0,0)
   offset=len(body);body+=toc;directory.append((bank,len(records),offset,len(toc)))
  footer=len(body);body+=struct.pack('<I',len(directory))
  for bank,count,offset,length in directory:body+=bank.encode()+b'\0'+struct.pack('<5I',0,count,offset,length,1)
  struct.pack_into('<4sIII',body,0,b'BIGB',100,footer,len(body)-footer);return body
 for filename,groups in [('binding-own.big',[('MBANK_ENGINE',[('COLLISION',1)]),('MBANK_ALLMESHES',[('OWN_STATIC',1)])]),('binding-duplicate.big',[('MBANK_ALLMESHES',[('OWN_A',1),('OWN_B',1)])]),('binding-kind.big',[('MBANK_ALLMESHES',[('OWN_UNSUPPORTED',2)])])]:
  (folder/filename).write_bytes(own_mesh_bank(groups))
 report={'schema':1,'scope':'Exact payload and table metadata, not object field or appearance binding','names_sha256':hashlib.sha256(names).hexdigest(),'game_sha256':hashlib.sha256(game).hexdigest(),'records':records,'own_bad_games':bad,'own_payloads':[b.decode('ascii') for b in bodies],'limitations':['Component references and Graphic/appearance interpretation remain separate work.','A global table index is not a class-local index; anonymous definitions are represented by an empty name.']}
 (folder/'named-definitions-expected.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print('Generated nine independent named/anonymous definition references and own invalid containers')

if __name__=='__main__':main()
