"""Own synthetic definition containers for native policy tests; no game payloads."""
from pathlib import Path
import struct
import sys
import zlib

FIELDS = ('LODErrorTolerance','CharacterLODErrorTolerance','LODErrorFactor','SeaHeight',
          'LocalDetailBooleanAlphaDefaultAlphaRef','DefaultPrimitiveAlphaRef',
          'GamePrimitiveDefaultFadeStart','GamePrimitiveDefaultFadeRangeRatio',
          'LocalDetailDefaultFadeStart','LocalDetailDefaultFadeRangeRatio','TestStaticMesh',
          'TestAnimatedMesh','TestAnim','TestGraphic','FOV_2D','InvalidTextureStandin','InvalidThemeStandin')


def tag(name):
    return zlib.crc32(name.encode('ascii'), 0xffffffff) ^ 0xffffffff


def container(payload, trailing=b''):
    raw = struct.pack('<H', 2) + payload
    compressed = zlib.compress(raw) + trailing
    return (b'\0' + struct.pack('<III', 0, 0xa8e36c34, 1)
            + struct.pack('<III', 4, 4, 1)
            + struct.pack('<I5I', 2, 0, 0, 1, len(compressed), len(compressed)) + compressed)


def main():
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    entry = struct.pack('<I', tag('ENGINE')) + b'ENGINE\0'
    names = struct.pack('<5I', 0x7ab1e, 0xa8e36c34, 1, len(entry)+4, 0) + entry
    payload = bytes([1,0,1,0,0]) + b''.join(struct.pack('<II', tag(name), 64 if i==4 else 32 if i==5 else 0) for i,name in enumerate(FIELDS))
    (output/'policy-names.bin').write_bytes(names)
    bad = bytearray(names);bad[20] ^= 1
    (output/'policy-bad-names.bin').write_bytes(bad)
    (output/'policy-game.bin').write_bytes(container(payload))
    bad = bytearray(payload);bad[5] ^= 1
    (output/'policy-bad-tags.bin').write_bytes(container(bad))
    (output/'policy-bad-zlib.bin').write_bytes(container(payload, b'trailing'))
    bad = bytearray(payload);struct.pack_into('<I', bad, 49, 256)
    (output/'policy-bad-value.bin').write_bytes(container(bad))
    print('Generated own ENGINE containers: changed defaults and four invalid cases')


if __name__ == '__main__':
    main()
