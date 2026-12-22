"""Prepare private original lexer inputs; published manifest contains only metadata."""
import argparse,json,struct
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.audit_engine_alpha import payload
from world_inventory import definition_index

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('data',type=Path);p.add_argument('output',type=Path);a=p.parse_args();a.output.mkdir(parents=True,exist_ok=True)
 own=Path('tests/fixtures/cutscene-lexer-lines.txt').read_text(encoding='utf-8').splitlines();lines=list(own);metadata=[{'own':line} for line in own]
 root=a.data/'CompiledDefs';source=(root/'script.bin').read_bytes();entry=definition_index(root/'names.bin',root/'script.bin')['definitions']['CS_OAKVALE_INTRO_THERESA'];raw,_=payload(source,entry['global_index']);at=5
 for field in range(8):
  _,count=struct.unpack_from('<II',raw,at);at+=8
  for index in range(count):
   end=raw.index(0,at);line=raw[at:end].decode('ascii');at=end+1;assert '\n' not in line and '\r' not in line
   lines.append(line);metadata.append({'scene':'CS_OAKVALE_INTRO_THERESA','field':field,'index':index})
 assert at==len(raw)
 (a.output/'inputs.txt').write_text('\n'.join(lines)+'\n',encoding='utf-8');(a.output/'inputs.json').write_text(json.dumps(metadata,indent=2)+'\n',encoding='utf-8')
 (a.output/'reset-index.txt').write_text(str(len(own)),encoding='ascii')
 print(f'Prepared {len(own)} authored lines and {len(lines)-len(own)} private original lines')
if __name__=='__main__':main()
