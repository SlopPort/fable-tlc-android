"""Independent streaming BIGB audit; never writes or decodes retail payloads."""
import argparse
import json
import struct
from pathlib import Path


def audit(path):
    with path.open('rb') as f:
        size = f.seek(0, 2)
        def read_at(offset, length):
            if offset < 0 or length < 0 or offset + length > size or length > 32 * 1024 * 1024:
                raise ValueError('invalid metadata range')
            f.seek(offset)
            data = f.read(length)
            if len(data) != length:
                raise ValueError('truncated metadata')
            return data
        magic, version, footer, footer_size = struct.unpack('<4sIII', read_at(0, 16))
        if magic != b'BIGB' or version != 100 or footer < 16:
            raise ValueError('invalid BIGB v100 header')
        directory = read_at(footer, footer_size)
        class Cursor:
            def __init__(self, data): self.data, self.pos = data, 0
            def take(self, n):
                if n < 0 or n > len(self.data) - self.pos: raise ValueError('truncated field')
                result = self.data[self.pos:self.pos+n]; self.pos += n
                return result
            def u32(self): return struct.unpack('<I', self.take(4))[0]
            def lp(self):
                n = self.u32()
                if n > 65536: raise ValueError('oversized name')
                return self.take(n).rstrip(b'\0').decode('ascii', errors='replace')
            def name(self):
                end = self.data.find(b'\0', self.pos)
                if end < 0 or end-self.pos > 65536: raise ValueError('invalid bank name')
                return self.take(end-self.pos+1)[:-1].decode('ascii', errors='replace')
        d = Cursor(directory)
        count = d.u32()
        if count > 1024: raise ValueError('too many banks')
        banks, metadata_bytes, total = [], 16 + footer_size, 0
        for _ in range(count):
            name = d.name()
            ver, entries, offset, length, align = (d.u32() for _ in range(5))
            total += entries
            if total > 1000000 or offset < 16 or offset + length > footer or not align or align & (align-1):
                raise ValueError('invalid bank directory')
            c = Cursor(read_at(offset, length)); metadata_bytes += length
            stats = c.u32()
            if stats == 42: c.pos = 0
            else:
                if stats >= 1000: raise ValueError('invalid stats')
                tally = 0
                for _ in range(stats): c.u32(); tally += c.u32()
                if tally != entries: raise ValueError('stats mismatch')
            for _ in range(entries):
                marker, ident, kind, payload_size, payload, crc = (c.u32() for _ in range(6))
                if marker != 42 or payload + payload_size > size or (payload_size and (payload < 16 or payload + payload_size > footer)):
                    raise ValueError('invalid entry')
                c.lp(); c.u32(); deps = c.u32()
                if deps > 4096: raise ValueError('too many dependencies')
                for _ in range(deps): c.lp()
                c.take(c.u32())
            if c.pos != length: raise ValueError('TOC trailing bytes')
            banks.append({'name': name, 'version': ver, 'entries': entries})
        if d.pos != len(directory): raise ValueError('footer trailing bytes')
        return {'file': path.name, 'bytes': size, 'metadata_bytes_read': metadata_bytes, 'entries': total, 'banks': banks}

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path)
    args = parser.parse_args()
    paths = sorted(args.data.rglob('*.big'))
    if not paths: parser.error('no BIGB archives found')
    for path in paths:
        print(json.dumps(audit(path), ensure_ascii=True))
