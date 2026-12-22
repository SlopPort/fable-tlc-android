"""Bind the surface kernel's original-code and Huawei observations to artifacts."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import zipfile

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))

def main():
    apk_dir, adb, serial = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    manifest = read(apk_dir/'manifest.json')
    assert all(sha(apk_dir/p) == s for p,s in manifest.items())
    assert manifest['SlopPort.apk'] == '86476823a010372e3f371c9aa8927fe0a2445bb8afb55b6763226bea02439232'
    reference = read('build/terrain-surface-oracle/report.json')
    assert reference['exact'] and reference['observations'] == 8192
    world, facing = read('build/cutscene-world/device.json'), read('build/cutscene-facing/device.json')
    for report in [world, facing]:
        assert report['status'] == 'pass'
        assert {r['abi'] for r in report['runs']} == {'armeabi-v7a', 'arm64-v8a'}
        assert report['apk_sha256'].lower() == manifest['SlopPort.apk']
        assert report['tests_sha256'].lower() == manifest['SlopPort-tests.apk']
    assert all(r['result']['terrain_surface_observations'] == 8192 for r in world['runs'])
    before = read('build/terrain-surface-sources-before.json')
    assert all(sha(p) == s for p,s in before.items())
    current = {p.as_posix() for r in ['native','android','android-test','tools'] for p in Path(r).rglob('*') if p.is_file() and '__pycache__' not in p.parts} | {p.as_posix() for p in Path('.').glob('*.ps1')}
    assert current - {'tools/record_terrain_surface_evidence.py','tools/audit_terrain_theme_fields.py'} == set(before)
    libraries = {}
    for name in ['SlopPort.apk','SlopPort-tests.apk']:
        with zipfile.ZipFile(apk_dir/name) as archive:
            lib = 'libslopport_checks.so' if 'tests' in name else 'libslopport.so'
            libraries[name] = {}
            for abi, cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
                payload = archive.read('lib/'+abi+'/'+lib)
                assert payload[:5] == b'\x7fELF'+bytes([cls])
                libraries[name][abi] = hashlib.sha256(payload).hexdigest()
            if 'tests' in name:
                for asset, source in [('inputs','oracle-inputs'),('reference','windows')]:
                    assert archive.read('assets/terrain-surface-'+asset+'.tsv') == Path('build/terrain-surface-oracle/'+source+'.tsv').read_bytes()
                assert not any('retail-inputs' in p or 'oracle-inputs' in p for p in archive.namelist())
    def shell(*args):
        return subprocess.check_output([adb,'-s',serial,'shell',*args],text=True).strip()
    installed = {}
    for package, name in [('org.slopport.fable','SlopPort.apk'),('org.slopport.fable.tests','SlopPort-tests.apk')]:
        remote = shell('pm','path',package).splitlines()
        assert len(remote) == 1 and remote[0].startswith('package:')
        digest = shell('sha256sum',remote[0][8:]).split()[0]
        assert digest == manifest[name]
        assert 'primaryCpuAbi=arm64-v8a' in shell('dumpsys','package',package)
        installed[name] = digest
    shell('am','force-stop','org.slopport.fable')
    cleanup = shell('am','instrument','--abi','arm64-v8a','-w','-e','phase','cleanup','org.slopport.fable.tests/.CutsceneWorldChecks')
    assert 'INSTRUMENTATION_CODE: -1' in cleanup
    lines = [line.split('report=',1)[1] for line in cleanup.splitlines() if line.startswith('INSTRUMENTATION_RESULT: report=')]
    assert len(lines) == 1 and json.loads(lines[0]) == dict(status='pass',phase='cleanup')
    log = Path('build/terrain-surface-python-tests.log').read_text(encoding='utf-8-sig')
    assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
    result = dict(status='pass',step=110, date='2026-12-06',
        scope='Recovered surface height/predicate/category kernels; authored validation, height and normal providers. Test-only Android binding; production APK unchanged from step109.',
        artifacts=manifest,libraries_sha256=libraries,reference=reference,
        world_device=world['runs'],facing_regression=facing['runs'],python_tests=34,
        installed_sha256=installed,arm64_restored=True,isolated_profile_clean=True,
        compilation_sources_unchanged=True,sources_sha256=before,
        evidence_writer_sha256=sha(__file__),theme_field_binding=read('build/terrain-theme-field-binding.json'),theme_audit_sha256=sha('tools/audit_terrain_theme_fields.py'),limitations=[
            'Executes whole original 874F40,874F80,875550 and8751D0 with authored providers. Heights supplied as binary64 snapshots; this does not prove arbitrary original x87 extended-precision provider arithmetic.',
            '4096 authored cases in two x87 configurations; all 122880 output/protocol/event-hash words exact. Immediate clamping, marching, unchanged clear outputs, mode low-byte, NaNs, base spill and validation exits are represented. Not exhaustive input coverage.',
            'No production surface query binding, original map lookup/lifetime or theme-dependent extra-height provider acceptance. Normal provider in this suite is an authored constant, not original 63AB10.',
            'ENGINE_THEME factory462AE9, vtable1235194 and serializer45979B identified. Pinned schema and all462 tagged themes bind float6C to WaterHeight and enum70 to WaterType. Whole provider and lifetime still require reconstruction; no water rendering acceptance.',
            'No fresh full verify-device, cold-restart, whole quest_test or warm gameplay performance acceptance. Last full report remains step108. Macro6 and packages95/96 remain open.'
        ])
    Path('docs/evidence/week-096-terrain-surface-kernel.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('Recorded surface kernel evidence; sources, artifacts and installed ARM64 identities verified.')

if __name__ == '__main__':
    main()
