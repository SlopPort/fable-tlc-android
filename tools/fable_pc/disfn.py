"""python disfn.py starts <va>...   nearest preceding call target (function start) of each address
python disfn.py callers <va>...  direct call sites of a function
python disfn.py dis <start> <end> disassembly"""
import sys, struct, os, pefile
from capstone import *
EXE = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'Fable.exe'))
pe = pefile.PE(EXE, fast_load=True); base = pe.OPTIONAL_HEADER.ImageBase; img = pe.get_memory_mapped_image()
t = [s for s in pe.sections if s.Name.startswith(b'.text')][0]; lo, hi = base + t.VirtualAddress, base + t.VirtualAddress + t.Misc_VirtualSize
def calls():
    c = {}; i = img.find(b'\xe8', lo - base)
    while 0 <= i < hi - base - 5:
        d = base + i + 5 + struct.unpack_from('<i', img, i + 1)[0]
        if lo <= d < hi: c.setdefault(d, []).append(base + i)
        i = img.find(b'\xe8', i + 1)
    return c
if __name__ == '__main__':
    a = [int(x, 16) for x in sys.argv[2:]]
    if sys.argv[1] == 'dis':
        md = Cs(CS_ARCH_X86, CS_MODE_32); md.skipdata = True
        for x in md.disasm(img[a[0] - base:a[1] - base], a[0]): print(hex(x.address), x.mnemonic, x.op_str)
    else:
        c = calls()
        if sys.argv[1] == 'callers':
            for v in a: print(hex(v), [hex(x) for x in c.get(v, [])])
        else:
            ks = sorted(k for k in c)
            import bisect
            for v in a:
                i = bisect.bisect_right(ks, v); print(hex(v), [(hex(k), len(c[k])) for k in ks[max(0, i - 3):i]])
