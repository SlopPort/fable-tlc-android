"""Validate both device ABIs, direct Java/C++ parity, and independent Pillow CRC32."""
import argparse
import hashlib
import json
from pathlib import Path
from verify_texture_oracle import verify, entries, decompress_fable
import struct
import zlib


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('frontend', type=Path)
    parser.add_argument('device_report', type=Path)
    parser.add_argument('apk', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    windows=json.loads((Path(__file__).resolve().parents[1]/'build/father-oracle/windows-report.json').read_text())
    device = json.loads(args.device_report.read_text(encoding='utf-8-sig'))
    digest = hashlib.sha256(args.apk.read_bytes()).hexdigest()
    assert device['status'] == 'pass'
    assert device['apk_sha256'].lower() == digest, 'Device report does not describe the current APK'
    assert len(device['runs']) == 2
    assert {run['abi'] for run in device['runs']} == {'arm64-v8a', 'armeabi-v7a'}
    summary = {'schema': 1, 'status': 'pass', 'apk_sha256': digest,
               'frontend_sha256': hashlib.sha256(args.frontend.read_bytes()).hexdigest(),
               'scope': 'Direct Java/C++ byte equality on device; independent Pillow CRC32; GL submission and Activity recreation, not screenshot equality or gameplay',
               'runs': []}
    checksums = []
    for run in device['runs']:
        result, abi = run['result'], run['abi']
        texture = result['textures']
        assert result['status'] == texture['status'] == 'pass'
        assert result['process_64_bit'] == (abi == 'arm64-v8a')
        assert texture['entries'] == 394 and texture['rgba_byte_matches'] == 390
        assert texture['unsupported_lzo'] == 0 and texture['legacy_java_unsupported'] == 4 and texture['pixel_cases'] == 96
        assert result['native_preview_draw'] and result['native_preview_recreation']
        assert result['father_rule']['status']=='pass' and result['father_rule']['windows_matches']==512
        assert result['father_rule']['observations_sha256']==windows['observations_sha256']
        assert len(texture['checks_tsv'].splitlines()) == 390
        tsv = args.device_report.parent / ('native-textures-' + abi + '.tsv')
        tsv.write_text(texture['checks_tsv'], encoding='utf-8')
        matched = verify(args.frontend, tsv)
        lzo = texture['lzo']
        assert lzo['status'] == 'pass' and lzo['decoded_textures'] == lzo['base_mips'] == 394
        assert lzo['independent_vectors'] == 85 and lzo['random_streams'] == 2000
        assert result['lzo_preview_draws'] == result['lzo_preview_recreations'] == 4
        for mode in ('preview', 'base'):
            path = args.device_report.parent / ('native-' + mode + '-' + abi + '.tsv')
            path.write_text(lzo[mode + '_checks_tsv'], encoding='utf-8')
            verify(args.frontend, path, expected_count=394)
        raw_checks = dict(line.split('\t') for line in lzo['raw_checks_tsv'].splitlines())
        assert len(raw_checks) == 394
        with args.frontend.open('rb') as archive:
            for name, offset, info in entries(args.frontend):
                expected, compressed = struct.unpack_from('<II', info, 20)
                archive.seek(offset)
                raw = decompress_fable(archive.read(compressed), expected)
                assert zlib.crc32(raw) == int(raw_checks[name], 16), name
        checksums.append(texture['checks_tsv'] + lzo['preview_checks_tsv'] + lzo['base_checks_tsv'] + lzo['raw_checks_tsv'])
        summary['runs'].append({'abi': abi, 'texture_checks': texture['checks'],
                                'direct_rgba_matches': texture['rgba_byte_matches'],
                                'pillow_crc32_matches': matched, 'generated_pixel_cases': 96,
                                'lzo_checks': lzo['checks'], 'lzo_raw_crc32_matches': 394,
                                'independent_lzo_vectors':85, 'bounded_random_streams':2000,
                                'previously_missing_texture_draws':4,
                                'preview_pillow_matches': 394, 'base_pillow_matches': 394,
                                'gl_draw_and_recreation': True})
        summary['runs'][-1]['father_rule_windows_matches']=512
    assert checksums[0] == checksums[1], 'Cross-ABI checksum differences'
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(summary, indent=2))


if __name__ == '__main__':
    main()
