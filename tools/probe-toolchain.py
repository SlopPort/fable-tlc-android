"""Bounded, local toolchain probes. Never changes tool installations or permissions."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]


def clean(text, replacements):
    for source, token in sorted(replacements, key=lambda pair: len(pair[0]), reverse=True):
        if source:
            text = text.replace(source, token).replace(source.replace('\\', '/'), token).replace(repr(source)[1:-1], token)
    return text


def run_probe(name, command, timeout, replacements, **extra):
    start = time.monotonic()
    child = None
    try:
        child = subprocess.Popen([str(part) for part in command], cwd=ROOT,
                                 stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                                 stderr=subprocess.STDOUT, text=True, errors='replace')
        try:
            output, _ = child.communicate(timeout=timeout)
            state = 'pass' if child.returncode == 0 else 'fail'
        except subprocess.TimeoutExpired:
            # Only the process tree started by this probe is terminated.
            if os.name == 'nt':
                subprocess.run(['taskkill', '/PID', str(child.pid), '/T', '/F'],
                               capture_output=True, timeout=5, check=False)
            if child.poll() is None:
                child.kill()
            try:
                output, _ = child.communicate(timeout=5)
            except subprocess.TimeoutExpired as pending:
                output = pending.output or ''
                if isinstance(output, bytes):
                    output = output.decode(errors='replace')
                child.stdout.close()
                output += '\nWARNING: a descendant may still hold a pipe; inspect and stop only this probe tree.'
            state = 'timeout'
        return dict(name=name, status=state, exit_code=child.returncode,
                    seconds=round(time.monotonic()-start, 3),
                    output=clean(output[-12000:], replacements), **extra)
    except (OSError, subprocess.TimeoutExpired) as error:
        if child is not None and child.poll() is None:
            child.kill()
        return dict(name=name, status='error', seconds=round(time.monotonic()-start, 3),
                    output=clean(str(error), replacements), **extra)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ndk', type=Path, required=True)
    parser.add_argument('--desktop-cxx', help='Optional separate desktop compiler diagnostic')
    parser.add_argument('--timeout', type=int, default=15)
    parser.add_argument('--output', type=Path, default=ROOT/'build/toolchain-report.json')
    args = parser.parse_args()
    if not 1 <= args.timeout <= 60:
        parser.error('timeout must be between 1 and 60 seconds')
    build = ROOT/'build/week-01'
    build.mkdir(parents=True, exist_ok=True)
    substitutions = [(str(ROOT), '<project>'), (str(Path.home()), '<home>'),
                     (str(args.ndk), '<ndk>'), (os.environ.get('JAVA_HOME', ''), '<jdk>')]
    suffix = '.exe' if os.name == 'nt' else ''
    host = 'windows-x86_64' if os.name == 'nt' else 'linux-x86_64'
    clang = args.ndk/'toolchains/llvm/prebuilt'/host/'bin'/('clang++'+suffix)
    reports = []
    version = run_probe('ndk-version', [clang, '--version'], args.timeout, substitutions)
    reports.append(version)
    if version['status'] == 'pass':
        for abi, triple in [('arm64-v8a', 'aarch64-linux-android23'),
                            ('armeabi-v7a', 'armv7a-linux-androideabi23')]:
            binary = build/('smoke-'+abi)
            reports.append(run_probe('ndk-cpp-smoke',
                [clang, '--target='+triple, '-std=c++17', '-O2',
                 ROOT/'native/toolchain-smoke.cpp', '-o', binary],
                args.timeout, substitutions, abi=abi))
    else:
        reports.append(dict(name='ndk-cpp-smoke', status='blocked', reason='NDK version probe failed; compilation not attempted'))
    desktop = shutil.which(args.desktop_cxx) if args.desktop_cxx else None
    if desktop:
        reports.append(run_probe('desktop-cpp-smoke',
            [desktop, '-std=c++17', '-O2', ROOT/'native/toolchain-smoke.cpp',
             '-o', build/('smoke-desktop'+suffix)], args.timeout, substitutions))
        if reports[-1]['status'] == 'pass':
            result = run_probe('desktop-smoke-result', [build/('smoke-desktop'+suffix)], args.timeout, substitutions)
            if result['status'] == 'pass' and result['output'].strip() != 'slopport-cpp-smoke 468acf02':
                result['status'] = 'fail'
            reports.append(result)
    elif args.desktop_cxx:
        reports.append(dict(name='desktop-cpp-smoke', status='unavailable'))
    result = {'schema': 1, 'probes': reports,
              'native_compilation_verified': any(p['name']=='ndk-cpp-smoke' and p['status']=='pass' for p in reports)}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, ensure_ascii=True)+'\n', encoding='utf-8')
    for probe in reports:
        print(probe['name']+': '+probe['status'])
    return 0 if result['native_compilation_verified'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
