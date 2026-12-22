"""Read-only WAD/WLD/TNG and definition-index inventory. Never exports game payloads."""
import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import re
import struct


class Cursor:
    def __init__(self, data): self.data, self.pos = data, 0
    def take(self, size):
        if size < 0 or size > len(self.data)-self.pos: raise ValueError('Truncated metadata')
        result = self.data[self.pos:self.pos+size]; self.pos += size
        return result
    def u32(self): return struct.unpack('<I', self.take(4))[0]
    def lp(self):
        size = self.u32()
        if size > 65536: raise ValueError('Oversized name')
        text = self.take(size).rstrip(b'\0')
        if b'\0' in text: raise ValueError('Embedded NUL in name')
        return text.decode('ascii')


def key(name): return name.replace('\\', '/').casefold()


class Wad:
    def __init__(self, path):
        self.path, self.entries = Path(path), {}
        with self.path.open('rb') as f:
            self.size = f.seek(0, 2); f.seek(0); header = f.read(32)
            if len(header) != 32 or header[:4] != b'BBBB': raise ValueError('Invalid WAD header')
            version, _, _, align, count, second, footer = struct.unpack_from('<7I', header, 4)
            if version != 115 or count != second or count > 1000000: raise ValueError('Unsupported WAD version/counts')
            if not align or align & (align-1) or footer < 32 or footer > self.size: raise ValueError('Invalid WAD directory')
            if self.size-footer > 16*1024*1024: raise ValueError('WAD footer exceeds limit')
            f.seek(footer); c = Cursor(f.read()); stats = c.u32()
            if stats >= 1000: raise ValueError('Invalid WAD statistics')
            tally = 0
            for _ in range(stats): c.u32(); tally += c.u32()
            if tally != count: raise ValueError('WAD statistics mismatch')
            for _ in range(count):
                marker, ident, kind, length, offset, crc = (c.u32() for _ in range(6))
                if marker != 42 or offset < 32 or offset > footer or length > footer-offset: raise ValueError('Invalid WAD entry range')
                if length and offset % align: raise ValueError('Unaligned WAD entry')
                name = c.lp(); c.u32(); deps = c.u32()
                if deps > 4096: raise ValueError('Too many WAD dependencies')
                for _ in range(deps): c.lp()
                c.take(c.u32())
                entry = {'name': name, 'id': ident, 'kind': kind, 'length': length, 'offset': offset}
                if key(name) in self.entries: raise ValueError('Duplicate WAD filename')
                self.entries[key(name)] = entry
            if c.pos != len(c.data): raise ValueError('Unexpected WAD footer bytes')
            self.metadata_bytes = 32 + len(c.data)
    def read(self, name, limit=8*1024*1024):
        entry = self.entries[key(name)]
        if entry['length'] > limit: raise ValueError('Entry exceeds read limit')
        with self.path.open('rb') as f:
            f.seek(entry['offset']); data = f.read(entry['length'])
        if len(data) != entry['length']: raise ValueError('Truncated WAD payload')
        return data


def blocks(text, kind):
    pattern = rf'^New{kind}\s+(\d+);\s*$(.*?)^End{kind};\s*$'
    found = list(re.finditer(pattern, text, re.M | re.S))
    if len(found) != len(re.findall(rf'^New{kind}\s+', text, re.M)): raise ValueError('Unclosed world block')
    result = []
    for match in found:
        values = {}
        for field in re.finditer(r'^([A-Za-z][\w.]*)\s+(.*?);\s*$', match[2], re.M):
            value = field[2].strip().strip('"')
            values.setdefault(field[1], []).append(value)
        result.append({'id': int(match[1]), 'fields': values})
    return result


