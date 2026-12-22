import struct
import unittest
from level_inventory import inspect_level

def fixture(sub=9,names=('NULL',)):
    prefix=bytearray(struct.pack('<IH3s4I',25,6404,b'\0'*3,0,0,0,0))
    prefix+=struct.pack('<BB3sQiiB',34,8,bytes([1,0,sub]),2**64-1,1,1,1)
    prefix+=bytes(33792)+struct.pack('<II',3,2)+bytes(33792)
    if sub==9:prefix+=bytes(4)
    prefix+=struct.pack('<I',4)+b'TEST'+bytes(84)
    obs=len(prefix);prefix+=struct.pack('<I',4);nav=len(prefix)
    end=nav+8+sum(8+len(n) for n in names);directory=bytearray(struct.pack('<II',end,len(names)))
    for i,name in enumerate(names):directory+=struct.pack('<I',len(name))+name.encode()+struct.pack('<I',end+12*i)
    prefix+=directory
    for i in range(len(names)):prefix+=struct.pack('<III',end+12*(i+1),8,0xacbdef12)
    struct.pack_into('<I',prefix,13,obs);struct.pack_into('<I',prefix,21,nav)
    return bytes(prefix)

class LevelTests(unittest.TestCase):
    def test_versions_and_coverage(self):
        for sub in (8,9):
            for names in ((),('NULL',),('NULL','Q_TEST')):
                with self.subTest(sub=sub,names=names):
                    data=fixture(sub,names);r=inspect_level(data)
                    self.assertEqual(r['uid'],str(2**64-1));self.assertEqual(r['cell_count'],4)
                    self.assertEqual([s['name'] for s in r['navigation']],list(names))
                    at=0
                    for s in r['spans']:self.assertEqual(s['offset'],at);at+=s['length']
                    self.assertEqual(at,len(data))
    def test_truncation_at_every_span(self):
        data=fixture();r=inspect_level(data)
        for length in {0,46,len(data)-1}|{s['offset'] for s in r['spans']}|{s['offset']+s['length']-1 for s in r['spans'] if s['length']}:
            with self.subTest(length=length),self.assertRaises(ValueError):inspect_level(data[:length])
    def test_bad_fields(self):
        data=fixture();r=inspect_level(data);spans={s['kind']:s for s in r['spans']};obs=spans['obstacle_opaque']['offset'];nav=spans['navigation_directory']['offset'];payload=r['navigation'][0]['offset']
        edits=[(0,24),(13,0),(21,0xffffffff),(38,0xffffffff),(42,4097),(33839,4),(33843,1025),(spans['sound_theme_names']['offset'],4097),(obs,5),(nav,nav+8),(nav+4,257),(nav+16,payload+1),(payload,len(data)-1),(payload+4,9),(len(data)-4,0)]
        for offset,value in edits:
            broken=bytearray(data);struct.pack_into('<I',broken,offset,value)
            with self.subTest(offset=offset),self.assertRaises(ValueError):inspect_level(broken)
        for offset,value in ((4,0),(26,9),(29,7),(spans['sound_theme_names']['offset']+4,0)):
            broken=bytearray(data);broken[offset]=value
            with self.subTest(offset=offset),self.assertRaises(ValueError):inspect_level(broken)
    def test_duplicate_nav_names_and_trailing(self):
        with self.assertRaises(ValueError):inspect_level(fixture(names=('NULL','NULL')))
        with self.assertRaises(ValueError):inspect_level(fixture(names=())+b'x')
        with self.assertRaises(ValueError):inspect_level(bytes(8*1024*1024+1))

if __name__=='__main__':unittest.main()
