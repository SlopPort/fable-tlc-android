"""Runs the game's own animation code from Fable.exe in an emulator (unicorn) and compares it with the port's native/anim.hpp.
python tools/fable_pc/emu_anim.py    (needs unicorn and build/samplevec.exe; nothing of the game is started or changed)
0xa0db60 fills the game's acos/sin tables, 0xa4c1f0 samples one track between two keys, 0xa88b60 multiplies rotations, 0xa52650 turns seconds into key + fraction."""
import os,random,struct,subprocess,math
from pathlib import Path
from unicorn import *
from unicorn.x86_const import *
root=Path(__file__).resolve().parents[2];exe=(root.parent/'Fable.exe').read_bytes()
pe=struct.unpack_from('<I',exe,0x3c)[0];ns,osz=struct.unpack_from('<H',exe,pe+6)[0],struct.unpack_from('<H',exe,pe+20)[0]
base,size=struct.unpack_from('<I',exe,pe+52)[0],struct.unpack_from('<I',exe,pe+80)[0]
u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(base,(size+0xfff)&~0xfff)
for i in range(ns):
    v,rs,ro=struct.unpack_from('<3I',exe,pe+24+osz+40*i+12);u.mem_write(base+v,exe[ro:ro+rs])
u.reg_write(UC_X86_REG_CR0,(u.reg_read(UC_X86_REG_CR0)&~4)|2);u.reg_write(UC_X86_REG_CR4,u.reg_read(UC_X86_REG_CR4)|0x600) # SSE on
A=0x70000000;u.mem_map(A,0x100000);ST=A+0x80000;RET=A+0xff000
def call(f,args,ecx=0):
    sp=ST-4*len(args)-4;u.mem_write(sp,struct.pack(f'<{len(args)+1}I',RET,*args));u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_ECX,ecx)
    u.reg_write(UC_X86_REG_FPCW,0x27f);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff);
    try:u.emu_start(f,RET,count=9000000)
    except UcError as e:raise SystemExit(f'{e} at {u.reg_read(UC_X86_REG_EIP):#x}: {bytes(u.mem_read(u.reg_read(UC_X86_REG_EIP),16)).hex()}')
    assert u.reg_read(UC_X86_REG_EIP)==RET,hex(u.reg_read(UC_X86_REG_EIP))
fl=lambda *x:struct.pack(f'<{len(x)}f',*x);bits=lambda x:struct.unpack('<I',fl(x))[0];rd=lambda a,n:struct.unpack(f'<{n}f',bytes(u.mem_read(a,4*n)))
# _CIacos / _CIasin come from the C runtime DLL, which is not loaded here: the same in x87 code
half=bytes.fromhex('d9c0d8c8d9e8dee1d9fa') # st0 = sqrt(1-x*x), st1 = x
u.mem_write(0xbfeba2,half+bytes.fromhex('d9c9d9f3c3'));u.mem_write(0xbfedc4,half+bytes.fromhex('d9f3c3'))
call(0xa0db60,[]);print('tables filled by the original code: acos',rd(0x13cb530,3),'sin',rd(0x13cd550,3))
R=random.Random(337);T,K,P,O=A+0x1000,A+0x2000,A+0x3000,A+0x4000;cases=[];orig=[]
def rq():
    q=[R.gauss(0,1) for _ in range(4)];n=math.sqrt(sum(x*x for x in q));return [x/n for x in q]
for i in range(6000):
    a=rq();b=rq() if i%3==0 else [x+R.gauss(0,.15) for x in a];n=math.sqrt(sum(x*x for x in b));b=[x/n for x in b]
    if i%5==0:b=[-x for x in b]
    p=[R.randint(-30000,30000) for _ in range(6)];s=0.01;k=R.random()
    u.mem_write(K,fl(*a,*b));u.mem_write(P,struct.pack('<6h',*p));t=bytearray(64)
    struct.pack_into('<H',t,8,2);t[0xb]=2|(2<<2);struct.pack_into('<f',t,0xc,s);struct.pack_into('<I',t,0x14,K);struct.pack_into('<I',t,0x20,P);u.mem_write(T,bytes(t))
    call(0xa4c1f0,[O,0,bits(k)],T);o=rd(O,8);orig.append(o)
    cases.append(' '.join('%.9g'%x for x in [*struct.unpack('<8f',fl(*a,*b)),*[x*s for x in p],struct.unpack('<f',fl(k))[0]]))
