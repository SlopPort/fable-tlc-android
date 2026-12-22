"""Private shipped GamePause lines plus authored float-token cases."""
import argparse,hashlib,json,struct,sys,random
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
from tools.make_engine_policy_fixtures import tag
OWN=[None,'','0','-0','1','-1','+2','0.5','.5','1.05','1e2','a1b2','1 2','--2','1-2','1.2.3','1.-2','nan','INF','0x10','0.1','0.3','16777217','9007199254740993','18446744073709551617','0.333333333333333333333333333333','1.000000059604644775390625','1.000000059604644775390626','1.000000059604644775390624','0.'+'9'*50,'9'*100,'0.'+'9'*5000]
for size in [8,16,24,37,38,39,40,300,310,500,4930,4932,4933,5000]:
 OWN.extend(['9'*size,'0.'+'0'*(size-1)+'1','-0.'+'9'*size])
rng=random.Random(740053)
for _ in range(128):OWN.append(''.join(rng.choice('0123456789.-+ abCe\t') for _ in range(rng.randrange(1,81))))
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('data',type=Path);p.add_argument('output',type=Path);a=p.parse_args();a.output.mkdir(parents=True,exist_ok=True);root=a.data/'CompiledDefs';source=(root/'script.bin').read_bytes();catalog=definition_index(root/'names.bin',root/'script.bin')['definitions'];lines=[];metadata=[];scenes=0
 fields=['Macro','SkipCond','SetupCond','Lights','LightScene','Sound','Answer0','Answer1']
 for name,entry in catalog.items():
  if entry['class']!='CCutsceneDef':continue
  scenes+=1;raw,_=payload(source,entry['global_index']);assert raw[:5]==(bytes(5) if name=='NULLDEF_CCutsceneDef' else bytes([1,0,1,0,0]));at=5
  for field in fields:
   ident,count=struct.unpack_from('<II',raw,at);at+=8;assert ident==tag(field)
   for index in range(count):
    end=raw.index(0,at);line=raw[at:end].decode('ascii');at=end+1
    if line.split(' ',1)[0].startswith('GamePause'):
     assert '\n' not in line and '\r' not in line;lines.append(line);metadata.append({'scene':name,'field':field,'index':index})
  assert at==len(raw)
 (a.output/'lines.txt').write_text('\n'.join(lines)+'\n',encoding='utf-8');(a.output/'metadata.json').write_text(json.dumps({'scenes':scenes,'script_bin_sha256':hashlib.sha256(source).hexdigest(),'lines':metadata,'own':OWN},indent=2)+'\n',encoding='utf-8')
 print(f'Prepared {len(lines)} candidate pause lines across {scenes} scenes')
if __name__=='__main__':main()
