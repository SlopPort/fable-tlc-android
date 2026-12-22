"""Reduce original lexical observations to bounded conversion tokens/metadata."""
import argparse,hashlib,json
from pathlib import Path

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('folder',type=Path);a=p.parse_args();meta=json.loads((a.folder/'metadata.json').read_text(encoding='utf-8'));rows=(a.folder/'lexical.tsv').read_text(encoding='utf-8-sig').splitlines();assert len(rows)==len(meta['lines']);groups={};missing=0
 for row,source in zip(rows,meta['lines']):
  parts=row.split('\t');assert len(parts)==15;duration=bytes.fromhex(parts[3]).decode('ascii');mode=bytes.fromhex(parts[4]).decode('ascii');g=groups.setdefault(duration,{'count':0,'clock_count':0,'examples':[]});g['count']+=1;g['clock_count']+=int(mode.lower()=='clock')
  if len(g['examples'])<3:g['examples'].append(source)
  if not duration:missing+=1
 tokens=list(meta['own']);cases=[{'own':v} for v in tokens]
 for value,g in groups.items():
  if value in tokens:index=tokens.index(value)
  else:index=len(tokens);tokens.append(value);cases.append({'token_sha256':hashlib.sha256(value.encode('ascii')).hexdigest(),'token_length':len(value)})
  cases[index]['shipped']=g
 (a.folder/'tokens.txt').write_text('\n'.join(value or '' for value in tokens)+'\n',encoding='utf-8')
 report={'scenes':meta['scenes'],'script_bin_sha256':meta['script_bin_sha256'],'pause_lines':len(rows),'unique_shipped_tokens':len(groups),'missing_duration_lines':missing,'cases':cases}
 (a.folder/'tokens.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print(f'Reduced {len(rows)} pause lines to {len(groups)} shipped tokens; {missing} missing durations')
if __name__=='__main__':main()
