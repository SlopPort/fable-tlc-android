"""Prologue placement hashes and separately stored original Windows matrix observations."""
import hashlib,json,re,struct,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,blocks,parse_tng

def f32(x):return struct.unpack('<f',struct.pack('<f',float(x)))[0]
def canonical(records):
 out=bytearray()
 for r in records:
  for key in ['uid','kind','section','definition','script','physics']:
   value=r[key].encode('utf-8');out+=struct.pack('<I',len(value))+value
  out+=struct.pack('<3f?',*r['position'],r['oriented'])
  if r['oriented']:out+=struct.pack('<6f',*r['up'],*r['forward'])
  out+=struct.pack('<f?',r['scale'],r['scale_explicit'])
 return bytes(out)

def canonical_layout(layout):
 out=bytearray(struct.pack('<II',layout['map_uid_count'],layout['thing_manager_uid_count']))
 def text(value):
  raw=value.encode('utf-8');out.extend(struct.pack('<I',len(raw))+raw)
 def strings(values):
  out.extend(struct.pack('<I',len(values)))
  for value in values:text(value)
 strings(layout['initial_quests']);out.extend(struct.pack('<I',len(layout['maps'])))
 for m in layout['maps']:
  out.extend(struct.pack('<II',m['id'],m['uid']));text(m['level']);text(m['script']);out.extend(struct.pack('<3f??',*m['origin'],m['sea'],m['proximity']))
 out.extend(struct.pack('<I',len(layout['regions'])))
 for r in layout['regions']:
  out.extend(struct.pack('<I',r['id']));text(r['name']);strings(r['contains']);strings(r['sees'])
 return bytes(out)

