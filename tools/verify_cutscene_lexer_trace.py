"""Retain original lexer observations without redistributing scene command text."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--manifest',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 manifest=json.loads(a.manifest.read_text(encoding='utf-8'));rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==len(manifest)
 cases=[];parsed=[]
 for index,(line,meta) in enumerate(zip(rows,manifest)):
  parts=line.split('\t');assert len(parts)==15 and int(parts[0])==index;values=[bytes.fromhex(v).decode('ascii') for v in parts[1:]];parsed.append(values)
  case=dict(meta);case['sha256']=hashlib.sha256(b'\0'.join(v.encode('ascii') for v in values)).hexdigest()
  if 'own' in case:case['expected']=values
  cases.append(case)
 assert parsed[3][:2]==['HERO','.Teleport MARK,FALSE'] and parsed[3][2:4]==['MARK','FALSE']
 assert parsed[4][:2]==['','HERO.Teleport']
 assert parsed[10][2:4]==['hello, world','TRUE']
 assert parsed[11][2:4]==['ab','cd']
 assert parsed[17][-2:]==['TEN','ELEVEN']
 assert parsed[19][2]=='0WRAP' and parsed[19][-2:]==['TENPLUS10','ELEVENTAIL11']
 pe=Pe(a.exe);blocks=[(0xcc0216,0xcc03b5),(0x99ec70,0x99ed04),(0x99e5a0,0x99e5e5)]
 result={'status':'pass','scope':'Original lexical control-flow block executed with authored CCharString storage/find/substring/append primitives; no verb dispatch, variable substitution or actor resolution.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'cases':cases,'reset_before_case':sum('own' in c for c in manifest),'original_blocks':[{'start':hex(s),'end_exclusive':hex(e),'sha256':hashlib.sha256(pe.read(s,e-s)).hexdigest()} for s,e in blocks],'limitations':['Original string allocation/interning/reference counting replaced','Substring and find primitives follow statically inspected original helpers; they are authored replacements','Parser starts fresh at first original scene line; state otherwise retained across lines, not full scene execution','Variable substitution and dispatch prefix matching excluded']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-lexer-oracle.cpp','tools/make_cutscene_lexer_inputs.py','tools/verify_cutscene_lexer_trace.py','tests/fixtures/cutscene-lexer-lines.txt','verify-cutscene-lexer-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(f'PASS: {len(rows)} original lexical observations, including retained arguments 11/12 and comma wrap')
if __name__=='__main__':main()