def parse_tng(data):
    text = data.decode('ascii'); entities = []; current = None; components = []
    meaningful=[line.strip() for line in text.splitlines() if line.strip() and not line.strip().startswith('//')]
    if not meaningful or meaningful[0]!='Version 2;': raise ValueError('Unsupported TNG version')
    section = None
    for number, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith('//'): continue
        if line.startswith('XXXSectionStart '):
            if section is not None or current: raise ValueError('Nested TNG section')
            section = line[len('XXXSectionStart '):].rstrip(';'); continue
        if line == 'XXXSectionEnd;':
            if section is None or current: raise ValueError('Unbalanced TNG section')
            section = None; continue
        if line.startswith('NewThing '):
            if current or section is None: raise ValueError('Invalid NewThing boundary')
            current = {'kind': line[9:].rstrip(';'), 'section': section, 'line': number, 'fields': {}, 'components': []}
        elif line == 'EndThing;':
            if current is None or components: raise ValueError('Unbalanced TNG Thing')
            fields = current['fields']
            for required in ('UID', 'DefinitionType', 'ScriptName'):
                if required not in fields: raise ValueError('Missing TNG identity')
            uid = int(fields['UID'])
            if not 0 <= uid < 2**64: raise ValueError('Invalid TNG UID')
            current['uid'] = str(uid)  # Do not lose 64-bit identity in JSON clients.
            if not all(f'Position{axis}' in fields for axis in 'XYZ'): raise ValueError('Missing TNG position for UID '+str(uid))
            position = [float(fields[f'Position{axis}']) for axis in 'XYZ']
            if not all(math.isfinite(v) for v in position): raise ValueError('Invalid TNG position')
            current['position'] = position; entities.append(current); current = None
        elif current is not None:
            if line.startswith('StartCTC') and line.endswith(';'):
                component = line[5:-1]; components.append(component); current['components'].append(component)
            elif line.startswith('EndCTC') and line.endswith(';'):
                if not components or components.pop() != line[3:-1]: raise ValueError('Unbalanced TNG component')
            else:
                field = re.fullmatch(r'([\w.]+)\s+(.*);', line)
                if field and (not components or components[-1] in ('CTCPhysicsStandard', 'CTCPhysicsNavigator', 'CTCPhysicsLight')):
                    current['fields'][field[1]] = field[2].strip().strip('"')
    if current is not None or components or section is not None: raise ValueError('Truncated TNG')
    return entities


def definition_index(names_path, game_path):
    names_data = Path(names_path).read_bytes(); c = Cursor(names_data)
    version, magic, count, size, reserved = (c.u32() for _ in range(5))
    if magic != 0xa8e36c34 or count > 100000: raise ValueError('Invalid names.bin')
    names = {}
    for _ in range(count):
        c.u32(); offset = c.pos-20; end = names_data.find(b'\0', c.pos)
        if end < 0 or end-c.pos > 65536: raise ValueError('Invalid definition name')
        names[offset] = c.take(end-c.pos).decode('ascii'); c.take(1)
    if c.pos != len(names_data): raise ValueError('Unexpected names.bin bytes')
    with Path(game_path).open('rb') as f:
        header = f.read(13)
        # Bytes 1..4 vary between game/script/frontend; do not mistake the first
        # byte of this opaque field for a universal platform flag.
        if len(header) != 13 or header[0] != 0 or struct.unpack_from('<I', header, 5)[0] != magic: raise ValueError('Invalid compiled definitions header')
        entries = struct.unpack_from('<I', header, 9)[0]
        if entries > 100000: raise ValueError('Definition count exceeds limit')
        table = f.read(entries*12)
        if len(table) != entries*12: raise ValueError('Truncated definition table')
    definitions = {}
    for index in range(entries):
        type_ref, name_ref, local = struct.unpack_from('<iiI', table, index*12)
        if type_ref not in names or (name_ref != -1 and name_ref not in names): raise ValueError('Missing definition name reference')
        if name_ref != -1:
            name = names[name_ref]
            if name in definitions: raise ValueError('Duplicate definition name')
            definitions[name] = {'global_index': index, 'class': names[type_ref], 'class_index': local}
    return {'names': count, 'entries': entries, 'header_field_1': struct.unpack_from('<I', header, 1)[0], 'definitions': definitions}


