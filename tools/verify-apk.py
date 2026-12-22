"""Audit a SlopPort APK's ZIP, DEX and both native ELF libraries (not its signature)."""
import argparse
import hashlib
import json
import struct
from pathlib import Path
import zipfile

EXPECTED={'arm64-v8a':(2,183),'armeabi-v7a':(1,40)}


def audit(path):
    report={'schema':1,'scope':'ZIP/DEX/ELF; cryptographic signature is verified separately',
            'apk_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'libraries':[]}
    with zipfile.ZipFile(path) as apk:
        names=apk.namelist()
        if len(names)!=len(set(names)):
            raise ValueError('Duplicate ZIP entry')
        if 'AndroidManifest.xml' not in names or 'classes.dex' not in names:
            raise ValueError('Missing Android manifest or DEX')
        dex=apk.read('classes.dex')
        if not dex.startswith(b'dex\n'):
            raise ValueError('Invalid DEX magic')
        report['dex_version']=dex[4:7].decode('ascii')
        expected_paths={'lib/'+abi+'/libslopport.so' for abi in EXPECTED}
        actual={n for n in names if n.startswith('lib/') and n.endswith('.so')}
        if actual!=expected_paths:
            raise ValueError('Expected both ARM libraries; found '+', '.join(sorted(actual)))
        if any(name.lower().endswith(('.big','.lut','.lug','.wmv')) for name in names):
            raise ValueError('APK contains retail-data extensions')
        for abi,(elf_class,machine) in EXPECTED.items():
            name='lib/'+abi+'/libslopport.so'
            info=apk.getinfo(name)
            if info.file_size>16*1024*1024:
                raise ValueError('Unexpectedly large native library')
            data=apk.read(name)
            if len(data)<52 or data[:4]!=b'\x7fELF' or data[4]!=elf_class or data[5]!=1:
                raise ValueError('Wrong ELF header for '+abi)
            kind,actual_machine=struct.unpack_from('<HH',data,16)
            if kind!=3 or actual_machine!=machine:
                raise ValueError('Wrong shared-object type or machine for '+abi)
            report['libraries'].append({'abi':abi,'zip_entry':name,'bytes':len(data),
                'compressed_bytes':info.compress_size,'elf_class':elf_class,'elf_machine':machine,
                'sha256':hashlib.sha256(data).hexdigest()})
        report['status']='pass'
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk',type=Path)
    parser.add_argument('--output',type=Path)
    args=parser.parse_args()
    try:
        result=audit(args.apk)
    except (OSError,ValueError,KeyError,zipfile.BadZipFile) as error:
        result={'schema':1,'status':'fail','error':str(error)}
    if args.output:
        args.output.parent.mkdir(parents=True,exist_ok=True)
        args.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(result,indent=2))
    return 0 if result['status']=='pass' else 1


if __name__=='__main__':raise SystemExit(main())
