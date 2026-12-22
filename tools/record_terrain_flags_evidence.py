"""Bind recovered LEV/runtime flag conversion to the loaded production terrain."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json');assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/terrain-flags-oracle/report.json');assert reference['status']=='pass' and reference['observations']==8192
retail_metadata=read('build/terrain-flags-oracle/retail-expected.json')
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json');full=read('build/device-checks/terrain-flags.json')
for report in [world,facing,full]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['terrain_flags_observations']==8192 and r['result']['terrain_flags_retail_checks']==384 and r['result']['terrain_flags_missing_checks']==4 and r['result']['terrain_normal_retail_checks']==384 for r in world['runs'])
libraries={};checks={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs.tsv','inputs_sha256'),('reference.tsv','trace_sha256'),('retail.json','retail_expected_sha256')]:assert hashlib.sha256(archive.read('assets/terrain-flags-'+name)).hexdigest()==reference[key]
 assert not any('retail-inputs' in p or 'retail_parser' in p for p in archive.namelist())
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);checks[abi]=hashlib.sha256(payload).hexdigest()
with zipfile.ZipFile(apk_dir/'SlopPort.apk') as archive:
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/terrain-flags-sources-before.json');assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p not in ['build-device-tests.ps1','build-android.ps1','verify-terrain-flags-oracle.ps1']}
identity=read('build/terrain-flags-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/terrain-flags-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_terrain_flags_evidence.py']
result={'status':'pass','scope':'Step108: original post-reader cell flag conversion and production loaded-cell query, not completed terrain predicates or camera activation.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],'production_libraries_sha256':libraries,'test_libraries_sha256':checks,
 'reference':reference,'validated_version7_cells':retail_metadata['validated_version7_cells'],'retail_sources':retail_metadata['sources'],'world_device':world['runs'],'facing_regression':facing['runs'],'full_device':full,'installed_identity':identity,
 'python_tests':34,'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Original0x821FE3..0x822089 post-reader conversion executes on owned stack/register/grid context with an appended return. It includes coordinate/index arithmetic, inverted runtime row, height scaling2048, four flag writes and bit1-implies-bit3 dependency. Full reader0x8275B0 and resource-loader0x821A80 are analyzed but not executed. The source contract is current serialized21-byte/version7 cells under metadata version3.',
 '4096 own cases at PC53/PC64 give8192 observations and16384 bit-exact flag/height word comparisons. Each source flag byte and prior runtime flag covers all256 values, and all16 source low-bit combinations occur. The host checks all300 runtime-grid bytes per observation, including untouched cells/fields. This does not claim whole LEV-loading or FPU-status parity.',
 'Production Terrain caches only recovered bits1..4 from supported records, with source byte15->bit1,16->bit3,19->bit2,20->bit4 and bit1 forcing bit3. Source low bits are used literally, not a nonzero boolean. Other runtime reserved/state bits are not exposed as recovered source data. Unsupported records are marked unavailable rather than assigned default flags.',
 '384 production groundCellFlags calls per ABI read three actually loaded prologue maps; all cells in the three reference source maps were checked as serialized21/version7 by the independent pinned parser. Four missing/nonfinite positions return-1; height is checked unchanged around every flag query. Actual older-record decoding is not accepted.',
 'Public assets contain own cells and derived world XY/flag metadata and source hashes; original raw cells/parser/retail assets stay outside APKs. The same decoded flag mapping is now available to future predicate adapters, but engine predicate wrappers, map validity/fallback, geometry categories and camera scheduler are not activated.',
 'Fresh full verify-device, world/height/normal/march/camera/facing regressions and34 Python tests pass for this frozen pair. No new cold-save restart, full quest playthrough or warm gameplay performance acceptance. Macro6 UseCamera and the complete roadmap goal remain open. Isolated profile cleaned; ARM64 restored.'
 ]}
Path('docs/evidence/week-096-terrain-cell-flags.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded production terrain cell flag evidence')
