"""Authored surface-provider snapshots; contains no retail terrain or code."""
import math
from pathlib import Path
import random
import struct
import sys

def bits(x):
    return struct.unpack('<I', struct.pack('<f', x))[0]

def wide(x):
    return struct.unpack('<Q', struct.pack('<d', x))[0]

def main():
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    rng = random.Random(110)
    rows = []
    modes = [0, 1, 255, 256, 65536, 257, 0xffffffff]
    for i in range(4096):
        base = rng.uniform(-20, 20)
        extra = base + rng.uniform(-8, 8)
        if i % 16 == 0:
            base = float('nan')
        elif i % 16 == 1:
            extra = float('nan')
        elif i % 16 == 2:
            base = 1 + 2**-25
            extra = 1 + 2**-26
        elif i % 16 == 3:
            base = extra = 1
        zbase = base if math.isfinite(base) else 0
        a = [rng.uniform(-20, 20), rng.uniform(-20, 20), zbase + rng.uniform(-3, 3)]
        b = [a[0] + rng.uniform(-4, 4), a[1] + rng.uniform(-4, 4), zbase + rng.uniform(-3, 3)]
        if i % 8 == 0:
            a[2], b[2] = zbase + 2, zbase - 2
        elif i % 8 == 1:
            a[2] = zbase - 1
        elif i % 8 == 2:
            a[2] = zbase
        elif i % 8 == 3:
            b = a[:]
        elif i % 8 == 4:
            b = [a[0]+.00001, a[1], a[2]]
        values = a + b + [101, 102, 103, 104, 105, 106]
        rows.append(' '.join(map(str, [modes[i % len(modes)], (i // 7) % 5, wide(base), wide(extra)] + [bits(x) for x in values])))
    (output / 'oracle-inputs.tsv').write_text('\n'.join(rows)+'\n', encoding='utf-8')

if __name__ == '__main__':
    main()
