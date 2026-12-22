import struct,capstone
d=open('../Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];opt=struct.unpack_from('<H',d,pe+20)[0];base=struct.unpack_from('<I',d,pe+52)[0]
secs=[struct.unpack_from('<4I',d,pe+24+opt+40*i+8) for i in range(n)]
f2v=lambda f:next(base+va+f-ra for vs,va,rs,ra in secs if ra<=f<ra+rs)
v2f=lambda v:next(v-base-va+ra for vs,va,rs,ra in secs if base+va<=v<base+va+rs)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
r=d.index(bytes.fromhex('68041c3001'))
s=r-0x120
for ins in md.disasm(d[s:s+0x200],f2v(s)):
    if 'push 0x13' in ins.op_str or 'lea' in ins.mnemonic or ins.mnemonic=='push' and '0x13' in ins.op_str or True:
        t=''
        if ins.mnemonic=='push' and ins.op_str.startswith('0x'):
            try:f=v2f(int(ins.op_str,16));t=d[f:d.index(b'\0',f)][:40]
            except Exception:pass
        print(hex(ins.address),ins.mnemonic,ins.op_str,t)
