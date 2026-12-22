import struct
import unittest
import zlib
from tools.audit_engine_alpha import payload


def fixture(raw=None, suffix=b''):
    if raw is None:
        raw = struct.pack('<2H', 4, 7) + b'one' + b'two'
    packed = zlib.compress(raw) + suffix
    return (b'\0' + struct.pack('<III', 0, 0xa8e36c34, 2) + bytes(24)
            + struct.pack('<I5I', 2, 0, 0, 2, len(packed), len(packed)) + packed)


class DefinitionChunkChecks(unittest.TestCase):
    def test_both_payloads(self):
        self.assertEqual(payload(fixture(), 0)[0], b'one')
        self.assertEqual(payload(fixture(), 1)[0], b'two')

    def test_empty_payload(self):
        self.assertEqual(payload(fixture(struct.pack('<2H', 4, 4) + b'two'), 0)[0], b'')

    def test_truncations(self):
        source = fixture()
        for end in (0, 12, 16, 36, 40, 57, len(source)-1):
            with self.subTest(end=end), self.assertRaises(ValueError):
                payload(source[:end], 0)

    def test_index(self):
        for index in (-1, 2):
            with self.assertRaises(ValueError):
                payload(fixture(), index)

    def test_offsets(self):
        for offsets in ((0, 7), (4, 3), (4, 65535)):
            with self.subTest(offsets=offsets), self.assertRaises(ValueError):
                payload(fixture(struct.pack('<2H', *offsets) + b'onetwo'), 0)

    def test_zlib_stream_and_limit(self):
        for source in (fixture(suffix=b'junk'), fixture(bytes(65537))):
            with self.assertRaises(ValueError):
                payload(source, 0)

    def test_chunk_bounds_and_trailer(self):
        original = fixture()
        for at, value in ((37, 0), (41, 1), (49, 1), (57, 999)):
            source = bytearray(original)
            struct.pack_into('<I', source, at, value)
            with self.subTest(at=at), self.assertRaises(ValueError):
                payload(source, 0)


if __name__ == '__main__':
    unittest.main()
