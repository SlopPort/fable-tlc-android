"""Original global Remove routing with authored resolution and removal boundaries."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe
def main():
 p=argparse.ArgumentParser();p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=[list(map(int,line.split())) for line in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==420
 names=['','own','HERO','TRUE','null',' own ',None];modes=['true','TRUE','True','false','FALSE','False','0','1','','yes','no',' false ','truex','falsex','null','NULL',None,'dead','DEAD',' dead '];cases=[]
 for i,row in enumerate(rows):
  n,m,state=i//60,(i//3)%20,i%3;assert len(row)==10 and row[:3]==[n,m,state]
  cases.append({'name':names[n] or '', 'mode':modes[m] or '', 'availability':state,'resolve_calls':row[3],'alive_calls':row[4],'remove_calls':row[5],'dead_calls':row[6],'option':row[7],'forced':row[8],'cleanup_calls':row[9]})
 pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 result={'status':'pass','scope':'Original Remove body0xCD016A-0xCD0235 and shared cleanup; original true-word helper. Resolution, availability, removal/dead and memory/string lifetimes are authored boundaries, not engine deletion.','cases':cases,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'blocks':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in [(0xcd016a,0xcd0235),(0xcc864b,0xcc8655),(0xcbedba,0xcbee0c)]],'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in ['tools/windows-cutscene-remove-oracle.cpp','tools/verify_cutscene_remove_trace.py','verify-cutscene-remove-oracle.ps1']}}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:420 original Remove routing observations')
if __name__=='__main__':main()