def inventory(data_root, region_name='StartOakVale'):
    root = Path(data_root); wld = root/'Levels/FinalAlbion.wld'
    text = wld.read_text(encoding='ascii'); maps, regions = blocks(text, 'Map'), blocks(text, 'Region')
    region = next(r for r in regions if r['fields'].get('RegionName') == [region_name])
    contained = region['fields']['ContainsMap']; map_by_name = {key(m['fields']['LevelName'][0]): m for m in maps}
    wad = Wad(root/'Levels/FinalAlbion.wad')
    definitions = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/game.bin')
    scripts = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/script.bin')
    initial = re.search(r'START_INITIAL_QUESTS;(.*?)END_INITIAL_QUESTS;', text, re.S)
    report = {'schema': 1, 'scope': 'Read-only data inventory; no quest execution or world rendering',
              'world_maps': len(maps), 'world_regions': len(regions), 'wad_entries': len(wad.entries),
              'wad_metadata_bytes': wad.metadata_bytes, 'wad_bytes': wad.size,
              'names_count': definitions['names'], 'definition_entries': definitions['entries'],
              'script_definition_entries': scripts['entries'],
              'prologue_script_candidates': {n:d for n,d in scripts['definitions'].items() if re.search(r'^(CS_OVI|CS_OI|CS_OAKVALE.?INTRO|.*SUNNYVALE)',n,re.I)},
              'initial_quests': [q.strip() for q in initial[1].split(';') if q.strip()],
              'region': region_name, 'region_definition': region['fields']['RegionDef'][0],
              'region_definition_record': definitions['definitions'].get(region['fields']['RegionDef'][0]),
              'visible_maps': region['fields'].get('SeesMap', []), 'maps': []}
    all_bindings = []
    for name in contained:
        world_map = map_by_name[key(name)]; tng_name = 'Data/Levels/' + name[:-4] + '.tng'; lev_name = 'Data/Levels/' + name
        tng = wad.read(tng_name); entities = parse_tng(tng); needed = sorted({e['fields']['DefinitionType'] for e in entities})
        bindings = [{'map': name, 'section':e['section'], 'script_name': e['fields']['ScriptName'], 'uid': e['uid'], 'definition': e['fields']['DefinitionType'], 'position': e['position']} for e in entities if e['fields']['ScriptName'] != 'NULL']
        all_bindings.extend(bindings)
        report['maps'].append({'name': name, 'map_slot': world_map['id'], 'map_uid': world_map['fields']['MapUID'][0],
                               'world_origin': [int(world_map['fields'][v][0]) for v in ('MapX', 'MapY')],
                               'tng_bytes': len(tng), 'tng_sha256': hashlib.sha256(tng).hexdigest(),
                               'lev_bytes': wad.entries[key(lev_name)]['length'],
                               'entity_count': len(entities), 'entity_kinds': dict(Counter(e['kind'] for e in entities)),
                               'entity_sections': dict(Counter(e['section'] for e in entities)),
                               'definitions': {d: definitions['definitions'].get(d) for d in needed},
                               'missing_definitions': [d for d in needed if d not in definitions['definitions']],
                               'bindings': bindings})
    report['focus_candidates'] = [b for b in all_bindings if re.search(r'father|dad|sister|theresa|bully|good|evil|warehouse|choc|teddy', b['script_name'], re.I)]
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path); parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args(); report = inventory(args.data)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k not in ('maps','focus_candidates')}, indent=2))
    for m in report['maps']: print(m['name'], 'entities',m['entity_count'],'bindings',len(m['bindings']),'missing defs',m['missing_definitions'])
    print('Focus candidates:', json.dumps(report['focus_candidates'], indent=2))


if __name__ == '__main__': main()
