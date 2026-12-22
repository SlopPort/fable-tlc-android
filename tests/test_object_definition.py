import struct
import unittest
from tools.object_definition import (parse_object, BASE_BOOLEANS, BASE_FIELDS,
                                     OBJECT_FIELDS, TAIL_BOOLEANS, FLOAT_FIELDS)
from tools.make_engine_policy_fixtures import tag


def own_object():
    raw = bytearray(b'\x01\x00\x01\x00\x00')
    raw += struct.pack('<III', tag('Components'), 0, 0)
    for name in BASE_BOOLEANS:
        raw += struct.pack('<IB', tag(name), name == 'IsDrawable')
    for name in BASE_FIELDS:
        raw += struct.pack('<I', tag(name))
        raw += struct.pack('<f' if name in FLOAT_FIELDS else '<I', 2 if name in FLOAT_FIELDS else 0xffffffff)
    raw += struct.pack('<IIIffB', tag('Graphic'), 5, 123, .25, 1.5, 1)
    for name in OBJECT_FIELDS:
        raw += struct.pack('<I', tag(name))
        raw += struct.pack('<f' if name in FLOAT_FIELDS else '<I', 3)
    for name in TAIL_BOOLEANS:
        raw += struct.pack('<IB', tag(name), 0)
    return raw


class ObjectDefinitionTests(unittest.TestCase):
    def test_fields_and_graphic(self):
        parsed = parse_object(own_object())
        self.assertEqual(parsed['Graphic'], {'type': 5, 'bank_index': 123,
            'anim_step': .25, 'render_size_x': 1.5, 'additive_alpha': True})
        self.assertTrue(parsed['IsDrawable'])
        self.assertEqual(parsed['DefaultScriptName'], 0xffffffff)
        self.assertEqual(parsed['DieOffTimer'], 3)

    def test_every_truncation_and_trailer_rejected(self):
        raw = own_object()
        for end in range(len(raw)):
            with self.subTest(end=end), self.assertRaises(ValueError):
                parse_object(raw[:end])
        with self.assertRaises(ValueError):
            parse_object(raw+b'\0')

    def test_bad_tags_booleans_and_nonfinite(self):
        raw = own_object()
        for name in BASE_BOOLEANS+BASE_FIELDS+['Graphic']+OBJECT_FIELDS+TAIL_BOOLEANS:
            bad = raw.copy()
            at = bad.index(struct.pack('<I', tag(name)))
            bad[at] ^= 1
            with self.subTest(name=name), self.assertRaises(ValueError):
                parse_object(bad)
        for name in BASE_BOOLEANS+TAIL_BOOLEANS:
            bad = raw.copy(); at = bad.index(struct.pack('<I', tag(name)))+4
            bad[at] = 2
            with self.assertRaises(ValueError):
                parse_object(bad)
        for name in FLOAT_FIELDS:
            bad = raw.copy(); at = bad.index(struct.pack('<I', tag(name)))+4
            bad[at:at+4] = struct.pack('<f', float('nan'))
            with self.assertRaises(ValueError):
                parse_object(bad)

    def test_counts_cannot_skip_into_later_fields(self):
        for at, value in [(3, 4097), (9, 4097)]:
            bad = own_object()
            fmt = '<H' if at == 3 else '<I'
            struct.pack_into(fmt, bad, at, value)
            with self.assertRaises(ValueError):
                parse_object(bad)
