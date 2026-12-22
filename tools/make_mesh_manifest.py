"""MBANK LOD0 reference from pinned independent readers; no retail payloads in assets."""
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Cursor

def entries(path):
    with path.open('rb') as f:
        magic,version,footer,length=struct.unpack('<4sIII',f.read(16))
        if (magic,version)!=(b'BIGB',100):raise ValueError('Expected BIGB')
        f.seek(footer);d=Cursor(f.read(length))
        for _ in range(d.u32()):
            end=d.data.index(0,d.pos);bank=d.take(end-d.pos).decode();d.take(1);_,count,offset,size,_=(d.u32() for _ in range(5));f.seek(offset);c=Cursor(f.read(size));stats=c.u32()
            if stats==42:c.pos=0
            else:c.take(stats*8)
            for _ in range(count):
                marker,ident,kind,length,offset,_=(c.u32() for _ in range(6))
                if marker!=42:raise ValueError('Invalid mesh marker')
                name=c.lp();c.u32()
                for _ in range(c.u32()):c.lp()
                info=c.take(c.u32())
                yield {'name':name,'id':ident,'kind':kind,'offset':offset,'bytes':length,'info':info,'bank':bank}

def fixture(tangents=False):
    b=bytearray(b'TEST_STATIC\0\0');b+=struct.pack('<10f',50,50,0,71,0,0,0,100,100,0)+bytes(10)
    b+=struct.pack('<4iBHH',1,1,0,0,0,1,0)+struct.pack('<12f',1,0,0,0,1,0,0,0,1,0,0,0)
    feature_offset=len(b)+4+5+20;b+=struct.pack('<i',0)+b'TEST\0'+bytes(7*4+5)
    material=len(b);b+=struct.pack('<ii5f8I',0,0,50,50,0,71,0.1,1,0,3,1,3,2 if tangents else 0,1,0)
    draw=len(b);b+=struct.pack('<IIBBBi',1,0,0,0,0,0)+struct.pack('<8fII',1,1,1,1,0,0,0,0,48 if tangents else 32,0)
    vb=len(b)+2;b+=bytes(2)
    for xyz,tangent in zip([(0,0,0),(100,0,0),(0,100,0)],[(1,0,0,-1),(0,1,0,1),(-1,0,0,-1)]):
        b+=struct.pack('<8f',*xyz,0,0,1,0,0)
        if tangents:b+=struct.pack('<4f',*tangent)
    ib=len(b)+2;b+=bytes(2)+struct.pack('<3H',0,2,1)+bytes(4)
    return bytes(b),{'vertex_offset':vb,'index_offset':ib,'primitive_offset':material,'draw_offset':draw,'material_features_offset':feature_offset}

