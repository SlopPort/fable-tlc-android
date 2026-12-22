"""Bind camera obstacle correction probes to their tested APK pair."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json')
assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/camera-obstacle-oracle/report.json')
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk']
 assert report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['camera_obstacle_observations']==4096 and r['result']['camera_common_observations']==2048 for r in world['runs'])
assert reference['status']=='pass' and reference['observations']==4096
libraries={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for kind,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-obstacle-'+kind+'.tsv')).hexdigest()==reference[key]
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls])
  libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/camera-obstacle-sources-before.json')
assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p!='build-device-tests.ps1' and p!='verify-camera-obstacle-oracle.ps1'}
identity=read('build/camera-obstacle-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/camera-obstacle-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_camera_obstacle_evidence.py']
result={'status':'pass','scope':'Step103: full obstacle wrapper and trace orchestration; authored world-query boundary.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],
 'production_apk_unchanged_from_step100':True,'test_libraries_sha256':libraries,'reference':reference,
 'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,'python_tests':34,
 'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Original whole0x84D2F0..0x84D78D and0x84DB30..0x84DC04 execute, including original vector normalizers and0x84CCC0 correction. Entity/anchor and world0x877C40 are authored boundaries. No real world collision or resource ownership is reproduced.',
 '2048 authored finite inputs at PC53/PC64 give4096 observations. Query counts0 through10, distance above/at100, both perpendicular branches, vertical-axis fallback, gate/fan combinations and both masks are covered. Query arguments and incoming flags/offset are recorded. Computed positions allow1 binary32 ULP; protocol/flags/counts and untouched words are exact. Not exhaustive input-space or FPU parity.',
 'World-query boolean is retained without claiming unproven hit/miss semantics. Authored responses vary by query index, including returned point/normal/offset and an opaque32-bit auxiliary output named flags in this provisional interface. It must not be interpreted as a known flags contract: follow-up analysis of0x877840 suggests an entity-related value. This verifies orchestration and arithmetic rather than actual collision detection.',
 'Obstacle state clears before the eligibility check. A successful first trace updates eye and sets the flag; the second trace may update eye again while the flag remains set even if it fails. Long traces and unsuccessful corrections preserve output values.',
 'New obstacle and previous common/character kernels are compiled in a test-only ARM JNI library. The unchanged production APK does not invoke them. Actual world-query and animated-character adapters, manager queue/lifetime, clock and projection remain open; Macro6 UseCamera remains blocked.',
 'No new full verify-device, full quest playthrough, cold restart or warmed gameplay performance acceptance. Isolated probe profile cleaned and ARM64 restored.'
 ]}
Path('docs/evidence/week-096-camera-obstacle-correction.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera obstacle correction evidence')
