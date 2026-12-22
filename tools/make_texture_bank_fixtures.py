"""Own minimal bank metadata to exercise missing MAIN and duplicate MAIN IDs."""
from pathlib import Path
import struct,sys

def fixture(bank,count):
 info=bytearray(34);struct.pack_into('<HH',info,0,1,1);struct.pack_into('<HHH',info,6,1,1,1);struct.pack_into('<I',info,12,1);info[17]=1;struct.pack_into('<II',info,20,4,4)
 toc=bytearray()
 for i in range(count):
  name=f'OWN_{i}'.encode();toc+=struct.pack('<6I',42,27,0,4,16,0)+struct.pack('<I',len(name))+name+struct.pack('<3I',0,0,34)+info
 footer=struct.pack('<I',1)+bank.encode()+b'\0'+struct.pack('<5I',0,count,20,len(toc),1)
 return struct.pack('<4sIII',b'BIGB',100,20+len(toc),len(footer))+bytes(4)+toc+footer
if __name__=='__main__':
 folder=Path(sys.argv[1]);folder.mkdir(parents=True,exist_ok=True)
 for name,bank,count in [('texture-duplicate-main.big','GBANK_MAIN_PC',2),('texture-gui-only.big','GBANK_GUI_PC',1)]: (folder/name).write_bytes(fixture(bank,count))
 print('Generated own duplicate MAIN and GUI-only bank fixtures')
