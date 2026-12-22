import copy
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from replay_quest import first_difference, load_scenario, parse_windows_trace, trace_bytes
from compare_replay import compare


def scenario():
    return {'schema':1,'id':'test','rule':'father_intro_boundary','initial_state':{'intro_flag':0},'events':[{'reached_commit_boundary':False},{'reached_commit_boundary':True}]}


class ReplayTests(unittest.TestCase):
    def load(self,value):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'scenario.json';path.write_text(json.dumps(value),encoding='utf-8')
            return load_scenario(path)
    def test_valid_and_empty(self):
        self.assertEqual(self.load(scenario()),scenario())
        empty=scenario();empty['events']=[];self.assertEqual(self.load(empty)['events'],[])
    def test_reject_ambiguous_state_or_input(self):
        cases=[]
        for flag in (-1,256,True,0.0):
            value=scenario();value['initial_state']['intro_flag']=flag;cases.append(value)
        for event in ({'reached_commit_boundary':1},{'reset':True},{'reached_commit_boundary':True,'intro_flag':0}):
            value=scenario();value['events']=[event];cases.append(value)
        value=scenario();value['schema']=True;cases.append(value)
        value=scenario();value['rule']='unknown';cases.append(value)
        value=scenario();value['id']='../escape';cases.append(value)
        value=scenario();value['events']=[{'reached_commit_boundary':False}]*4097;cases.append(value)
        for value in cases:
            with self.subTest(value=str(value)[:90]),self.assertRaises(ValueError):self.load(value)
    def test_duplicate_json_fields(self):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'scenario.json';path.write_text('{"schema":1,"schema":2}')
            with self.assertRaisesRegex(ValueError,'Duplicate'):load_scenario(path)
    def test_state_chain_is_observed_not_reset(self):
        expected=[[0,0,0,1,0,1],[1,0,1,1,1,0]]
        self.assertEqual(parse_windows_trace('0\t0\t0\t1\t0\t1\n1\t0\t1\t1\t1\t0\n',scenario()),expected)
        with self.assertRaisesRegex(ValueError,'chain'):parse_windows_trace('0\t0\t0\t1\t0\t1\n1\t1\t1\t0\t1\t0\n',scenario())
        with self.assertRaisesRegex(ValueError,'Missing'):parse_windows_trace('',scenario())
    def test_first_divergence_names_exact_step_and_field(self):
        expected=[[0,0,0,1,0,1],[1,0,1,1,1,0]];actual=copy.deepcopy(expected);actual[1][4]=0
        self.assertEqual(first_difference(expected,actual),{'step':1,'field':'after','expected':1,'actual':0})
        self.assertEqual(first_difference(expected,expected[:1])['field'],'trace_length')
        self.assertIsNone(first_difference([],[]))
    def test_binary_hash_encoding(self):
        self.assertEqual(trace_bytes([[0,255,1,0,255,0]]),struct.pack('<6I',0,255,1,0,255,0))
    def test_host_comparator_detects_injected_regression(self):
        # Deliberate corruption proves the independent comparison actually fails.
        corpus_path=Path(__file__).resolve().parents[1]/'build/father-replay/corpus.json'
        device_path=Path(__file__).resolve().parents[1]/'build/father-replay/device.json'
        if not device_path.is_file():device_path=Path(__file__).resolve().parents[1]/'build/native-texture-checks/latest.json'
        if not corpus_path.is_file() or not device_path.is_file():self.skipTest('Device replay artifacts not built')
        corpus=json.loads(corpus_path.read_text(encoding='utf-8-sig'));device=json.loads(device_path.read_text(encoding='utf-8-sig'))
        if 'father_replay' not in device['runs'][0]['result']:self.skipTest('No device replay result yet')
        self.assertEqual(compare(corpus,device)['status'],'pass')
        broken=copy.deepcopy(device)
        case=next((item for item in broken['runs'][0]['result']['father_replay']['traces'] if item['trace']),None)
        if case is None:self.skipTest('Only empty replays supplied')
        expected_value=case['trace'][0][4];case['trace'][0][4]=(expected_value+1)%256
        result=compare(corpus,broken)
        self.assertEqual(result['status'],'fail');self.assertEqual(result['scenario'],case['id'])
        self.assertEqual(result['first_difference'],{'step':0,'field':'after','expected':expected_value,'actual':(expected_value+1)%256})


if __name__=='__main__':unittest.main()
