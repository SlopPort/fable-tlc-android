"""Bind recovered water-height providers to current source, APKs and Huawei."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import zipfile

def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))

def main():
    folder,adb,serial=Path(sys.argv[1]),sys.argv[2],sys.argv[3]
    manifest=read(folder/'manifest.json');assert all(sha(folder/p)==s for p,s in manifest.items())
    before=read('build/terrain-water-sources-before.json');assert all(sha(p)==s for p,s in before.items())
    current={p.as_posix() for r in ['native','android','android-test','tools'] for p in Path(r).rglob('*') if p.is_file() and '__pycache__' not in p.parts}|{p.as_posix() for p in Path('.').glob('*.ps1')}
    assert current-{'tools/record_terrain_water_evidence.py'}==set(before)
    reference=read('build/terrain-water-oracle/report.json')
    assert reference['status']=='pass' and reference['exact'] and reference['observations']==8192 and reference['retail_cases']==384 and reference['retail_nonzero']==190
    world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json');full=read('build/device-checks/terrain-water.json')
    for report in [world,facing,full]:
        assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
        assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
    assert full['restored_abi']=='arm64-v8a'
    for run in world['runs']:
        row=run['result'];assert [row[k] for k in ['terrain_water_observations','terrain_water_retail_checks','terrain_water_retail_nonzero','terrain_water_missing_checks']]==[8192,384,190,5]
    libraries={}
    for name in ['SlopPort.apk','SlopPort-tests.apk']:
        with zipfile.ZipFile(folder/name) as archive:
            lib='libslopport_checks.so' if 'tests' in name else 'libslopport.so';libraries[name]={}
            for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
                payload=archive.read('lib/'+abi+'/'+lib);assert payload[:5]==b'\x7fELF'+bytes([cls]);libraries[name][abi]=hashlib.sha256(payload).hexdigest()
            if 'tests' in name:
                for asset,source in [('inputs.tsv','oracle-inputs.tsv'),('reference.tsv','windows.tsv'),('retail.json','retail-expected.json')]:
                    assert archive.read('assets/terrain-water-'+asset)==Path('build/terrain-water-oracle/'+source).read_bytes()
                assert not any('oracle-inputs' in p or 'retail-inputs' in p or 'retail_parser' in p for p in archive.namelist())
    def shell(*args):return subprocess.check_output([adb,'-s',serial,'shell',*args],text=True).strip()
    installed={}
    for package,name in [('org.slopport.fable','SlopPort.apk'),('org.slopport.fable.tests','SlopPort-tests.apk')]:
        remote=shell('pm','path',package).splitlines();assert len(remote)==1 and remote[0].startswith('package:')
        digest=shell('sha256sum',remote[0][8:]).split()[0];assert digest==manifest[name]
        assert 'primaryCpuAbi=arm64-v8a' in shell('dumpsys','package',package);installed[name]=digest
    shell('am','force-stop','org.slopport.fable')
    cleanup=shell('am','instrument','--abi','arm64-v8a','-w','-e','phase','cleanup','org.slopport.fable.tests/.CutsceneWorldChecks')
    assert 'INSTRUMENTATION_CODE: -1' in cleanup
    lines=[line.split('report=',1)[1] for line in cleanup.splitlines() if line.startswith('INSTRUMENTATION_RESULT: report=')]
    assert len(lines)==1 and json.loads(lines[0])==dict(status='pass',phase='cleanup')
    log=Path('build/terrain-water-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
    result=dict(status='pass',step=111,date='2026-12-06',scope='Water/additional-height kernels and production loaded-snapshot query, not complete camera or water rendering.',
        artifacts=manifest,libraries_sha256=libraries,reference=reference,world_device=world['runs'],facing_regression=facing['runs'],
        full_device_report=full,installed_sha256=installed,arm64_restored=True,isolated_profile_clean=True,python_tests=34,
        compilation_sources_unchanged=True,sources_sha256=before,evidence_writer_sha256=sha(__file__),
        theme_field_binding=read('build/terrain-theme-field-binding.json'),
        limitations=[
            'Whole81FB00/81FCC0/81FEC0/63A420 and original CRT execute on Windows; theme acquisition/destructors, world validation/lookup and transform are authored bridges. Fixture refcounts and event hashes check nested acquire/destruction order, not original resource-manager lifetime.',
            '4096 own cases at PC53/PC64 yield8192 observations/155648 exact words; 384 private four-corner proxies give768 observations/14592 exact words. Private source cells/definitions never enter APK. Numeric coverage is not exhaustive x87 arithmetic equivalence.',
            'NativeScene.loadedTerrainWaterHeight uses decoded actual Terrain and strict25-tag ENGINE_THEME snapshots, raw stored layer weights and wrapped final byte weight. It implements the additional-height category, not groundHeight or visible animated water.',
            'Loaded snapshot lookup throws unavailable rather than fabricating original missing-map false/zero. Public API returns NaN for unavailable required data or nonfinite/out-of-integer-domain coordinates; known zero is distinct. Immutable cached-definition leases do not reproduce intrusive lifetime or streaming.',
            'Three actual maps give384 live queries per ABI,190 nonzero and194 zero, bit exact against original-code proxy outputs; five missing/nonfinite/out-of-domain queries return NaN. Base terrain height remains unchanged. Cross-map/streaming behavior still needs original full lookup acceptance.',
            'Native kernel retains binary64 average for subsequent surface binding; the public float diagnostic must not be used to replace that wider internal value. Surface category, live camera, entity geometry/list, Hero and camera manager/clock/projection remain unbound. Macro6 remains blocked.',
            'Fresh full verify-device and world/facing regressions pass for this frozen pair; no new whole quest_test, cold-save restart or warm gameplay performance acceptance. Packages95/96 and complete roadmap remain open.'
        ])
    Path('docs/evidence/week-096-terrain-water-height.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('Recorded water-height evidence; sources, artifacts, full checks and installed ARM64 identities verified.')

if __name__=='__main__':main()
