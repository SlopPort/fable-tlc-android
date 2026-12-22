"""Verify true/false word predicates; symbol names in donor analyses are not trusted."""
import argparse,hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 values=['true','TRUE','True','false','FALSE','False','0','1','','yes','no',' false ','truex','falsex','null','NULL',None]
 rows=[list(map(int,l.split())) for l in a.trace.read_text(encoding='utf-8-sig').splitlines()];assert len(rows)==len(values)
 cases=[]
 for i,value in enumerate(values):
  expected=[i,int(i<3),int(3<=i<6)];assert rows[i]==expected
  cases.append({'token':value,'matches_true':bool(rows[i][1]),'matches_false':bool(rows[i][2])})
 pe=Pe(a.exe);rva=struct.unpack('<I',pe.read(0x14400ec,4))[0];assert pe.string(pe.base+rva+2)=='_stricmp'
 d={'status':'pass','scope':'Original two 82-byte word predicates, with authored string allocation and the same ASCII CRT comparison API; no general interpreter or locale acceptance','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'functions':[{'address':hex(address),'word':word,'sha256':hashlib.sha256(pe.read(address,82)).hexdigest()} for address,word in [(0xcbedba,'true'),(0xcbee0c,'false')]],'comparison_import':{'thunk':'0x00bfeba8','iat':'0x014400ec','name':'_stricmp'},'cases':cases,'limitations':['CCharString allocation/interning replaced by authored fixtures','ASCII tokens only; original DLL locale behavior not tested','Create caller policy analyzed separately, not full Create execution']}
 d['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-bool-oracle.cpp','tools/verify_cutscene_bool_trace.py','verify-cutscene-bool-oracle.ps1']}
 a.output.write_text(json.dumps(d,indent=2)+'\n',encoding='utf-8');print('PASS: 34 original true/false word predicate results')

if __name__=='__main__':main()
