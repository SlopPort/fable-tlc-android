"""ctx.py BYTES VA... : code of the containing function from BYTES before VA"""
import sys
from disfn import *
md=Cs(CS_ARCH_X86,CS_MODE_32);md.skipdata=True
for t in sys.argv[2:]:
    a=int(t,16);j=img.rfind(b'\xcc\xcc',0,a-base)+2+base;n=int(sys.argv[1]);print('== fn',hex(j),'ctx',t)
    for x,s,m,o in md.disasm_lite(img[j-base:a-base+60],j):
        if x>a-n: print(hex(x),m,o)
