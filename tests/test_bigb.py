import struct
import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from audit_bigb import audit


def fixture():
    # One bank, one empty payload, no source dependencies or Info.
    entry = struct.pack('<7I', 42, 7, 0, 0, 16, 0, 4) + b'GUI\0' + struct.pack('<3I', 0, 0, 0)
    toc = struct.pack('<3I', 1, 0, 1) + entry
    footer = 16 + len(toc)
    directory = struct.pack('<I', 1) + b'GBANK_TEST\0' + struct.pack('<5I', 122, 1, 16, len(toc), 1)
    return struct.pack('<4sIII', b'BIGB', 100, footer, len(directory)) + toc + directory


class BigbAuditTests(unittest.TestCase):
    def check_data(self, data):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'fixture.big'
            path.write_bytes(data)
            return audit(path)

    def test_small_archive(self):
        result = self.check_data(fixture())
        self.assertEqual(result['entries'], 1)
        self.assertEqual(result['banks'][0]['name'], 'GBANK_TEST')

    def test_truncation(self):
        for n in (0, 15, 20, len(fixture())-1):
            with self.subTest(length=n), self.assertRaises(ValueError):
                self.check_data(fixture()[:n])

    def test_wrong_magic(self):
        with self.assertRaises(ValueError): self.check_data(b'NOPE' + fixture()[4:])

    def test_outside_footer(self):
        data = bytearray(fixture()); struct.pack_into('<I', data, 8, 0xffffffff)
        with self.assertRaises(ValueError): self.check_data(data)

    def test_entry_outside_file(self):
        data = bytearray(fixture()); struct.pack_into('<I', data, 16+12+12, 0xffffffff)
        with self.assertRaises(ValueError): self.check_data(data)

    def test_stats_mismatch(self):
        data = bytearray(fixture()); struct.pack_into('<I', data, 24, 2)
        with self.assertRaises(ValueError): self.check_data(data)

if __name__ == '__main__': unittest.main()
