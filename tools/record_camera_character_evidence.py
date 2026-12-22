"""Bind character camera correction probes to their tested APK pair."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json')
assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/camera-character-oracle/report.json')
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk']
 assert report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['camera_character_observations']==4096 and r['result']['camera_common_observations']==2048 for r in world['runs'])
assert reference['status']=='pass' and reference['observations']==4096
libraries={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for kind,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-character-'+kind+'.tsv')).hexdigest()==reference[key]
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls])
  libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/camera-character-sources-before.json')
assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p!='build-device-tests.ps1' and p!='verify-camera-character-oracle.ps1'}
identity=read('build/camera-character-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/camera-character-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_camera_character_evidence.py']
result={'status':'pass','scope':'Step102: original character-dependent camera eye/target correction, explicit snapshots and gated branches. Not live Hero binding.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],
 'production_apk_unchanged_from_step100':True,'test_libraries_sha256':libraries,'reference':reference,
 'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,'python_tests':34,
 'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Original whole0x84D910..0x84DB2E executes on Windows, including gating and inline x87 exp. Entity/root/resource/property/getter calls and vtable predicates are authored boundaries with invocation counts checked. Actual lookup, property semantics and refcount lifecycle remain unresolved.',
 '2048 authored finite snapshots with positive resource/getter values at PC53/PC64 give4096 observations, including2304 active corrections. Gate combinations, near/far/zero-horizontal displacement and unity ratios are covered. Inactive outputs are exact input copies. Computed outputs allow1 binary32 ULP and NaN class, not payload. Not exhaustive input-space or FPU-status parity; zero/invalid resource denominators are not accepted by this corpus.',
 'Snapshot values explicitly represent resource+60, resource+5C, getter0x664BA0 and virtual+3C. They are not equated to an invented universal model scale. Missing Hero is not represented by defaults.',
 'New correction and common kernels are compiled in a test-only ARM JNI library. The unchanged production APK does not yet invoke them. Character/obstacle/animated-point adapters, manager queue/lifetime, clock and projection remain open; Macro6 UseCamera remains blocked.',
 'No new full verify-device, full quest playthrough, cold restart or warmed gameplay performance acceptance. Isolated probe profile cleaned and ARM64 restored.'
 ]}
Path('docs/evidence/week-096-camera-character-correction.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded character camera correction evidence')
