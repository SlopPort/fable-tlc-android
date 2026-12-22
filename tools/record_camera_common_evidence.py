"""Bind common-camera kernel probes to the tested, isolated APK pair."""
import hashlib
import json
import sys
import zipfile
from pathlib import Path

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))

apk_dir = Path(sys.argv[1])
reference = read('build/camera-common-oracle/report.json')
world = read('build/cutscene-world/device.json')
facing = read('build/cutscene-facing/device.json')
manifest = read(apk_dir / 'manifest.json')
for name, digest in manifest.items():
    assert sha(apk_dir / name) == digest.lower(), name
assert manifest['SlopPort.apk'] == '07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0'
for report in [world, facing]:
    assert report['status'] == 'pass'
    assert {row['abi'] for row in report['runs']} == {'armeabi-v7a', 'arm64-v8a'}
    assert report['apk_sha256'].lower() == manifest['SlopPort.apk']
    assert report['tests_sha256'].lower() == manifest['SlopPort-tests.apk']
assert all(row['result']['camera_common_observations'] == 2048 for row in world['runs'])
assert reference['status'] == 'pass' and reference['observations'] == 2048
libraries = {}
with zipfile.ZipFile(apk_dir / 'SlopPort-tests.apk') as archive:
    for kind, key in [('inputs', 'inputs_sha256'), ('reference', 'trace_sha256')]:
        assert hashlib.sha256(archive.read('assets/camera-common-' + kind + '.tsv')).hexdigest() == reference[key]
    for abi, elf_class in [('armeabi-v7a', 1), ('arm64-v8a', 2)]:
        payload = archive.read('lib/' + abi + '/libslopport_checks.so')
        assert payload[:5] == b'\x7fELF' + bytes([elf_class])
        libraries[abi] = hashlib.sha256(payload).hexdigest()
before = read('build/camera-common-sources-before.json')
current = {p.as_posix() for base in ['native', 'android/src', 'android-test/src', 'android-test/native']
           for p in Path(base).rglob('*') if p.is_file() and p.suffix in ['.hpp', '.cpp', '.inc', '.java']}
assert current == set(before)
assert all(sha(path) == digest for path, digest in before.items())
identity = read('build/camera-common-installed.json')
assert identity['status'] == 'pass' and identity['arm64_restored']
assert identity['apk_sha256'] == manifest['SlopPort.apk']
assert identity['tests_sha256'] == manifest['SlopPort-tests.apk']
assert 'Ran 34 tests' in Path('build/camera-common-python-tests.log').read_text(encoding='utf-8-sig')
sources = list(before) + ['tools/windows-camera-common-oracle.cpp', 'tools/camera-common-fixture.hpp',
    'tools/make_camera_common_inputs.py', 'tools/verify_camera_common_trace.py',
    'verify-camera-common-oracle.ps1', 'build-device-tests.ps1',
    'tools/verify-cutscene-world.ps1', 'tools/record_camera_common_evidence.py']
result = {
    'status': 'pass', 'scope': 'Step101: common camera orchestration and pitch limiter; controlled host boundaries, test-only ARM JNI.',
    'apk_sha256': manifest['SlopPort.apk'], 'tests_sha256': manifest['SlopPort-tests.apk'],
    'production_apk_unchanged_from_step100': True, 'test_libraries_sha256': libraries,
    'reference': reference, 'world_device': world['runs'], 'facing_regression': facing['runs'],
    'installed_identity': identity, 'python_tests': 34, 'compilation_sources_unchanged': True,
    'sources_sha256': {path: sha(path) for path in sources},
    'limitations': [
        'Original full 0x84DC10 body and 0x84CDF0 pitch limiter execute on Windows. Vtable update/parameter access, character/obstacle/height/root and collision trace are authored non-noop boundaries; their order and intermediate arguments are checked. Actual world callbacks and resource lifetime are not implemented.',
        '1024 own inputs at PC53/PC64 give2048 observations per ABI. All16 control combinations cross both XY flags. Finite computed components allow absolute1e-12; computed NaNs compare by class. Remaining fields/events compare bit exactly. This is sampled arithmetic parity, not exhaustive FPU/CRT parity.',
        'The new common header is compiled by the test-only libslopport_checks.so on ARM32/64; it is not linked into the unchanged production APK. Fixture callbacks are excluded from production.',
        'Height is queried unconditionally but its candidate is used only in the enabled obstacle branch. Direction precedes eye correction. These semantics must be preserved by a future live adapter.',
        'Macro6 UseCamera remains blocked. Real animated Hero points, character/obstacle protocols, manager queue/lifetime, projection/aspect, clock, CameraPause and full checkpoint remain open.',
        'No new full verify-device, full quest playthrough, cold restart or warmed gameplay performance acceptance. Previous full verify-device belongs to step99 APK e489b45f. Isolated world profile cleaned; ARM64 restored.'
    ]
}
Path('docs/evidence/week-096-camera-common-update.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
print('Recorded common camera kernel evidence; live activation remains open')
