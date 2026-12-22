"""Bind observed retail render-state analysis to the original PE and local reports.

Does not execute the game or distribute original instructions. Semantic branch
observations remain manual analysis; this verifies their inputs and state IDs.
"""
import argparse
import hashlib
import json
import re
import struct
from pathlib import Path
from prologue_code_anchors import Pe


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('--build', type=Path, default=Path('build'))
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    pe = Pe(args.exe)
    expected = '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
    if pe.identity['sha256'] != expected:
        raise ValueError('Analysis applies only to the inspected retail executable')
    reports = {}
    for name in ('ghidra-material-cache-states', 'ghidra-static-material-passes',
                 'ghidra-static-draw-queue', 'ghidra-static-queue-render'):
        data = (args.build / (name + '-output.txt')).read_bytes()
        reports[name] = {'sha256': hashlib.sha256(data).hexdigest()}
    cache = (args.build / 'ghidra-material-cache-states-output.txt').read_text()
    queue = (args.build / 'ghidra-static-draw-queue-output.txt').read_text()
    if '*(uint *)(param_2 + 4) = uVar3;' not in queue or 'uVar3 = param_5;' not in queue:
        raise ValueError('Queue flag preservation observation missing')
    states = []
    for record, state_id, name in (
        (0x2854, 14, 'ZWRITEENABLE'), (0x291c, 19, 'SRCBLEND'),
        (0x2930, 20, 'DESTBLEND'), (0x28b8, 27, 'ALPHABLENDENABLE'),
        (0x28cc, 15, 'ALPHATESTENABLE'), (0x28a4, 25, 'ALPHAFUNC'),
        (0x28e0, 24, 'ALPHAREF')):
        pattern = rf'\*\(undefined4 \*\)\(param_1 \+ {hex(record+12)}\) = (0x[0-9a-f]+|[0-9]+);'
        match = re.search(pattern, cache)
        if not match or int(match[1], 0) != state_id:
            raise ValueError(f'Initialization mapping missing: {name}')
        states.append({'name': name, 'd3d_state_id': state_id,
                       'record_offset': hex(record), 'value_offset': hex(record+4)})
    constants = []
    for address, value, name in ((0x1396f78, 5, 'SRCALPHA'), (0x1396f7c, 6, 'INVSRCALPHA'),
                                 (0x1396de8, 5, 'D3DCMP_GREATER')):
        if struct.unpack('<I', pe.read(address, 4))[0] != value:
            raise ValueError('Blend constant mismatch')
        constants.append({'address': hex(address), 'value': value, 'name': name})
    functions = []
    for address, size, role in ((0xa04630, 4609, 'state initialization'),
                                (0xba5260, 4056, 'static mesh draw'),
                                (0xba115c, 2316, 'material flag routing'),
                                (0xb84580, 340, 'queue packing'),
                                (0xb849f0, 301, 'queue rendering alpha comparison')):
        functions.append({'address': hex(address), 'size': size, 'role': role,
                          'sha256': hashlib.sha256(pe.read(address, size)).hexdigest()})
    result = {'schema': 1, 'executable_sha256': expected, 'reports': reports,
              'functions': functions, 'state_records': states, 'blend_constants': constants,
              'observations': [
                  '0xba115c reads material +0x2a (BooleanAlpha), +0x29 (Transparent).',
                  'Without BooleanAlpha, Transparent adds flag bits 0x5; BooleanAlpha adds 0x2.',
                  '0xb84580 preserves incoming param_5 flags as uint at draw-record +4, and draw alpha byte at +8.',
                  'Queue mask 0x1 selects a separate list and reverses the distance-derived key; final sort traversal has not been verified.',
                  '0xba5260 normal branch reads flags at draw-record +4; bit 1 (mask 0x1) disables ZWRITE, enables blend, selects constants 5 and 6.',
                  'The same normal branch uses flag mask 0x2 for alpha test and scales alpha reference by draw alpha.',
                  'Special param_3 == 1 path differs: depth write on, blend off, alpha test on.'
                  , '0xb849f0 sets ALPHAFUNC from 0x1396de8 = 5 (GREATER) before queue draw dispatch.'
              ], 'limitations': [
                  'Observations are static code analysis, not execution of the original renderer.',
                  'Initial material alpha reference, final ordering and special passes remain unproven.',
                  'No Android transparent rendering acceptance is established by this report.'
              ]}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print('PASS: retail identity, 7 state IDs, 2 blend constants and GREATER comparison; metadata saved')


if __name__ == '__main__':
    main()
