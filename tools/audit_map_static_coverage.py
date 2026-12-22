"""Read-only prologue population/decoder inventory; no activation or rendered coverage claim."""
import argparse
from collections import Counter
import hashlib,json,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,parse_tng,definition_index
from tools.audit_engine_alpha import payload
from tools.object_definition import parse_object
from tools.make_mesh_manifest import entries


def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('data',type=Path);ap.add_argument('--output',type=Path,required=True);args=ap.parse_args();root=Path(__file__).resolve().parents[1];work=root/'build/map-static-audit';work.mkdir(parents=True,exist_ok=True)
 names=args.data/'CompiledDefs/names.bin';game=args.data/'CompiledDefs/game.bin';graphics=args.data/'graphics/graphics.big';catalog=definition_index(names,game)['definitions'];game_bytes=game.read_bytes();mesh_rows=[r for r in entries(graphics) if r['bank']=='MBANK_ALLMESHES'];meshes={r['id']:r for r in mesh_rows}
 if len(meshes)!=len(mesh_rows):raise ValueError('Duplicate explicit-bank mesh identifiers')
 wad=Wad(args.data/'Levels/FinalAlbion.wad');selected={};maps=[];records=[];definition_cache={}
 for level in ['StartOakValeWest','StartOakvaleMemorialGarden','StartOakValeEast']:
  path='Data/Levels/FinalAlbion/'+level+'.tng';raw=wad.read(path);entities=parse_tng(raw);local=[]
  for e in entities:
   definition=e['fields'].get('DefinitionType','');r={'definition':definition,'kind':e['kind'],'section':e['section']};record=catalog.get(definition)
   if e['kind']!='Object':r['reason']='placement_kind:'+e['kind']
   elif not record:r['reason']='definition_missing'
   elif record['class']!='OBJECT':r['reason']='definition_class:'+record['class']
   else:
    if definition not in definition_cache:
     try:definition_cache[definition]=(parse_object(payload(game_bytes,record['global_index'])[0]),None)
     except ValueError as exc:definition_cache[definition]=(None,str(exc))
    parameters,error=definition_cache[definition]
    if error:r['reason']='definition:'+error
    elif not all('RHSet'+v+a in e['fields'] for v in ['Up','Forward'] for a in 'XYZ'):r['reason']='orientation_absent'
    elif not parameters['IsDrawable']:r['reason']='definition_not_drawable'
    else:
     g=parameters['Graphic'];mesh=meshes.get(g['bank_index']);r['graphic_type']=g['type'];r['mesh_id']=g['bank_index']
     if g['type']!=5:r['reason']='graphic_type:'+str(g['type'])
     elif not mesh:r['reason']='mesh_id_missing'
     elif mesh['kind']!=1:r['reason']='mesh_kind:'+str(mesh['kind'])
     else:r['reason']='native_pending';selected[mesh['id']]=mesh
   local.append(r);records.append(r)
  maps.append({'name':path,'source_sha256':hashlib.sha256(raw).hexdigest(),'entities':len(local),'records':local})
 queries=work/'queries.tsv';observations=work/'native.jsonl';queries.write_text(''.join('MBANK_ALLMESHES\t'+str(i)+'\n' for i in sorted(selected)),encoding='ascii')
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'audit-map-static.ps1'),'-Graphics',str(graphics.resolve()),'-Queries',str(queries),'-OutputPath',str(observations)],check=True,cwd=root,timeout=180)
 native=[json.loads(line) for line in observations.read_text(encoding='utf-8-sig').splitlines() if line];by_id={r['id']:r for r in native}
 if len(by_id)!=len(native) or set(by_id)!=set(selected):raise ValueError('Native observations do not cover exact query set')
 for r in records:
  if r['reason']=='native_pending':
   result=by_id[r['mesh_id']];r['reason']='native_decoded' if result['status']=='decoded' else 'native:'+result['reason']
 def summarize(rows):
  grouped={}
  for r in rows:
   key=(r['definition'],r['kind'],r['reason']);g=grouped.setdefault(key,{'definition':key[0],'kind':key[1],'reason':key[2],'instances':0,'sections':set()});g['instances']+=1;g['sections'].add(r['section'])
  return [{**g,'sections':sorted(g['sections'])} for g in grouped.values()]
 for m in maps:
  rows=m.pop('records');m['classification']=dict(Counter(r['reason'] for r in rows));m['definitions']=summarize(rows)
 result={'schema':1,'scope':'All serialized records in three prologue TNGs classified against current strict OBJECT/static decoder on Windows host; no active-world or Android population acceptance','entities':len(records),'classification':dict(Counter(r['reason'] for r in records)),'maps':maps,'unique_static_queries':len(native),'native_observations':native,'sources_sha256':{p:hashlib.sha256((root/p).read_bytes()).hexdigest() for p in ['tools/audit_map_static_coverage.py','tools/windows-static-mesh-audit.cpp','native/mesh.hpp','tools/object_definition.py']},'input_sha256':{'names':hashlib.sha256(names.read_bytes()).hexdigest(),'game':hashlib.sha256(game_bytes).hexdigest()},'limitations':['Includes all serialized sections without deciding activation.','Native decoded only means existing parser accepted framing/geometry; broad independent geometry conformance remains unproven.','Animated/other kinds, definition variants, materials, appearance scale and runtime bank selection remain separate work.']}
 args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps({'entities':len(records),'unique_static_queries':len(native),'classification':result['classification']},indent=2))


if __name__=='__main__':main()
