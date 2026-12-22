"""Independent camera component metadata from current user WAD/WLD, no payloads."""
import sys,re,json,struct,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,blocks,parse_tng
def f32(value):return struct.unpack('<f',struct.pack('<f',float(value)))[0]
def bits(value):return struct.unpack('<I',struct.pack('<f',value))[0]
def coord(value):
 match=re.fullmatch(r'C3DCoordF\(([^()]*)\)',value);assert match
 out=[f32(x.strip()) for x in match[1].split(',')];assert len(out)==3;return out
def main():
 data=Path(sys.argv[1]);output=Path(sys.argv[2]);world=(data/'Levels/FinalAlbion.wld').read_bytes();maps=blocks(world.decode('ascii'),'Map');region=next(r for r in blocks(world.decode('ascii'),'Region') if r['fields'].get('RegionName')==['StartOakVale']);wad=Wad(data/'Levels/FinalAlbion.wad');cases=[];sources=[]
 for path in region['fields']['ContainsMap']:
  suffix=path.replace('\\','/').split('/')[-1][:-4];m=next(m['fields'] for m in maps if m['fields']['LevelName'][0].replace('\\','/').split('/')[-1].lower()==suffix.lower()+'.lev');name='Data/Levels/'+m['LevelName'][0][:-4]+'.tng';raw=wad.read(name);origin=[f32(m['MapX'][0]),f32(m['MapY'][0]),0.0];source={}
  for match in re.finditer(r'NewThing\s+\w+;(.*?)EndThing;',raw.decode('ascii'),re.S):
   body=match[1];camera=re.search(r'StartCTCCameraPointScripted;(.*?)EndCTCCameraPointScripted;',body,re.S)
   if camera:
    uid=re.search(r'^UID (\d+);',body,re.M)[1];pairs=re.findall(r'^\s*([^\s;]+)\s+([^;]*);',camera[1],re.M);fields=dict(pairs);assert len(fields)==len(pairs)==25;source[uid]=fields
  for entity in parse_tng(raw):
   if entity['uid'] not in source:continue
   fields=source[entity['uid']];flags=0
   for i,key in enumerate(['CutInto','CutOutOf','TestAngleBeforeActivation','SelfTerminate','HeroIsSubject','IsCoordBaseRelativeToParent','UsingRelativeCoords','UsingRelativeOrientation']):assert fields[key] in ['TRUE','FALSE'];flags|=(fields[key]=='TRUE')<<i
   values=[f32(fields['FOV']),f32(fields['TransitionTime'])]
   for key in ['CoordBase','CoordAxisUp','CoordAxisFwd']:values+=coord(fields[key])
   for key in ['LookDirection','LookDirectionEnd','StartPos','EndPos']:values += [f32(fields[key+'.'+axis]) for axis in 'XYZ']
   local=[f32(x) for x in entity['position']];values+=local+origin+[f32(a+b) for a,b in zip(local,origin)]+[f32(entity['fields']['RHSet'+direction+axis]) for direction in ['Up','Forward'] for axis in 'XYZ'];assert len(values)==38
   cases.append({'uid':entity['uid'],'script':entity['fields']['ScriptName'],'definition':entity['fields']['DefinitionType'],'section':entity['section'],'map':suffix,'flags':flags,'bits':[bits(v) for v in values]})
  sources.append({'name':name,'sha256':hashlib.sha256(raw).hexdigest(),'cameras':len(source)})
 assert len(cases)==42
 output.parent.mkdir(parents=True,exist_ok=True);output.write_text(json.dumps({'scope':'Raw CTCCameraPointScripted fields and per-map parent placement; no camera evaluation/activation','world_sha256':hashlib.sha256(world).hexdigest(),'sources':sources,'cases':cases},indent=2)+'\n',encoding='utf-8');print('Prepared42 independent camera records /1596 float32 values')
if __name__=='__main__':main()
