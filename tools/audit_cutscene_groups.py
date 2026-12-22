"""Audit normal-return group exits and prefix-collision reachability in retail code."""
import argparse,hashlib,json
from pathlib import Path
from collections import Counter
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from prologue_code_anchors import Pe
LIMITS=[(0xcc04f9,0xcc7081),(0xcc7081,0xcc7122),(0xcc7122,0xcc8464),(0xcc8464,0xcd17fd)]
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);p.add_argument('folder',type=Path);p.add_argument('output',type=Path);a=p.parse_args();a.output.mkdir(parents=True,exist_ok=True);pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 blocks=json.loads((a.folder/'blocks.json').read_text(encoding='utf-8'));code=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.read(0xcbfb7d,0xcd2000-0xcbfb7d),0xcbfb7d));by={x.address:i for i,x in enumerate(code)}
 def group(va):return next(i for i,(lo,hi) in enumerate(LIMITS) if lo<=va<hi)
 exits=[]
 for index,(lo,hi) in enumerate(LIMITS):
  outward=[]
  for x in code:
   if not lo<=x.address<hi:continue
   assert not x.mnemonic.startswith('ret') and not x.mnemonic.startswith('loop')
   if x.mnemonic.startswith('j'):
    assert x.op_str.startswith('0x');target=int(x.op_str,16)
    if not lo<=target<hi:outward.append({'site':x.address,'target':target,'kind':x.mnemonic})
  expected=[{0xcc7081},{0xcc7122},{0xcc8464,0xcc8469},{0xcd17fd}][index];assert set(x['target'] for x in outward)==expected
  exits.append({'start':lo,'end':hi,'outward_counts':dict(Counter(hex(x['target']) for x in outward)),'branches':outward,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()})
 for b in blocks:
  b['group']=group(b['start']);tail=code[by[b['end']]:by[b['end']]+35];k=next(i for i,x in enumerate(tail) if x.mnemonic.startswith('j'));branch=tail[k];assert branch.mnemonic in ['je','jne'];guard=tail[k-1];assert (guard.mnemonic,guard.op_str) in [('test','bl, bl'),('cmp','byte ptr [ebp + 0x7f], 0')]
  cleanup=[x for x in tail[:k] if x.mnemonic=='call'];assert len(cleanup)==1 and cleanup[0].op_str=='0x99eae0'
  b['compare_end']=b['end'];b['end']=branch.address;b['memory_flag']=int(guard.mnemonic=='cmp');b['cleanup_site']=cleanup[0].address;b['comparison_sha256']=b['sha256'];b['sha256']=hashlib.sha256(pe.read(b['start'],b['end']-b['start'])).hexdigest();b['match_branch']={'site':branch.address,'kind':branch.mnemonic,'target':int(branch.op_str,16),'fallthrough':branch.address+branch.size}
 counts=[sum(b['group']==g for b in blocks) for g in range(4)];assert counts==[79,1,19,85]
 collisions=[]
 for i,longer in enumerate(blocks):
  for shorter in blocks[i+1:]:
   if not longer['verb'].startswith(shorter['verb']):continue
   same=longer['group']==shorter['group'];entry=longer['match_branch'];assert entry['kind']=='je';reachable=False
   if same:
    lo,hi=LIMITS[longer['group']];todo=[entry['fallthrough']];seen=set()
    while todo:
     va=todo.pop()
     if va in seen or not lo<=va<hi:continue
     seen.add(va);x=code[by[va]]
     if x.mnemonic.startswith('j'):
      todo.append(int(x.op_str,16))
      if x.mnemonic!='jmp':todo.append(x.address+x.size)
     else:todo.append(x.address+x.size)
    reachable=shorter['start'] in seen;assert not reachable
   collisions.append({'longer':longer['verb'],'shorter':shorter['verb'],'same_group':same,'shorter_comparison_reachable_after_match':reachable if same else 'later group'})
 (a.output/'blocks.json').write_text(json.dumps(blocks,indent=2)+'\n',encoding='utf-8')
 lines=[]
 for b in blocks:lines.append('\t'.join(map(str,[b['start'],b['end'],b['literal_site'],b['literal_va'],b['verb'],b['group'],b['memory_flag'],b['cleanup_site']]+[c['site'] for c in b['calls']])))
 (a.output/'blocks.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
 audit={'status':'pass','scope':'Normal-return intraprocedural control-flow; calls modeled as returning normally, no handler effects or exception/coroutine unwind acceptance.','groups':exits,'prefix_counts':counts,'collisions':collisions,'assumptions':['No callback overwrites local dispatch text','Calls return normally; blocking/cancellation/exception semantics belong to handlers','Matched names identify potential bodies; actor/resource/argument guards still apply']}
 (a.output/'control-flow.json').write_text(json.dumps(audit,indent=2)+'\n',encoding='utf-8')
 header='#pragma once\n#include "cutscene-verbs.hpp"\nnamespace slopport {\n// First matching known prefix in each normal-return comparison group; not handler effects.\ninline std::array<std::string_view,4> cutsceneVerbGroups(std::string_view text){\n constexpr std::array<size_t,4> ends={79,80,99,184};std::array<std::string_view,4> out{};size_t begin=0;\n for(size_t group=0;group<4;++group){for(size_t i=begin;i<ends[group];++i){auto prefix=cutsceneVerbPrefixes[i];if(text.substr(0,prefix.size())==prefix){out[group]=prefix;break;}}begin=ends[group];}return out;\n}\n}\n'
 native=Path('native/cutscene-verb-groups.hpp')
 if native.exists():assert native.read_text(encoding='utf-8')==header
 else:native.write_text(header,encoding='utf-8')
 print('PASS:4 groups,19 prefix collisions and normal-return exits audited')
if __name__=='__main__':main()
