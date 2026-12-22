"""Generate original, non-retail LZO vectors with test-only lzokay 2.1.0."""
import random
import struct
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'build/lzo-oracle'))
import lzokay


def main():
    output = Path(sys.argv[1])
    rng = random.Random(0x1a02026)
    vectors = []
    for length in (1, 2, 3, 4, 5, 16, 32, 255, 256, 511, 2048, 2049, 4096, 16384, 16385, 32768, 65536):
        seed = bytes(rng.randrange(256) for _ in range(length))
        far = seed[:min(length, 17000)]
        for raw in (bytes(length), seed, (b'ABCDEF'*((length+5)//6))[:length],
                    (far*5)[:length], (b'A'*(length//2)+seed)[:length]):
            stream = lzokay.compress(raw)
            assert lzokay.decompress(stream, len(raw)) == raw
            vectors.append((raw, stream))
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open('wb') as f:
        f.write(b'LZOV' + struct.pack('>I', len(vectors)))
        for raw, stream in vectors:
            f.write(struct.pack('>II', len(raw), len(stream)))
            f.write(stream); f.write(raw)
    print(f'Generated {len(vectors)} independent synthetic LZO vectors')


if __name__ == '__main__':
    main()
