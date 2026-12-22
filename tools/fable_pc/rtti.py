"""RTTI and string xref helper for Fable.exe (image base 0x400000).
  python rtti.py class <substr>...   -> class name, vtable VA, first methods
  python rtti.py str <string>...     -> string VA and code/data locations that reference it
"""
import sys, struct, re, os, pefile
EXE = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', 'Fable.exe'))
pe = pefile.PE(EXE, fast_load=True); base = pe.OPTIONAL_HEADER.ImageBase; img = pe.get_memory_mapped_image()
def refs(va):
    p = struct.pack('<I', va); out = []; i = img.find(p)
    while i >= 0: out.append(base + i); i = img.find(p, i + 1)
    return out
def d(va): return struct.unpack_from('<I', img, va - base)[0]
if sys.argv[1] == 'class':
    for m in re.finditer(rb'\.\?AV[^\0]+', img):
        n = m.group().decode('latin1')
        if not any(a.lower() in n.lower() for a in sys.argv[2:]): continue
        td = base + m.start() - 8; vts = []
        for r in refs(td):
            col = r - 12
            if col < base or d(col) != 0: continue
            for q in refs(col): vts.append((d(col + 4), q + 4))
        print(n, [(o, hex(v), [hex(d(v + 4 * k)) for k in range(8)]) for o, v in vts])
else:
    for a in sys.argv[2:]:
        i = img.find(b'\0' + a.encode() + b'\0'); va = base + i + 1
        print(a, hex(va) if i >= 0 else None, [hex(x) for x in refs(va)][:20] if i >= 0 else '')
