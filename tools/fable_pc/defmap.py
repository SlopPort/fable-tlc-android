"""python defmap.py DEFNAME SERIALISER_VA : maps struct offsets -> values of a game.bin definition.
The serialiser (vtable slot 18 of the C*Def class) lists members in game.bin order."""
import sys, struct, json, pathlib
from capstone import *
import disfn
KIND={0x458f2b:'pair',0x466813:'mapf',0x431061:'f',0x43314a:'b',0x431102:'i',0x466a47:'veci',0x463ca6:'mapi',0x464cbf:'vecf'}
HT={int(k,16):v for k,v in json.load(open(pathlib.Path(__file__).resolve().parents[1]/'fable_field_hashes.json')).items()}
def members(va):
    md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=False; off=None; out=[]
    for x in md.disasm(disfn.img[va-disfn.base:va-disfn.base+6000],va):
        if x.mnemonic=='ret': break
        o=x.op_str
        if x.mnemonic in('lea','add'):
            v=o.split(',')[1].strip(' []'); off=int(v.split('+')[-1],16) if ('0x' in v.split('+')[-1] or v.split('+')[-1].strip().isdigit()) else 0
        if x.mnemonic=='call' and o.startswith('0x'): out.append((off,int(o,16)))
    return out
def parse(p,mem,start):
    q=start; R=[]; U=struct.unpack_from
    for off,fn in mem:
        k=KIND.get(fn)
        if q+4>len(p): break
        t=U('<I',p,q)[0]; q+=4
        if k is None: R.append((off,t,hex(fn),'??',p[q:q+40].hex())); return R,q
        if k in 'fi': v=U('<'+k,p,q)[0]; q+=4
        elif k=='b': v=p[q]; q+=1
        elif k=='pair': v=U('<ff',p,q); q+=8
        else:
            n=U('<I',p,q)[0]; q+=4; v=[]
            for _ in range(n):
                if k.startswith('map'): v.append(U('<I'+k[-1],p,q)); q+=8
                else: v.append(U('<'+k[-1],p,q)[0]); q+=4
        R.append((off,t,k,HT.get(t,''),v))
    return R,q
if __name__=='__main__':
    import defraw
    m=members(int(sys.argv[2],16)); p=defraw.raw(sys.argv[1]); st=int(sys.argv[3]) if len(sys.argv)>3 else 5
    r=parse(p,m,st); r,q=r if isinstance(r,tuple) else (r,0)
    for o,t,k,h,v in r: print(f'+{o or 0:#05x} {t:#010x} {k:5} {h:30} {v}')
    print('parsed',q,'of',len(p))
