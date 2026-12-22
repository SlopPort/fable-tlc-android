"""Compare complete native ARM boundary traces to repeated original Windows traces."""
import argparse
import hashlib
import json
from pathlib import Path
from replay_quest import FIELDS, first_difference, trace_bytes


def compare(corpus,device):
    if corpus.get('schema')!=1 or tuple(corpus.get('trace_fields',()))!=FIELDS:raise ValueError('Unsupported trace schema or field order')
    expected={case['scenario']['id']:case for case in corpus['scenarios']}
    if len(expected)!=len(corpus['scenarios']):raise ValueError('Duplicate expected scenario id')
    output={'schema':1,'status':'pass','scope':corpus['scope'],'runs':[]}
    if device['status']!='pass':raise ValueError('Device checks did not pass')
    if len(device['runs'])!=2 or {run['abi'] for run in device['runs']}!={'armeabi-v7a','arm64-v8a'}:raise ValueError('Both ABI results required')
    for run in device['runs']:
        replay=run['result']['father_replay']
        if replay['status']!='pass':raise ValueError('Native replay failed')
        actual={case['id']:case for case in replay['traces']}
        if len(actual)!=len(replay['traces']) or set(actual)!=set(expected):raise ValueError('Scenario coverage differs')
        for name,reference in expected.items():
            case=actual[name]
            if case['scenario_sha256']!=reference['scenario_sha256']:raise ValueError('Different scenario input: '+name)
            difference=first_difference(reference['trace'],case['trace'])
            if difference:
                return {'schema':1,'status':'fail','abi':run['abi'],'scenario':name,'first_difference':difference}
            digest=hashlib.sha256(trace_bytes(case['trace'])).hexdigest()
            if digest!=reference['trace_sha256'] or case['repeat_sha256']!=reference['repeat_sha256']:raise ValueError('Replay digest/repetitions mismatch: '+name)
            if case['final_state']!=reference['final_state']:raise ValueError('Replay final state mismatch: '+name)
        if replay['runs']!=sum(case['windows_repetitions'] for case in expected.values()):raise ValueError('Replay repetition coverage differs')
        output['runs'].append({'abi':run['abi'],'scenarios':len(expected),'steps_per_replay':sum(len(case['trace']) for case in expected.values()),'runs':replay['runs'],'all_steps_match':True})
    return output


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('corpus',type=Path);parser.add_argument('device',type=Path);parser.add_argument('--apk',type=Path,required=True);parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args();corpus=json.loads(args.corpus.read_text(encoding='utf-8-sig'));device=json.loads(args.device.read_text(encoding='utf-8-sig'))
    if hashlib.sha256(args.apk.read_bytes()).hexdigest()!=device['apk_sha256'].lower():raise ValueError('Device report describes another APK')
    result=compare(corpus,device);result['apk_sha256']=device['apk_sha256'].lower();result['corpus_sha256']=hashlib.sha256(args.corpus.read_bytes()).hexdigest()
    args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8',newline='\n')
    print(json.dumps(result,indent=2))
    return 0 if result['status']=='pass' else 1


if __name__=='__main__':raise SystemExit(main())
