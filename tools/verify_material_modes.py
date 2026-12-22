"""Verify the retail material selector and distinguish bump shader availability from use."""
import csv, hashlib, io, json, os, re, struct, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.prologue_code_anchors import Pe, disassemble
from tools.make_mesh_manifest import entries


def expected(features, flags):
    if not features & 1:
        return 1
    remaining = features & 0xfffffffe
    if flags & 0x200:
        if flags & 0x10:
            return (features & 4 | 0x30) >> 2
        return 11 if remaining in (2, 6) else 10 if remaining == 4 else 9
    return 8 if remaining in (2, 6) else 7 if remaining == 4 else 4


def main():
    root = Path(__file__).resolve().parents[1]
    pe = Pe(root / '../Fable.exe')
    if pe.identity['sha256'] != '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':
        raise ValueError('Unexpected executable')
    folder = root / 'build/material-mode-oracle'
    folder.mkdir(parents=True, exist_ok=True)
    obj = Path(os.environ['LOCALAPPDATA']) / 'Android/Sdk/ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin/llvm-objdump.exe'
    code = disassemble(obj, pe, 0xba17be, 0xba182d)
    if 'calll' in code or 'retl' in code or '%esp' in code:
        raise ValueError('Mode block no longer closed')
    targets = re.findall(r'\b(?:j[a-z]+)\s+0x([0-9a-f]+)', code)
    if not targets or any(not 0xba17be <= int(t, 16) <= 0xba182d for t in targets):
        raise ValueError('Mode block branch escapes bounded code')
    anchors = []
    for name, start, end, terms in [
        ('closed_selector', 0xba17be, 0xba182d, ['0x20(%edi)', '$0x2, %bh', '$0x10, %bl', '$0x8, %edi', '$0xb, %edi']),
        ('mode8_diffuse', 0xba2c71, 0xba2cbc, ['0x78(%ecx,%eax,8)', '$0xfc', '0x988140']),
        ('diffuse_shader_binding', 0xb34938, 0xb3498c, ['$0x12a1944', '0x100(%esi)']),
        ('bump_shader_binding', 0xb34a48, 0xb34a9c, ['$0x12a18fc', '0x110(%esi)']),
        ('bump_texture_field', 0xba95d0, 0xba9614, ['0x14(%ecx)', '0xbebed0']),
    ]:
        text = disassemble(obj, pe, start, end)
        if any(term not in text for term in terms):
            raise ValueError('Anchor changed: ' + name)
        anchors.append({'name': name, 'va': hex(start), 'bytes': end-start, 'sha256': hashlib.sha256(pe.read(start, end-start)).hexdigest()})
        (folder / (name + '.asm')).write_text(text, encoding='utf-8')
    if pe.string(0x12a1944) != 'PSHADER_TEXTURE_DIFFUSE_FOG' or pe.string(0x12a18fc) != 'PSHADER_TEXTURE_DIFFUSE_ENV_BUMP_FOG':
        raise ValueError('Shader identity changed')
    if struct.unpack('<I', pe.read(0xba48a8+7*4, 4))[0] != 0xba2c71:
        raise ValueError('Mode8 jump changed')
    subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass', '-NoProfile', '-File', str(root/'verify-material-mode-oracle.ps1'), '-ObservationOutput', str(folder/'windows.tsv')], check=True, timeout=120, cwd=root)
    rows = [{k: int(v) for k,v in row.items()} for row in csv.DictReader(io.StringIO((folder/'windows.tsv').read_text(encoding='utf-8-sig')), delimiter='\t')]
    corpus = [(high|low,flags) for high in (0,0x80000000) for low in range(256) for flags in (0,0x10,0x200,0x210,0xffffffff)]
    if [(r['features'], r['flags']) for r in rows] != corpus or any(r['mode'] != expected(r['features'],r['flags']) for r in rows):
        raise ValueError('Retail mode observations differ')
    (folder/'cases.bin').write_bytes(b''.join(struct.pack('<III',r['features'],r['flags'],r['mode']) for r in rows))
    textures = []
    for entry in entries(root/'../data/graphics/pc/textures.big'):
        if entry['bank'] == 'GBANK_MAIN_PC' and entry['id'] in (26,3941,3942):
            w,h = struct.unpack_from('<HH', entry['info'])
            fmt = struct.unpack_from('<I', entry['info'],12)[0]
            textures.append({'id': entry['id'], 'width': w, 'height': h, 'format': fmt})
    if len(textures) != 3 or any(t['format'] != 31 for t in textures):
        raise ValueError('Gold coin texture profile differs')
    report = {'schema':1,'status':'pass','scope':'Bounded original 111-byte selector execution on own records, plus static shader/texture binding anchors; not material GPU acceptance',
              'executable_sha256':pe.identity['sha256'],'cases':len(rows),'exact_matches':len(rows),'anchors':anchors,
              'helper_source_sha256':hashlib.sha256((root/'tools/windows-material-mode-oracle.cpp').read_bytes()).hexdigest(),
              'helper_exe_sha256':hashlib.sha256((folder/'oracle.exe').read_bytes()).hexdigest(),
              'observations_sha256':hashlib.sha256((folder/'windows.tsv').read_bytes()).hexdigest(),
              'gold_feature7_modes':[r for r in rows if r['features']==7], 'gold_textures':textures,
              'ordinary_mode8_pixel_shader':'PSHADER_TEXTURE_DIFFUSE_FOG',
              'bump_shader_resource_offset':'0x110 (wrapper at 0x10c)',
              'limitations':['Feature7 alone does not establish use of the ENV_BUMP shader.',
                             'Ordinary selector mode8 chooses diffuse shader; flags 0x200/0x210 choose modes11/13, whose complete semantics remain open.',
                             'Actual runtime flag selection, bump map conversion/interpretation and texture-stage matrix remain unverified.',
                             'No Android changes or new Huawei acceptance in this check.']}
    (root/'docs/evidence/week-017-material-mode-oracle.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print('PASS: 2560 exact original material selector observations; feature7 ordinary mode8 binds diffuse, not ENV_BUMP')


if __name__ == '__main__':
    main()
