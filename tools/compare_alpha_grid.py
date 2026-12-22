"""Compare complete synthetic alpha grids, retaining hashes and bounded diagnostics."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path


def load(path):
    data=path.read_bytes()
    if len(data)!=256*256*4:
        raise ValueError('Expected exactly 65536 RGBA samples')
    return data


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('windows',type=Path);p.add_argument('android',type=Path)
    p.add_argument('--source',type=Path);p.add_argument('--output',type=Path,required=True)
    args=p.parse_args();reference=load(args.windows);actual=load(args.android)
    histogram=Counter();examples=[]
    for pixel in range(65536):
        at=pixel*4;expected=list(reference[at:at+4]);observed=list(actual[at:at+4])
        delta=max(abs(a-b) for a,b in zip(expected,observed));histogram[delta]+=1
        if delta>1 and len(examples)<16:
            examples.append({'draw_alpha':pixel//256,'texture_alpha':pixel%256,'windows':expected,'android':observed,'max_delta':delta})
    outside=sum(n for d,n in histogram.items() if d>1)
    report={'schema':1,'status':'pass' if not outside else 'fail','cases':65536,
            'windows_sha256':hashlib.sha256(reference).hexdigest(),'android_sha256':hashlib.sha256(actual).hexdigest(),
            'exact_cases':histogram[0],'outside_one_byte':outside,'max_channel_delta':max(histogram),
            'pixel_delta_histogram':dict(sorted(histogram.items())),'first_large_differences':examples,
            'scope':'Point-sampled red texture, vertex alpha 1, baseRef 240, ordinary draw-alpha path. Not full scene or filtered texture equivalence.'}
    if args.source:
        source=load(args.source);counts=Counter()
        for a in range(256):
            for t in range(256):
                quant=(a*t*4096)//(255*255)
                byte=(quant*255+2048)//4096
                counts[abs(source[(a*256+t)*4+3]-byte)]+=1
        report['source_alpha_observation']={'sha256':hashlib.sha256(source).hexdigest(),
            'model':'Truncate alpha product to 12 fractional bits, then nearest 8-bit value',
            'exact_cases':counts[0],'max_byte_delta':max(counts),'delta_histogram':dict(sorted(counts.items())),
            'limitation':'Empirical Windows HAL observation, not a universal DX9 precision requirement.'}
    args.output.parent.mkdir(parents=True,exist_ok=True)
    args.output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print(report['status'],report['exact_cases'],'exact;',outside,'outside tolerance; max',report['max_channel_delta'])
    return 0 if not outside else 1


if __name__=='__main__':raise SystemExit(main())
