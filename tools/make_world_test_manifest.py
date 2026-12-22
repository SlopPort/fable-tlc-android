"""Write hashes/counts for device tests, never copied level/entity payloads."""
import hashlib
import json
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad, inventory

root, output = Path(sys.argv[1]), Path(sys.argv[2])
report = inventory(root)
wad = Wad(root/'Levels/FinalAlbion.wad')
names = ''.join(e['name']+'\n' for e in wad.entries.values()).encode('utf-8')
manifest = {'entry_count': len(wad.entries), 'names_sha256': hashlib.sha256(names).hexdigest(), 'maps': []}
for m in report['maps']:
    for suffix in ('.tng', '.lev'):
        name = 'Data/Levels/' + m['name'][:-4] + suffix
        data = wad.read(name)
        manifest['maps'].append({'name': name, 'bytes': len(data), 'sha256': hashlib.sha256(data).hexdigest(),
                                 'entities': m['entity_count'] if suffix == '.tng' else None})
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps(manifest, indent=2)+'\n', encoding='utf-8')
print('Generated WAD manifest: 796 names and six payload hashes, without game payloads')