def main():
    root=Path(__file__).resolve().parents[1];data=Path(sys.argv[1]);output=Path(sys.argv[2]);folder=root/'build/mesh';folder.mkdir(parents=True,exist_ok=True);upstream=root/'upstream/FableDecomp'
    commit=subprocess.check_output(['git','-C',str(upstream),'rev-parse','HEAD'],text=True).strip()
    if commit!='3a03a83e406951c6c3d87b0ba03946b02676ad71':raise ValueError('Unexpected mesh reference revision')
    hashes={}
    for name,path in [('reference_core.py','tools/blender_addon/io_scene_fable/fable_core.py')]+[(n,'tools/'+n) for n in ['parse_bigb.py','parse_mesh.py','parse_texture.py','lionhead_lz.py']]:
        source=subprocess.check_output(['git','-C',str(upstream),'show','HEAD:'+path]);(folder/name).write_bytes(source);hashes[path]=hashlib.sha256(source).hexdigest()
    spec=importlib.util.spec_from_file_location('static_mesh_reference',folder/'reference_core.py');ref=importlib.util.module_from_spec(spec);sys.modules[spec.name]=ref;spec.loader.exec_module(ref);ref._load_readers(str(folder))
    wanted={'MESH_OBJECT_STATUE_BEAR','MESH_OLD_VILLAGE_SIGN','MESH_OBJECT_PLATE','MESH_TG_REDCOIN_01','MESH_TG_COIN_GOLD_01','MESH_OBJECT_OAKVALE_FENCE_01','MESH_OBJECT_SHOP_SIGN_TAVERN'};maps=[];normal_words=[];normal_spans=[];tangent_records=[];tangent_spans=[];archive=data/'graphics/graphics.big'
    with archive.open('rb') as f:
        for entry in entries(archive):
            if entry['name'] not in wanted:continue
            lod=struct.unpack_from('<I',entry['info'],48)[0];f.seek(entry['offset']);raw=f.read(lod);name,prims,bones=ref._parse_mesh_primitives(raw,entry['kind']);vertices=[];indices=[];loop_uv=[];triangle_materials=[];normal_start=len(normal_words);tangent_start=len(tangent_records)
            for p in prims:
                if not p['init']&4 or p['stride']!=(20 if p['init']&2 else 12):raise ValueError('Expected selected packed normal profile')
                normal_words.extend(struct.unpack_from('<I',p['vb'],vertex*p['stride']+4)[0] for vertex in range(p['vc']))
                if p['init']&2:tangent_records.extend(p['vb'][vertex*p['stride']+12:vertex*p['stride']+20] for vertex in range(p['vc']))
                v,faces,uv=ref._prim_geometry(p,entry['kind']);base=len(vertices);vertices.extend(v);indices.extend(base+i for tri in faces for i in tri);loop_uv.extend((u,1-vv) for u,vv in uv)
                for block in p['sblocks']:
                    single=dict(p);single['sblocks']=[block];single['ablocks']=[];_,block_faces,_=ref._prim_geometry(single,entry['kind']);triangle_materials.extend([block[3]]*len(block_faces))
            packed=struct.pack('<'+'f'*(len(vertices)*3),*(x for v in vertices for x in v));ib=struct.pack('<'+'I'*len(indices),*indices)
            maps.append({'name':name,'id':entry['id'],'kind':entry['kind'],'lod0_bytes':lod,'lod0_sha256':hashlib.sha256(raw).hexdigest(),'positions_f32_sha256':hashlib.sha256(packed).hexdigest(),'indices_u32_sha256':hashlib.sha256(ib).hexdigest(),'loop_uv_f32_sha256':hashlib.sha256(struct.pack('<'+'f'*(len(loop_uv)*2),*(v for pair in loop_uv for v in pair))).hexdigest(),'triangle_materials_u32_sha256':hashlib.sha256(struct.pack('<'+'I'*len(triangle_materials),*triangle_materials)).hexdigest(),'vertices':len(vertices),'triangles':len(indices)//3,'primitives':len(prims),'descriptor_bounds':list(struct.unpack_from('<6f',entry['info'],20)),'bounds':list(struct.unpack_from('<6f',raw,raw.index(0)+2+16)),'computed_bounds':[struct.unpack('<f',struct.pack('<f',fn(v[k] for v in vertices)))[0] for fn in (min,max) for k in range(3)]})
            normal_spans.append((normal_start,len(normal_words)));tangent_spans.append((tangent_start,len(tangent_records)))
    if len(maps)!=7:raise ValueError('Missing selected static meshes')
    oracle=root/'build/normal-oracle';oracle.mkdir(parents=True,exist_ok=True)
    packed_path=oracle/'mesh-packed.bin';float_path=oracle/'mesh-normals.bin';packed_path.write_bytes(struct.pack('<'+'I'*len(normal_words),*normal_words))
    subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-normal-oracle.ps1'),'-PackedInput',str(packed_path),'-FloatOutput',str(float_path)],check=True,timeout=120)
    converted=float_path.read_bytes()
    if len(converted)!=len(normal_words)*12:raise ValueError('Original normal oracle output size differs')
    for item,(start,end) in zip(maps,normal_spans):item['normals_f32_sha256']=hashlib.sha256(converted[start*12:end*12]).hexdigest()
    tangent_input=oracle/'tangent-short4.bin';tangent_output=oracle/'tangent-float4.bin'
    own=[struct.pack('<4h',i-32768,32767-i,-32768 if i%2 else 32767,-32768 if i&2 else 32767) for i in range(65536)]
    tangent_input.write_bytes(b''.join(tangent_records+own))
    subprocess.run([(__import__('shutil').which('pwsh') or 'powershell'),'-ExecutionPolicy','Bypass','-NoProfile','-File',str(root/'verify-normal-oracle.ps1'),'-PackedInput',str(tangent_input),'-FloatOutput',str(tangent_output),'-Short4'],check=True,timeout=120)
    tangent_floats=tangent_output.read_bytes();scale=struct.unpack('<f',struct.pack('<f',1/32768))[0]
    cpu=b''.join(struct.pack('<4f',*(x*scale for x in struct.unpack('<4h',record))) for record in tangent_records+own)
    if tangent_floats!=cpu:raise ValueError('Original short4 conversion differs from reconstruction')
    # Both conversion reports identify the final built helper image. Re-execute
    # normals with that exact image, rather than attributing an earlier build.
    repeated=oracle/'mesh-normals-repeated.bin'
    subprocess.run([str(oracle/'oracle.exe'),str((root/'../Fable.exe').resolve()),str(packed_path),str(repeated)],check=True,timeout=120)
    if repeated.read_bytes()!=converted:raise ValueError('Normal conversion differs in final helper image')
    for item,(start,end) in zip(maps,tangent_spans):item['tangent_vertices']=end-start;item['tangents_f32_sha256']=hashlib.sha256(tangent_floats[start*16:end*16]).hexdigest()
    output.parent.mkdir(parents=True,exist_ok=True);raw,offsets=fixture();(output.parent/'mesh-fixture.bin').write_bytes(raw)
    tangent_fixture,tangent_offsets=fixture(True);(output.parent/'mesh-tangent-fixture.bin').write_bytes(tangent_fixture)
    result={'schema':1,'tangent_fixture_offsets':tangent_offsets,'reference_commit':commit,'reference_sources_sha256':hashes,'fixture_offsets':offsets,'normal_oracle':{'exe_sha256':hashlib.sha256((oracle/'oracle.exe').read_bytes()).hexdigest(),'source_sha256':hashlib.sha256((root/'tools/windows-normal-oracle.cpp').read_bytes()).hexdigest(),'packed_input_sha256':hashlib.sha256(packed_path.read_bytes()).hexdigest(),'normal_output_sha256':hashlib.sha256(converted).hexdigest(),'vertices':len(normal_words)},'tangent_oracle':{'records':len(tangent_records)+len(own),'retail_records':len(tangent_records),'own_records':len(own),'packed_sha256':hashlib.sha256(tangent_input.read_bytes()).hexdigest(),'output_sha256':hashlib.sha256(tangent_floats).hexdigest(),'cpu_exact':True},'meshes':maps};output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Generated independent static mesh reference: seven real meshes and own synthetic triangle')
if __name__=='__main__':main()
