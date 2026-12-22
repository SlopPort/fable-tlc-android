"""Read-only retail ENGINE alpha defaults, bounded zlib chunk and tagged fields.

Schema names come from pinned FableDecomp; retail offsets are independently
checked against the locally analyzed Transfer function. No payload is exported.
"""
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from world_inventory import definition_index
from tools.prologue_code_anchors import Pe


def payload(data, index):
    if len(data) < 17 or data[0] or struct.unpack_from('<I', data, 5)[0] != 0xa8e36c34:
        raise ValueError('Invalid compiled definition header')
    count = struct.unpack_from('<I', data, 9)[0]
    if not 0 < count <= 100000 or not 0 <= index < count:
        raise ValueError('Definition index outside limit')
    at = 13 + count * 12
    if at + 4 > len(data):
        raise ValueError('Truncated definition table')
    chunks = struct.unpack_from('<I', data, at)[0]
    if not 2 <= chunks <= count + 1 or at + 8 + chunks * 8 > len(data):
        raise ValueError('Invalid chunk table')
    rows = [struct.unpack_from('<II', data, at + 4 + i * 8) for i in range(chunks)]
    base = at + 8 + chunks * 8
    if rows[0] != (0, 0) or rows[-1][0] != count or rows[-1][1] != len(data) - base:
        raise ValueError('Invalid chunk sentinels')
    if struct.unpack_from('<I', data, base - 4)[0] != rows[-1][1]:
        raise ValueError('Compressed size trailer differs')
    selected = None
    for i, ((first, offset), (end, stop)) in enumerate(zip(rows, rows[1:])):
        if not first < end <= count or not offset < stop <= len(data) - base:
            raise ValueError('Unordered chunk ranges')
        if first <= index < end:
            selected = (i, first, end, offset, stop)
    if selected is None:
        raise ValueError('Missing selected chunk')
    chunk, first, end, offset, stop = selected
    decoder = zlib.decompressobj()
    raw = decoder.decompress(data[base + offset:base + stop], 65537)
    if len(raw) > 65536 or not decoder.eof or decoder.unused_data or decoder.unconsumed_tail:
        raise ValueError('Invalid or oversized selected zlib chunk')
    n = end - first
    if n * 2 > len(raw):
        raise ValueError('Truncated payload offsets')
    offsets = list(struct.unpack_from('<' + str(n) + 'H', raw)) + [len(raw)]
    if offsets[0] != n * 2 or any(a > b for a, b in zip(offsets, offsets[1:])):
        raise ValueError('Invalid payload offsets')
    local = index - first
    return raw[offsets[local]:offsets[local + 1]], {'chunk': chunk, 'first_entry': first,
            'end_entry': end, 'compressed_bytes': stop-offset, 'inflated_bytes': len(raw)}


def main():
    root = Path(__file__).resolve().parents[1]
    game = root / '../data/CompiledDefs/game.bin'
    names = root / '../data/CompiledDefs/names.bin'
    exe = Pe(root / '../Fable.exe')
    if exe.identity['sha256'] != '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':
        raise ValueError('Unexpected retail executable')
    upstream = root / 'upstream/FableDecomp'
    revision = subprocess.check_output(['git', '-C', str(upstream), 'rev-parse', 'HEAD'], text=True).strip()
    if revision != '3a03a83e406951c6c3d87b0ba03946b02676ad71':
        raise ValueError('Unexpected schema revision')
    schema_data = subprocess.check_output(['git', '-C', str(upstream), 'show', 'HEAD:ghidra_out/def_schema.json'])
    fields = json.loads(schema_data)['CEngineDef']['fields']
    offsets = [60,64,68,72,96,100,76,80,84,88,104,108,112,116,92,120,124]
    if [f['retail_off'] for f in fields] != offsets:
        raise ValueError('Schema differs from inspected retail Transfer offsets')
    record = definition_index(names, game)['definitions']['ENGINE']
    if record['class'] != 'ENGINE':
        raise ValueError('Unexpected ENGINE class')
    data = game.read_bytes()
    raw, chunk = payload(data, record['global_index'])
    if len(raw) != 141 or raw[:5] != bytes([1,0,1,0,0]):
        raise ValueError('Unsupported ENGINE payload prefix/length')
    alpha = {}
    for i, field in enumerate(fields):
        tag = zlib.crc32(field['name'].encode('ascii'), 0xffffffff) ^ 0xffffffff
        if struct.unpack_from('<I', raw, 5 + i * 8)[0] != tag:
            raise ValueError('ENGINE field tag/order differs: ' + field['name'])
        if 'AlphaRef' in field['name']:
            value = struct.unpack_from('<i', raw, 9 + i * 8)[0]
            if not 0 <= value <= 255:
                raise ValueError('Alpha reference outside byte range')
            alpha[field['name']] = {'value': value, 'retail_offset': field['retail_off']}
    analyses = ['ghidra-runtime-alpha-reference', 'ghidra-engine-alpha-fields', 'ghidra-static-entry-acquire']
    report = {'schema': 1, 'status': 'pass', 'game_sha256': hashlib.sha256(data).hexdigest(),
              'names_sha256': hashlib.sha256(names.read_bytes()).hexdigest(), 'executable_sha256': exe.identity['sha256'],
              'reference_commit': revision, 'schema_sha256': hashlib.sha256(schema_data).hexdigest(),
              'engine_record': record, 'chunk': chunk, 'payload_bytes': len(raw),
              'payload_sha256': hashlib.sha256(raw).hexdigest(), 'ordered_tags_verified': len(fields), 'alpha_defaults': alpha,
              'functions': [{'address': hex(address), 'bytes': size, 'sha256': hashlib.sha256(exe.read(address, size)).hexdigest()}
                            for address, size in ((0xb8ff00,102), (0x433fe0,244), (0xb9cb10,55))],
              'analysis_sha256': {n: hashlib.sha256((root / ('build/' + n + '-output.txt')).read_bytes()).hexdigest() for n in analyses},
              'observations': ['Runtime primitive constructor 0xb8ff00 copies byte from global ENGINE +0x64 to object +0x28.',
                               'ENGINE Transfer 0x433fe0 serializes default primitive alpha reference at +0x64.',
                               'Render entry 0xb9cb10 retains runtime primitive pointer at draw-record +0xc.',
                               'Normal BooleanAlpha draw scales reference by draw alpha with integer shift by 8.'],
              'limitations': ['Static analysis and selected user data, not execution of the original renderer.',
                              'This static/data report alone does not establish Android renderer behavior.',
                              'Local detail override and per-object changes require separate integration.']}
    output = root / 'docs/evidence/week-017-engine-alpha.json'
    output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print('PASS: 17 ENGINE tags; alpha defaults:', alpha)


if __name__ == '__main__':
    main()
