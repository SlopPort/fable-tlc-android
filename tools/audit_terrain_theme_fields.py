"""Check pinned schema against retail serializer offsets and all theme tags."""
import collections
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import zlib
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
from tools.prologue_code_anchors import Pe

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def main():
    revision = '3a03a83e406951c6c3d87b0ba03946b02676ad71'
    schema_raw = subprocess.check_output(['git','-C','upstream/FableDecomp','show',revision+':ghidra_out/def_schema.json'])
    fields = json.loads(schema_raw)['CEngineThemeDef']['fields']
    pe = Pe('../Fable.exe')
    assert pe.identity['sha256'] == '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
    observed = []
    for instruction in Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.read(0x45979b,368),0x45979b):
        match = re.fullmatch(r'eax, \[esi \+ (0x[0-9a-f]+)\]',instruction.op_str)
        if instruction.mnemonic == 'lea' and match:
            observed.append(int(match[1],16))
    assert observed == [f['retail_off'] for f in fields]
    assert [(f['name'],f['retail_off']) for f in fields if f['retail_off'] in [108,112]] == [('WaterHeight',108),('WaterType',112)]
    folder = Path('../data/CompiledDefs')
    catalog = definition_index(folder/'names.bin',folder/'game.bin')['definitions']
    game = (folder/'game.bin').read_bytes()
    counts = collections.Counter()
    checked = nulls = 0
    for name, record in catalog.items():
        if record['class'] != 'ENGINE_THEME':
            continue
        raw,_ = payload(game,record['global_index'])
        assert len(raw) == 210
        if raw[:5] == bytes(5):
            assert name == 'NULLDEF_ENGINE_THEME'
            nulls += 1
            continue
        assert raw[:5] == bytes([1,0,1,0,0])
        for i,field in enumerate(fields):
            tag = struct.unpack_from('<I',raw,5+8*i)[0]
            assert tag == (zlib.crc32(field['name'].encode(),0xffffffff)^0xffffffff)
        assert struct.unpack_from('<I',raw,205)[0] == (zlib.crc32(b'Passable',0xffffffff)^0xffffffff)
        counts[struct.unpack_from('<I',raw,9+8*23)[0]] += 1
        checked += 1
    assert checked == 462 and nulls == 1
    result = dict(status='pass',schema_revision=revision,schema_sha256=hashlib.sha256(schema_raw).hexdigest(),
        executable_sha256=pe.identity['sha256'],game_sha256=sha(folder/'game.bin'),names_sha256=sha(folder/'names.bin'),
        serialized_fields=len(fields),retail_offsets_checked=observed,tagged_definitions=checked,null_definitions=nulls,
        water_type_counts=dict(counts),height_field=dict(name='WaterHeight',offset=108,serialized_index=22),
        type_field=dict(name='WaterType',offset=112,serialized_index=23),
        limits='Static offset/tag binding only. Does not execute whole theme loader or accept additional-height provider, dynamic resource lifetime or water rendering.')
    Path('build/terrain-theme-field-binding.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('PASS: 25 serializer offsets, 462 tagged themes, one null theme; WaterHeight+6C and WaterType+70 bound.')

if __name__ == '__main__':
    main()
