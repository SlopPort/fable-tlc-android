"""Compare retail mip RGBA CRC32 with independent Pillow DDS/BGRA decoders.

Usage: python tests/verify_texture_oracle.py ../data/graphics/pc/frontend.big build/texture-checks.tsv
No decoded image or retail bytes are written by this tool.
"""
import io
import struct
import sys
import zlib
from pathlib import Path
from PIL import Image


def entries(path):
    with path.open('rb') as f:
        header=f.read(16)
        footer,size=struct.unpack_from('<II',header,8)
        f.seek(footer);directory=f.read(size)
        cursor=4
        for _ in range(struct.unpack_from('<I',directory)[0]):
            end=directory.index(b'\0',cursor);bank=directory[cursor:end];cursor=end+1
            version,count,offset,length,alignment=struct.unpack_from('<5I',directory,cursor);cursor+=20
            if not bank.startswith(b'GBANK_'):continue
            f.seek(offset);toc=f.read(length)
            stats=struct.unpack_from('<I',toc)[0];pos=0 if stats==42 else 4+stats*8
            for _ in range(count):
                marker,ident,kind,size,payload,crc=struct.unpack_from('<6I',toc,pos);pos+=24
                name_len=struct.unpack_from('<I',toc,pos)[0];pos+=4
                name=toc[pos:pos+name_len].rstrip(b'\0').decode('ascii');pos+=name_len+4
                deps=struct.unpack_from('<I',toc,pos)[0];pos+=4
                for _ in range(deps):
                    n=struct.unpack_from('<I',toc,pos)[0];pos+=4+n
                n=struct.unpack_from('<I',toc,pos)[0];pos+=4;info=toc[pos:pos+n];pos+=n
                yield name,payload,info


def block_size(w,h,fmt):
    return w*h*4 if fmt==1 else ((w+3)//4)*((h+3)//4)*(8 if fmt==31 else 16)


def decompress_fable(region, expected):
    # Independent LZO implementation is a local test-only dependency, never in APK.
    sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'build/lzo-oracle'))
    import lzokay
    assert expected >= 3 and len(region) >= 5
    pos, end, raw = 0, len(region)-3, bytearray()
    while pos < end:
        assert pos+2 <= end
        length = struct.unpack_from('<H', region, pos)[0]; pos += 2
        if length == 65535:
            assert pos+4 <= end
            length = struct.unpack_from('<I', region, pos)[0]; pos += 4
        remaining = expected-3-len(raw)
        assert remaining > 0
        if length == 0:
            assert pos+remaining <= end
            raw.extend(region[pos:pos+remaining]); pos += remaining
        else:
            assert pos+length <= end
            decoded = lzokay.decompress(region[pos:pos+length], remaining)
            assert 0 < len(decoded) <= remaining
            raw.extend(decoded); pos += length
    assert len(raw) == expected-3
    return bytes(raw) + region[-3:]


def verify(archive,checks,expected_count=390):
    reports={}
    for line in checks.read_text(encoding='utf-8-sig').splitlines():
        name,w,h,mip,crc=line.split('\t');reports[name]=(int(w),int(h),int(mip),int(crc,16))
    assert len(reports)==expected_count, f'Expected {expected_count} frontend images, got {len(reports)}'
    matched=0
    with archive.open('rb') as f:
        for name,offset,info in entries(archive):
            if name not in reports:continue
            w,h=struct.unpack_from('<HH',info);fmt=struct.unpack_from('<I',info,12)[0]
            compressed=struct.unpack_from('<I',info,24)[0];first=1 if compressed else 0
            actual_w,actual_h,mip,expected_crc=reports[name]
            assert mip>=0 and (actual_w,actual_h)==(max(1,w>>mip),max(1,h>>mip)),name
            if mip==0 and compressed:
                f.seek(offset);data=decompress_fable(f.read(compressed),block_size(w,h,fmt))
            else:
                assert mip>=first,name
                relative=compressed+sum(block_size(max(1,w>>i),max(1,h>>i),fmt) for i in range(first,mip))
                length=block_size(actual_w,actual_h,fmt);f.seek(offset+relative);data=f.read(length)
            length=len(data)
            if fmt==1:
                image=Image.frombytes('RGBA',(actual_w,actual_h),data,'raw','BGRA')
            else:
                fourcc=int.from_bytes(b'DXT1' if fmt==31 else b'DXT3','little')
                header=[124,0x81007,actual_h,actual_w,length,0,1]+[0]*11+[32,4,fourcc,0,0,0,0,0]+[0x1000,0,0,0,0]
                image=Image.open(io.BytesIO(b'DDS '+struct.pack('<31I',*header)+data)).convert('RGBA')
            checksum=zlib.crc32(image.tobytes())
            assert checksum==expected_crc, f'{name}: Pillow {checksum:08x} != tested decoder {expected_crc:08x}'
            matched+=1
    assert matched==len(reports)
    print(f'PASS: {matched} retail RGBA CRC32 checksums agree with independent Pillow decode')
    return matched


if __name__=='__main__':verify(Path(sys.argv[1]),Path(sys.argv[2]))
