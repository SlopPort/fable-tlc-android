"""Versioned boundary replays and first-difference diagnostics, backed by Windows code.

Currently supports only father_intro_boundary. Inputs are code-boundary events,
not recovered player actions or a complete game's event stream.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess

FIELDS=('step','before','reached_commit_boundary','needs_intro','after','needs_intro_after')


def unique_object(pairs):
    result={}
    for key,value in pairs:
        if key in result: raise ValueError('Duplicate JSON field: '+key)
        result[key]=value
    return result


def load_scenario(path):
    if path.stat().st_size>1024*1024: raise ValueError('Scenario exceeds 1 MiB')
    scenario=json.loads(path.read_text(encoding='utf-8-sig'),object_pairs_hook=unique_object)
    if not isinstance(scenario,dict) or set(scenario)!={'schema','id','rule','initial_state','events'}: raise ValueError('Invalid scenario fields')
    if type(scenario['schema']) is not int or scenario['schema']!=1: raise ValueError('Unsupported replay schema')
    if not isinstance(scenario['id'],str) or not re.fullmatch(r'[A-Za-z0-9_-]{1,64}',scenario['id']): raise ValueError('Invalid scenario id')
    if scenario['rule']!='father_intro_boundary': raise ValueError('Unsupported replay rule')
    state=scenario['initial_state']
    if not isinstance(state,dict) or set(state)!={'intro_flag'} or type(state['intro_flag']) is not int or not 0<=state['intro_flag']<=255: raise ValueError('Invalid initial intro flag')
    if not isinstance(scenario['events'],list) or len(scenario['events'])>4096: raise ValueError('Replay exceeds 4096 events')
    for event in scenario['events']:
        if not isinstance(event,dict) or set(event)!={'reached_commit_boundary'} or type(event['reached_commit_boundary']) is not bool: raise ValueError('Unknown boundary event')
    return scenario


def trace_bytes(rows): return b''.join(struct.pack('<6I',*row) for row in rows)


def first_difference(expected,actual):
    for index,(left,right) in enumerate(zip(expected,actual)):
        for field,(a,b) in enumerate(zip(left,right)):
            if a!=b:return {'step':index,'field':FIELDS[field],'expected':a,'actual':b}
        if len(left)!=len(right):return {'step':index,'field':'row_length','expected':len(left),'actual':len(right)}
    if len(expected)!=len(actual):return {'step':min(len(expected),len(actual)),'field':'trace_length','expected':len(expected),'actual':len(actual)}
    return None


def parse_windows_trace(text,scenario):
    rows=[];before=scenario['initial_state']['intro_flag']
    for index,line in enumerate(text.splitlines()):
        row=list(map(int,line.split('\t')))
        if len(row)!=6 or index>=len(scenario['events']): raise ValueError('Malformed Windows replay row')
        if row[0]!=index or row[1]!=before or row[2]!=int(scenario['events'][index]['reached_commit_boundary']): raise ValueError('Windows trace input/state chain mismatch')
        if row[3] not in (0,1) or not 0<=row[4]<=255 or row[5] not in (0,1): raise ValueError('Windows trace output out of bounds')
        rows.append(row);before=row[4]
    if len(rows)!=len(scenario['events']): raise ValueError('Missing Windows replay steps')
    return rows


def capture(scenario,oracle,executable,output,repetitions):
    directory=output/scenario['id'];directory.mkdir(parents=True,exist_ok=True)
    protocol=directory/'inputs.txt'
    values=['SLOPPORT_FATHER_REPLAY_1',str(scenario['initial_state']['intro_flag']),str(len(scenario['events']))]
    values.extend(str(int(event['reached_commit_boundary'])) for event in scenario['events'])
    protocol.write_text('\n'.join(values)+'\n',encoding='ascii',newline='\n')
    traces=[];digests=[]
    for run in range(repetitions):
        result=subprocess.run([str(oracle.resolve()),str(executable.resolve()),'--replay',str(protocol.resolve())],capture_output=True,text=True,check=True,timeout=30)
        rows=parse_windows_trace(result.stdout,scenario)
        if traces:
            difference=first_difference(traces[0],rows)
            if difference:raise ValueError('Nondeterministic Windows replay: '+json.dumps(difference))
        traces.append(rows);digests.append(hashlib.sha256(trace_bytes(rows)).hexdigest())
    return {'scenario':scenario,'scenario_sha256':hashlib.sha256(json.dumps(scenario,sort_keys=True,separators=(',',':')).encode()).hexdigest(),
            'trace':traces[0],'trace_sha256':digests[0],'windows_repetitions':repetitions,'repeat_sha256':digests,
            'final_state':{'intro_flag':traces[0][-1][4] if traces[0] else scenario['initial_state']['intro_flag']}}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('scenario',type=Path);parser.add_argument('--oracle',type=Path,required=True)
    parser.add_argument('--executable',type=Path,required=True);parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--repetitions',type=int,default=3)
    args=parser.parse_args()
    if not 1<=args.repetitions<=10:parser.error('Repetitions must be 1..10')
    paths=sorted(args.scenario.glob('*.json')) if args.scenario.is_dir() else [args.scenario]
    if not paths:parser.error('No scenarios')
    scenarios=[load_scenario(path) for path in paths]
    if len({s['id'] for s in scenarios})!=len(scenarios):raise ValueError('Duplicate scenario id')
    results=[capture(s,args.oracle,args.executable,args.output,args.repetitions) for s in scenarios]
    report={'schema':1,'status':'pass','scope':'Stateful original Windows gate/store replays, not full dialogue or game replay',
            'trace_fields':FIELDS,'trace_encoding':'six unsigned little-endian 32-bit integers per step',
            'executable_sha256':hashlib.sha256(args.executable.read_bytes()).hexdigest(),
            'oracle_binary_sha256':hashlib.sha256(args.oracle.read_bytes()).hexdigest(),'scenarios':results}
    args.output.mkdir(parents=True,exist_ok=True)
    (args.output/'corpus.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8',newline='\n')
    print(f'PASS: {len(results)} scenarios, {sum(len(r["trace"]) for r in results)} steps, {args.repetitions} identical Windows replays each')


if __name__=='__main__':main()
