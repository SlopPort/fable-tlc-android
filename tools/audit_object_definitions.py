"""Audit strict OBJECT coverage and selected model identifiers; metadata only."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
from tools.object_definition import parse_object
from tools.prologue_code_anchors import Pe
from tools.make_mesh_manifest import entries as mesh_entries


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('data', type=Path)
    ap.add_argument('exe', type=Path)
    ap.add_argument('--output', type=Path, required=True)
    args = ap.parse_args()
    pe = Pe(args.exe)
    digest = hashlib.sha256(pe.data).hexdigest()
    if digest != '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':
        raise ValueError('Unpinned executable')
    tail_addresses = [0x1234f14, 0x1234f08, 0x12331cc, 0x12331e0, 0x1234ef8]
    from tools.object_definition import TAIL_BOOLEANS
    assert [pe.string(a) for a in tail_addresses] == TAIL_BOOLEANS
    names = args.data/'CompiledDefs/names.bin'; game = args.data/'CompiledDefs/game.bin'
    raw = game.read_bytes(); catalog = definition_index(names, game)['definitions']
    mesh_rows = list(mesh_entries(args.data/"graphics/graphics.big"))
    meshes = {}
    for mesh in mesh_rows:
        if mesh["bank"] != "MBANK_ALLMESHES": continue
        if mesh["id"] in meshes: raise ValueError("Ambiguous MBANK_ALLMESHES identifier")
        meshes[mesh["id"]] = mesh
    associations = Counter()
    passed = 0; errors = Counter(); prefixes = Counter(); selected = []
    for name, row in catalog.items():
        if row['class'] != 'OBJECT':
            continue
        body, _ = payload(raw, row['global_index'])
        prefixes[body[:3].hex()] += 1
        try:
            fields = parse_object(body)
        except ValueError as exc:
            errors[str(exc)] += 1
            continue
        passed += 1
        graphic = fields["Graphic"]; mesh = meshes.get(graphic["bank_index"])
        associations[(graphic["type"], mesh["kind"] if mesh else None)] += 1
        if name in ['OBJECT_OAKVALE_FENCE_01', 'OBJECT_SHOP_SIGN_TAVERN']:
            selected.append({'name': name, 'global_index': row['global_index'],
                'payload_sha256': hashlib.sha256(body).hexdigest(),
                'graphic': fields['Graphic'], 'reference_triplets': fields['reference_triplets'],
                'components': fields['components'], 'mesh': {k: v for k, v in mesh.items() if k != 'info'} if mesh else None})
    result = {'schema': 1, 'scope': 'Host serialized OBJECT field coverage; no Android parameter acceptance, reference binding or rendered instances',
        'exe_sha256': digest, 'names_sha256': hashlib.sha256(names.read_bytes()).hexdigest(),
        'game_sha256': hashlib.sha256(raw).hexdigest(), 'parser_sha256': hashlib.sha256(Path('tools/object_definition.py').read_bytes()).hexdigest(),
        'named_objects': passed+sum(errors.values()), 'parsed': passed,
        'rejected': dict(errors), 'prefixes': dict(prefixes), 'selected': selected,
        'explicit_bank': 'MBANK_ALLMESHES',
        'graphic_mesh_associations': [{'graphic_type': t, 'mesh_kind': k, 'count': n} for (t,k),n in sorted(associations.items(), key=lambda row: (row[0][0], -1 if row[0][1] is None else row[0][1]))],
        'anchors': {hex(a): pe.string(a) for a in tail_addresses},
        'limitations': ['Unsupported base/template and null prefixes remain rejected.',
            'Triplets, component bytes and four-byte script references remain uninterpreted.',
            'No CREATURE parser or original runtime bank dispatch established by this host inventory.',
            'render_size_x is not proven to be placement appearance scale.']}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2)+'\n', encoding='utf-8')
    print(f'OBJECT: {passed} parsed, {sum(errors.values())} rejected; metadata saved')


if __name__ == '__main__':
    main()
