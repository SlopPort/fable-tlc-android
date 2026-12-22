"""Bounded read-only LEV section inventory. Does not decode terrain or nav nodes."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
from world_inventory import Wad, blocks

MAX_LEVEL=8*1024*1024
def inspect_level(data):
    if not 47<=len(data)<=MAX_LEVEL:raise ValueError('LEV size outside limits')
    def need(offset,size):
        if offset<0 or size<0 or offset>len(data) or size>len(data)-offset:raise ValueError('LEV range outside file')
    def u32(offset):need(offset,4);return struct.unpack_from('<I',data,offset)[0]
    spans=[]
    def span(kind,offset,length):need(offset,length);spans.append({'kind':kind,'offset':offset,'length':length})
    if u32(0)!=25 or struct.unpack_from('<H',data,4)[0]!=6404:raise ValueError('Unsupported LEV header')
    if data[26]!=8 or data[29] not in (8,9):raise ValueError('Unsupported LEV map version')
    width,height=struct.unpack_from('<ii',data,38)
    if not 0<=width<=4096 or not 0<=height<=4096:raise ValueError('LEV dimension outside limits')
    obs,nav=u32(13),u32(21)
    span('header',0,25);span('map_header',25,22);span('ground_theme_table',47,33792)
    pos=47+33792
    if u32(pos)!=3:raise ValueError('Unsupported LEV cell version')
    themes=u32(pos+4)
    if not 1<=themes<=1024:raise ValueError('LEV theme count outside limits')
    span('cell_metadata',pos,8);pos+=8;span('palette_opaque',pos,33792);pos+=33792
    if data[29]==9:span('subversion_extra_opaque',pos,4);pos+=4
    def string(offset):
        length=u32(offset)
        if not 1<=length<=4096:raise ValueError('LEV name length outside limits')
        need(offset+4,length);raw=data[offset+4:offset+4+length]
        if any(c<32 or c>126 for c in raw):raise ValueError('Invalid LEV name')
        return raw.decode('ascii'),offset+4+length
    start=pos
    for _ in range(themes-1):_,pos=string(pos)
    span('sound_theme_names',start,pos-start)
    cells=(width+1)*(height+1);span('cell_grid',pos,cells*21);pos+=cells*21
    if not pos<=obs or not obs+4<=nav<=len(data)-8:raise ValueError('Invalid LEV obstacle/navigation offsets')
    span('post_grid_opaque',pos,obs-pos)
    if u32(obs)!=nav-obs:raise ValueError('LEV obstacle length disagrees with navigation offset')
    span('obstacle_opaque',obs,nav-obs)
    directory_end,count=u32(nav),u32(nav+4)
    if count>256 or not nav+8<=directory_end<=len(data):raise ValueError('Invalid LEV navigation directory')
    pos=nav+8;entries=[];names=set()
    for _ in range(count):
        name,pos=string(pos);offset=u32(pos);pos+=4
        if name in names:raise ValueError('Duplicate LEV nav section')
        names.add(name);entries.append((name,offset))
    if pos!=directory_end:raise ValueError('LEV nav directory endpoint mismatch')
    span('navigation_directory',nav,directory_end-nav);pos=directory_end;sections=[]
    for i,(name,offset) in enumerate(entries):
        end=entries[i+1][1] if i+1<count else len(data)
        if offset!=pos or end<offset+12 or end>len(data):raise ValueError('Invalid LEV nav section range')
        if u32(offset)!=end or u32(offset+4)!=8 or u32(end-4)!=0xacbdef12:raise ValueError('LEV nav block framing mismatch')
        sections.append({'name':name,'offset':offset,'length':end-offset,'version':8});span('navigation_payload',offset,end-offset);pos=end
    if pos!=len(data):raise ValueError('Unaccounted LEV trailing bytes')
    return {'schema':1,'bytes':len(data),'uid':str(struct.unpack_from('<Q',data,30)[0]),'width':width,'height':height,'map_header_tag':data[25],'sub_version':data[29],'theme_count':themes,'cell_count':cells,'spans':spans,'navigation':sections}

def main():
    p=argparse.ArgumentParser();p.add_argument('data',type=Path);p.add_argument('output',type=Path);args=p.parse_args()
    world=(args.data/'Levels/FinalAlbion.wld').read_text(encoding='ascii');region=next(r for r in blocks(world,'Region') if r['fields'].get('RegionName')==['StartOakVale'])
    wad=Wad(args.data/'Levels/FinalAlbion.wad');maps=[]
    for level in region['fields']['ContainsMap']:
        name='Data/Levels/'+level;data=wad.read(name);report=inspect_level(data)
        maps.append({'name':name,'sha256':hashlib.sha256(data).hexdigest(),'expected':report,'span_sha256':[hashlib.sha256(data[s['offset']:s['offset']+s['length']]).hexdigest() for s in report['spans']]})
    args.output.parent.mkdir(parents=True,exist_ok=True);args.output.write_text(json.dumps({'schema':1,'scope':'LEV framing and ranges, opaque cell/obstacle/nav payloads','maps':maps},indent=2)+'\n',encoding='utf-8')
    print('Generated LEV manifest: three prologue maps, no game payloads')
if __name__=='__main__':main()