out=subprocess.run([str(root/'build/samplevec.exe')],input='\n'.join(cases),capture_output=True,text=True,check=True).stdout.split('\n')
wr=wp=0;
for o,l in zip(orig,out):
    m=[float(x) for x in l.split()];d=abs(sum(x*y for x,y in zip(o[:4],m[:4])))/math.sqrt(sum(x*x for x in o[:4])*sum(x*x for x in m[:4]))
    wr=max(wr,2*math.degrees(math.acos(min(1,d))));wp=max(wp,max(abs(x-y) for x,y in zip(o[4:7],m[4:7])))
print(f'sampling 0xa4c1f0: {len(orig)} cases, worst rotation difference {wr:.4f} deg, worst position difference {wp:.6f} of 300 cm')
assert wr<0.3 and wp<0.001
# track with no keys
t=bytearray(64);struct.pack_into('<H',t,8,2);u.mem_write(T,bytes(t));call(0xa4c1f0,[O,0,bits(.5)],T);print('track without keys ->',rd(O,8));assert rd(O,8)==(0,0,0,1,0,0,0,0)
w=0
for i in range(500):
    a,b=rq(),rq();u.mem_write(K,fl(*a,*b));call(0xa88b60,[O,K+16],K);o=rd(O,4)
    h=[a[3]*b[0]+a[0]*b[3]+a[1]*b[2]-a[2]*b[1],a[3]*b[1]-a[0]*b[2]+a[1]*b[3]+a[2]*b[0],a[3]*b[2]+a[0]*b[1]-a[1]*b[0]+a[2]*b[3],a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2]];w=max(w,max(abs(x-y) for x,y in zip(o,h)))
print(f'product 0xa88b60 = pose (x) change: 500 cases, worst {w:.2g}');assert w<1e-5
bad=0
for i in range(2000):
    sec,fps,n=R.random()*20,R.choice([10.,15.,20.,30.]),R.randint(2,60)
    u.mem_write(T+0x50,fl(fps)+struct.pack('<I',n));call(0xa52650,[bits(sec),O,O+4],T);k=struct.unpack('<I',bytes(u.mem_read(O,4)))[0];f=rd(O+4,1)[0]
    e=math.fmod(struct.unpack('<f',fl(sec))[0]*fps,n);d=abs(k+f-e);bad+=min(d,n-d)>2e-4 or k>=n
print(f'time 0xa52650 (key wraps at the number of keys): 2000 cases, {bad} different');assert bad==0
# bow curve 0x789ce0 without the hero component: level weight 1
D=A+0x5000;w=0
for i in range(200):
    t=R.random()*4
    # the only runtime call is tanh: give it as a constant (fstp st0; fld [const]; ret)
    u.mem_write(A+0x6000,struct.pack('<d',math.tanh(0.7*t)));u.mem_write(0xbfece2,bytes.fromhex('ddd8dd05')+struct.pack('<I',A+0x6000)+b'\xc3')
    u.mem_write(D,bytes(0x100));u.mem_write(D+4,struct.pack('<I',5));u.mem_write(D+0x84,fl(1,0,.7,2,.05,1));u.mem_write(T,bytes(0x100))
    call(0x789ce0,[D,bits(t)],T);
    u.mem_write(A+0x7000,bytes.fromhex('d91d')+struct.pack('<I',O)+b'\xc3');u.reg_write(UC_X86_REG_ESP,ST-4);u.mem_write(ST-4,struct.pack('<I',RET));u.emu_start(A+0x7000,RET);val=rd(O,1)[0] # fstp [O]
    w=max(w,abs(val-(1+1*1)*(2*math.tanh(.7*t)+(.05*t)**2)))
print(f'bow curve 0x789ce0: 200 cases, worst {w:.2g}');assert w<1e-4
print('PASS')
