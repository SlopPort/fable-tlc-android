"""Derive straight-line PC53 arithmetic, preserving retail float spill boundaries."""
import sys,re,hashlib
from pathlib import Path
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from capstone.x86_const import X86_OP_MEM,X86_OP_REG
from prologue_code_anchors import Pe
p=Pe(sys.argv[1]);assert hashlib.sha256(p.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10','Unsupported executable'
c=Cs(CS_ARCH_X86,CS_MODE_32);c.detail=True
lo,hi=0xa55f93,0xa5608d
stack=[];memory={};out={};nodes=[];reg=None
def node(kind,expression):
 name=('stage' if kind=='float' else 'step')+str(len(nodes));nodes.append((name,kind,expression));return name
def value(op):
 if op.type==X86_OP_REG:
  name=c.reg_name(op.reg);assert name.startswith('st');return stack[0 if name=='st(0)' else int(name[3:-1])]
 assert op.type==X86_OP_MEM
 base=c.reg_name(op.mem.base);offset=op.mem.disp
 if base=='eax':return 'double(axis['+str(offset//4)+'])'
 if base=='esp':return 'double('+memory[offset]+')' if offset in memory else ('double(turns)' if offset==0x20 else None)
 assert not op.mem.base and offset==0x124f2b8;return 'cutsceneTau'
for x in c.disasm(p.read(lo,hi-lo),lo):
 m=x.mnemonic;ops=x.operands
 if m=='fld':stack.insert(0,node('double',value(ops[0])))
 elif m in ['fsin','fcos']:stack[0]=node('double',('cameraAxisSin' if m=='fsin' else 'cameraAxisCos')+'('+stack[0]+')')
 elif m=='fxch':
  n=int(c.reg_name(ops[-1].reg)[3:-1]);stack[0],stack[n]=stack[n],stack[0]
 elif m=='fchs':stack[0]=node('double','-'+stack[0])
 elif m in ['fst','fstp']:
  if ops[0].type==X86_OP_MEM:
   name=node('float','float('+stack[0]+')');base=c.reg_name(ops[0].mem.base);offset=ops[0].mem.disp
   if base=='esp':memory[offset]=name
   elif base=='ecx':out[offset]=name
   else:raise AssertionError(x.op_str)
  else:assert c.reg_name(ops[0].reg)=='st(0)'
  if m=='fstp':stack.pop(0)
 elif m in ['fmul','fadd','fsub','fsubr']:
  a,b=stack[0],value(ops[0]);symbol={'fmul':'*','fadd':'+','fsub':'-','fsubr':'-'}[m]
  if m=='fsubr':a,b=b,a
  stack[0]=node('double',a+symbol+b)
 elif m in ['fmulp','faddp','fsubp']:
  n=int(c.reg_name(ops[0].reg)[3:-1]);symbol={'fmulp':'*','faddp':'+','fsubp':'-'}[m];stack[n]=node('double',stack[n]+symbol+stack[0]);stack.pop(0)
 elif m=='mov' and ops[0].type==X86_OP_MEM and c.reg_name(ops[0].mem.base)=='ecx':out[ops[0].mem.disp]='0.f'
 else:assert m in ['mov','xor'],(hex(x.address),m,x.op_str)
assert not stack
assert set(out)==set(range(0,48,4))
used=set(out.values());by={name:(kind,expr) for name,kind,expr in nodes}
def mark(name):
 if name not in by:return
 for dep in re.findall(r'(?:step|stage)\d+',by[name][1]):
  if dep not in used:used.add(dep);mark(dep)
for name in list(used):mark(name)
lines=['// Staged rotation equations from the fixed retail PC53 evaluation order.']
for name,kind,expr in nodes:
 if name in used:lines.append(' const '+kind+' '+name+'='+expr+';')
lines.append(' return {'+','.join(out[i] for i in range(0,48,4))+'};')
output='\n'.join(lines)+'\n'
path=Path('native/camera-axis-equations.inc')
if '--check' in sys.argv:assert path.read_text(encoding='utf-8')==output,'Generated axis matrix differs'
else:path.write_text(output,encoding='utf-8')
print('Verified' if '--check' in sys.argv else 'Generated',len(lines),'staged axis-matrix equations')
