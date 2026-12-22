import struct
import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad, blocks, parse_tng


def fixture():
    name=b'tiny.tng\0'
    footer=struct.pack('<3I',1,0,1)+struct.pack('<7I',42,1,0,4,32,0,len(name))+name+struct.pack('<3I',0,0,0)
    return struct.pack('<4s7I',b'BBBB',115,2,1,4,1,1,36)+bytes([1,2,3,4])+footer


class WorldInventoryTests(unittest.TestCase):
    def wad(self, data, read=False):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'fixture.wad';path.write_bytes(data);wad=Wad(path)
            return wad.read('TINY.TNG') if read else wad
    def test_read_and_case(self): self.assertEqual(self.wad(fixture(),True),bytes([1,2,3,4]))
    def test_truncation(self):
        for n in (0,31,len(fixture())-1):
            with self.subTest(n=n), self.assertRaises(ValueError): self.wad(fixture()[:n])
    def test_hostile_directory(self):
        for offset,value in ((16,3),(20,2),(28,0xffffffff),(44,2),(48,0),(64,35),(89,4097),(93,1)):
            data=bytearray(fixture());struct.pack_into('<I',data,offset,value)
            with self.subTest(offset=offset),self.assertRaises(ValueError):self.wad(data)
    def test_world_blocks(self):
        result=blocks('NewMap 1;\nLevelName "A.lev";\nEndMap;\n','Map')
        self.assertEqual(result[0]['fields']['LevelName'],['A.lev'])
        with self.assertRaises(ValueError):blocks('NewMap 1;\n','Map')
    def test_embedded_nul_filename(self):
        data=bytearray(fixture());data[77]=0
        with self.assertRaises(ValueError):self.wad(data)
    def test_tng_uid_and_physics(self):
        for physics in ('Standard','Navigator','Light'):
            text=f'Version 2;\nXXXSectionStart NULL;\nNewThing Thing;\nUID 18446744073709551615;\nDefinitionType "D";\nScriptName Bound;\nStartCTCPhysics{physics};\nPositionX 1.0;\nPositionY 2.0;\nPositionZ 3.0;\nEndCTCPhysics{physics};\nEndThing;\nXXXSectionEnd;'
            entity=parse_tng(text.encode())[0]
            self.assertEqual(entity['uid'],'18446744073709551615');self.assertEqual(entity['position'],[1,2,3])
            with self.assertRaises(ValueError):parse_tng(text.replace('EndThing;','').encode())


if __name__=='__main__':unittest.main()
