"""Prepare one pinned retail shader; export only synthetic DX9 pixel observations."""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.make_mesh_manifest import entries


def main():
    root=Path(__file__).resolve().parents[1]
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--folder',type=Path,required=True)
    parser.add_argument('--asset',type=Path)
    args=parser.parse_args();args.folder.mkdir(parents=True,exist_ok=True)
    path=root/'../data/shaders/pc/shaders.big';selected=[]
    with path.open('rb') as bank:
        for entry in entries(path):
            if entry['name']!='PSHADER_TEXTURE_DIFFUSE':continue
            if entry['bytes']!=95 or entry['bank']!='PIXEL_SHADERS':raise ValueError('Unexpected shader record')
            bank.seek(entry['offset']);raw=bank.read(entry['bytes']);size=struct.unpack_from('<I',raw)[0];selected.append(raw[4:4+size])
    if len(selected)!=1:raise ValueError('Ambiguous shader')
    code=selected[0];digest=hashlib.sha256(code).hexdigest()
    if len(code)!=64 or digest!='3e65ebcff99aa3f4377320ac2e39c32f306ecd25eba6b24729a6c8fdf0c0d3a4':raise ValueError('Unverified shader bytecode')
    (args.folder/'diffuse.bin').write_bytes(code)
    if args.asset is None:
        print('Prepared pinned original shader under ignored build directory');return
    data=(args.folder/'windows.tsv').read_bytes();text=data.decode('utf-8-sig');lines=text.splitlines()
    if not lines or not lines[0].startswith('# device=HAL pixel_shader_version='):raise ValueError('Missing original shader execution identity')
    rows=[]
    for row in csv.DictReader(io.StringIO('\n'.join(lines[1:])),delimiter='\t'):
        values={k:int(v) for k,v in row.items()}
        if set(values)!=set(('draw_alpha','texture_alpha','alpha_ref','r','g','b','a')):raise ValueError('Unexpected oracle columns')
        if any(not 0<=v<=255 for v in values.values()):raise ValueError('Oracle value outside byte range')
        if values['alpha_ref']!=(240*values['draw_alpha'])>>8:raise ValueError('Incorrect requested render state')
        rows.append(values)
    expected=[(a,t) for a in (255,128,64,1) for t in (0,128,238,239,240,241,255)]
    if [(x['draw_alpha'],x['texture_alpha']) for x in rows]!=expected:raise ValueError('Incomplete oracle coverage')
    if any([x['r'],x['g'],x['b'],x['a']]!=[0,0,255,255] for x in rows if x['texture_alpha']==0):raise ValueError('Zero-alpha control differs')
    grid=(args.folder/'windows-grid.rgba').read_bytes()
    if len(grid)!=256*256*4:raise ValueError('Incomplete full alpha grid')
    for row in rows:
        at=(row['draw_alpha']*256+row['texture_alpha'])*4
        if list(grid[at:at+4])!=[row[k] for k in ('r','g','b','a')]:raise ValueError('Ramp disagrees with independent 1x1 observations')
    grid_asset=args.asset.with_name('shader-windows-grid.rgba');grid_asset.write_bytes(grid)
    report={'schema':1,'status':'pass','reference':'Original PSHADER_TEXTURE_DIFFUSE in system Direct3D9 HAL, synthetic inputs',
            'shader_code_sha256':digest,'archive_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),
            'oracle_binary_sha256':hashlib.sha256((args.folder/'oracle.exe').read_bytes()).hexdigest(),
            'oracle_source_sha256':hashlib.sha256((root/'tools/windows-shader-oracle.cpp').read_bytes()).hexdigest(),
            'raw_observations_sha256':hashlib.sha256(data).hexdigest(),'device_caps':lines[0][2:],
            'grid_cases':65536,'grid_sha256':hashlib.sha256(grid).hexdigest(),'cases':rows,'limitations':['Controlled unfiltered red texture, vertex alpha=1, c0 alpha variable, baseRef=240.',
                'Observed Windows HAL behavior, not full original game or all DX9 devices.',
                'Android comparison permits one byte per channel for cross-device rounding.']}
    args.asset.parent.mkdir(parents=True,exist_ok=True);args.asset.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print('PASS: 28 original shader Windows observations; no original shader payload in test asset')


if __name__=='__main__':main()