def main():
 root=Path(__file__).resolve().parents[1];data=Path(sys.argv[1]);output=Path(sys.argv[2]);folder=root/'build/placement-oracle';folder.mkdir(parents=True,exist_ok=True)
 world_source=data/'Levels/FinalAlbion.wld';world_bytes=world_source.read_bytes();(folder/'source.wld').write_bytes(world_bytes);text=world_bytes.decode('ascii');maps=blocks(text,'Map');regions=blocks(text,'Region');region=next(r for r in regions if r['fields'].get('RegionName')==['StartOakVale']);wad=Wad(data/'Levels/FinalAlbion.wad');cases=[];results=[];native_inputs=[];selected_static=[];selected_batch=[]
 for path in region['fields']['ContainsMap']:
  suffix=path.replace('\\','/').split('/')[-1][:-4];m=next(m['fields'] for m in maps if m['fields']['LevelName'][0].replace('\\','/').split('/')[-1].lower()==suffix.lower()+'.lev');name='Data/Levels/'+m['LevelName'][0][:-4]+'.tng';raw=wad.read(name);entities=parse_tng(raw);origin=[f32(m['MapX'][0]),f32(m['MapY'][0]),0];records=[];begin=len(cases)
  for e in entities:
   f=e['fields'];physics=[c for c in e['components'] if c in ('CTCPhysicsStandard','CTCPhysicsNavigator','CTCPhysicsLight')]
   if len(physics)!=1:raise ValueError('Expected unique physics component')
   keys=['RHSet'+v+a for v in ['Up','Forward'] for a in 'XYZ'];present=sum(k in f for k in keys)
   if present not in (0,6):raise ValueError('Partial source orientation')
   r={'uid':e['uid'],'kind':e['kind'],'section':e['section'],'definition':f['DefinitionType'],'script':f['ScriptName'],'physics':physics[0],'position':[f32(x) for x in e['position']],'oriented':present==6,'scale':f32(f.get('ObjectScale',1)),'scale_explicit':'ObjectScale' in f}
   if r['oriented']:
    r['up']=[f32(f['RHSetUp'+a]) for a in 'XYZ'];r['forward']=[f32(f['RHSetForward'+a]) for a in 'XYZ'];cases.append([f32(a+b) for a,b in zip(origin,r['position'])]+r['up']+r['forward']+[f32(r['scale']*f32(.01))])
   if r['oriented'] and r['definition'] in ['OBJECT_OAKVALE_FENCE_01','OBJECT_SHOP_SIGN_TAVERN'] and not any(s['definition']==r['definition'] for s in selected_static):selected_static.append({'uid':r['uid'],'definition':r['definition'],'level':m['LevelName'][0],'matrix_index':len(cases)-1})
   if suffix.lower()=='startoakvalewest' and r['oriented'] and ((r['definition']=='OBJECT_OAKVALE_FENCE_01' and sum(s['definition']==r['definition'] for s in selected_batch)<2) or (r['definition']=='OBJECT_SHOP_SIGN_TAVERN' and not any(s['definition']==r['definition'] for s in selected_batch))):selected_batch.append({'uid':r['uid'],'definition':r['definition'],'level':m['LevelName'][0],'matrix_index':len(cases)-1})
   records.append(r)
  local=folder/(suffix+'.tng');local.write_bytes(raw);native_inputs.append((local,records));results.append({'name':name,'source_sha256':hashlib.sha256(raw).hexdigest(),'entities':len(records),'oriented':len(cases)-begin,'matrix_begin':begin,'origin':origin,'records_sha256':hashlib.sha256(canonical(records)).hexdigest()})
 if len(cases)!=976 or sum(m['entities'] for m in results)!=980:raise ValueError('Prologue placement population changed')
 (folder/'inputs.bin').write_bytes(struct.pack('<I',len(cases))+b''.join(struct.pack('<10f',*v) for v in cases))
 subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-placement-oracle.ps1'),'-PackedInput',str(folder/'inputs.bin'),'-FloatOutput',str(folder/'windows.bin')],check=True,cwd=root,timeout=120)
 for path,records in native_inputs:
  actual=json.loads(subprocess.check_output([str(folder/'reader.exe'),str(path)],text=True))['entities']
  if canonical(actual)!=canonical(records):raise ValueError('Native host placement records differ: '+path.name)
 initial=re.search(r'^START_INITIAL_QUESTS;\s*$(.*?)^END_INITIAL_QUESTS;',text,re.M|re.S)
 if not initial:raise ValueError('Missing initial quest list')
 layout={'map_uid_count':int(re.search(r'^MapUIDCount (\d+);',text,re.M)[1]),'thing_manager_uid_count':int(re.search(r'^ThingManagerUIDCount (\d+);',text,re.M)[1]),'initial_quests':[line.strip()[:-1] for line in initial[1].splitlines() if line.strip()],'maps':[],'regions':[]}
 for m in maps:
  f=m['fields'];layout['maps'].append({'id':m['id'],'uid':int(f['MapUID'][0]),'level':f['LevelName'][0],'script':f['LevelScriptName'][0],'origin':[f32(f['MapX'][0]),f32(f['MapY'][0]),0],'sea':f['IsSea'][0]=='TRUE','proximity':f['LoadedOnPlayerProximity'][0]=='TRUE'})
 for r in regions:
  f=r['fields'];layout['regions'].append({'id':r['id'],'name':f['RegionName'][0],'contains':f.get('ContainsMap',[]),'sees':f.get('SeesMap',[])})
 native_layout=json.loads(subprocess.check_output([str(folder/'reader.exe'),str(world_source),'layout'],text=True))
 if canonical_layout(native_layout)!=canonical_layout(layout):raise ValueError('Native host WLD differs from independent parser')
 layout_reference={'source_sha256':hashlib.sha256(world_bytes).hexdigest(),'records_sha256':hashlib.sha256(canonical_layout(layout)).hexdigest(),'maps':len(maps),'regions':len(regions),'references':sum(len(r['contains'])+len(r['sees']) for r in layout['regions']),'initial_quests':len(layout['initial_quests'])}
 if (layout_reference['maps'],layout_reference['regions'],layout_reference['references'])!=(398,141,1325):raise ValueError('Unexpected world layout population')
 windows=(folder/'windows.bin').read_bytes()
 if len(windows)!=4+976*48 or struct.unpack_from('<I',windows)[0]!=976:raise ValueError('Incomplete original matrix observations')
 report={'schema':1,'scope':'Native serialized placement/WLD extraction; original Windows matrix builder with explicit appearance scale1, not definition/model binding or activation','layout':layout_reference,'maps':results,'selected_static':selected_static,'selected_batch':selected_batch,'entities':980,'oriented':976,'position_only':4,'windows_sha256':hashlib.sha256(windows).hexdigest(),'windows_bytes':len(windows),'original_helper_sha256':hashlib.sha256((folder/'oracle.exe').read_bytes()).hexdigest(),'native_host_records_exact':True,'limitations':['Section activation and appearance definition scaling remain unresolved.','Position-only records have no invented orientation; matrix output omits them.','Windows matrix observations and WLD source are separate user-device data, never test APK payloads.']}
 output.parent.mkdir(parents=True,exist_ok=True);output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print('PASS: 980 exact native placement records; 976 bounded original Windows matrix observations')

if __name__=='__main__':main()
