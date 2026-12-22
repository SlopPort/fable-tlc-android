import sys
from pathlib import Path
R=Path(__file__).resolve().parents[2]; sys.path.insert(0,str(R))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root=R.parent/'data'
idx=definition_index(root/'CompiledDefs/names.bin',root/'CompiledDefs/game.bin')['definitions']
data=(root/'CompiledDefs/game.bin').read_bytes()
def raw(n): return payload(data,n if isinstance(n,int) else idx[n]['global_index'])[0]
if __name__=='__main__':
    for n in sys.argv[1:]:
        p=raw(int(n) if n.isdigit() else n); print('==',n,len(p)); print(p.hex())
