package org.slopport.fable.tests;
import org.slopport.fable.*;
import android.os.ParcelFileDescriptor;
import java.io.*;
import java.nio.*;
import java.security.MessageDigest;
import org.json.*;

final class NativeMeshChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private byte[] read(InputStream in)throws Exception{ByteArrayOutputStream out=new ByteArrayOutputStream();try(InputStream s=in){byte[] b=new byte[4096];int n;while((n=s.read(b))!=-1)out.write(b,0,n);}return out.toByteArray();}
 private String sha(byte[] b)throws Exception{StringBuilder s=new StringBuilder();for(byte x:MessageDigest.getInstance("SHA-256").digest(b))s.append(String.format(java.util.Locale.ROOT,"%02x",x&255));return s.toString();}
 private void reject(byte[] b)throws Exception{boolean bad=false;try{NativeWorldBank.decodeStaticMesh(b,"TEST_STATIC");}catch(IOException expected){bad=true;}require(bad,"Bad compiled static mesh rejected");}
 JSONObject run(File graphics,InputStream manifest,InputStream fixture,InputStream tangentFixture)throws Exception{
  JSONObject expected=new JSONObject(new String(read(manifest),"UTF-8")),offsets=expected.getJSONObject("fixture_offsets");byte[] valid=read(fixture);NativeStaticMesh triangle=NativeWorldBank.decodeStaticMesh(valid,"TEST_STATIC");require(java.util.Arrays.equals(triangle.positions,new float[]{0,0,0,100,0,0,0,100,0}),"Synthetic uncompressed vertex positions");require(java.util.Arrays.equals(triangle.indices,new int[]{0,1,2}),"List winding conversion");
  for(int features:new int[]{0,1,3,5,7,0x80000005}){byte[] sample=valid.clone();ByteBuffer.wrap(sample).order(ByteOrder.LITTLE_ENDIAN).putInt(offsets.getInt("material_features_offset"),features);NativeStaticMesh parsed=NativeWorldBank.decodeStaticMesh(sample,"TEST_STATIC");long actual=new JSONObject(parsed.report).getJSONArray("material_records").getJSONObject(0).getLong("features");require(actual==(features&0xffffffffL),"Serialized material feature bits preserved");}
  for(int length:new int[]{0,99,valid.length-1,offsets.getInt("vertex_offset"),offsets.getInt("index_offset")})reject(java.util.Arrays.copyOf(valid,length));
  for(int index:new int[]{3,65535}){byte[] b=valid.clone();ByteBuffer.wrap(b).order(ByteOrder.LITTLE_ENDIAN).putShort(offsets.getInt("index_offset"),(short)index);reject(b);}
  for(int bits:new int[]{0x7fc00000,0x7f800000,0x7f7fffff}){byte[] b=valid.clone();ByteBuffer.wrap(b).order(ByteOrder.LITTLE_ENDIAN).putInt(offsets.getInt("vertex_offset"),bits);reject(b);}
  byte[] bad=valid.clone();ByteBuffer.wrap(bad).order(ByteOrder.LITTLE_ENDIAN).putInt(offsets.getInt("draw_offset")+4,3);reject(bad);reject(null);
  byte[] badUV=valid.clone();ByteBuffer.wrap(badUV).order(ByteOrder.LITTLE_ENDIAN).putInt(offsets.getInt("vertex_offset")+24,0x7fc00000);reject(badUV);
  require(java.util.Arrays.equals(triangle.normals,new float[]{0,0,1,0,0,1,0,0,1}),"Synthetic source float3 normals preserved");for(int bits:new int[]{0x7fc00000,0x7f800000,0x40000000}){byte[] damaged=valid.clone();ByteBuffer.wrap(damaged).order(ByteOrder.LITTLE_ENDIAN).putInt(offsets.getInt("vertex_offset")+12,bits);reject(damaged);}
  byte[] tangentBytes=read(tangentFixture);NativeStaticMesh ownTangents=NativeWorldBank.decodeStaticMesh(tangentBytes,"TEST_STATIC");require(java.util.Arrays.equals(ownTangents.tangents,new float[]{1,0,0,-1,0,1,0,1,-1,0,0,-1}),"Own float4 tangent layout and handedness");require(triangle.tangents.length==0,"Missing tangent stream stays absent");int tangentOffset=expected.getJSONObject("tangent_fixture_offsets").getInt("vertex_offset")+32;
  for(int bits:new int[]{0x7fc00000,0x7f800000,0x40000000}){byte[] damaged=tangentBytes.clone();ByteBuffer.wrap(damaged).order(ByteOrder.LITTLE_ENDIAN).putInt(tangentOffset,bits);reject(damaged);}
  JSONArray meshes=expected.getJSONArray("meshes"),results=new JSONArray();
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(graphics,ParcelFileDescriptor.MODE_READ_ONLY)){
   for(int i=0;i<meshes.length();i++){
    JSONObject e=meshes.getJSONObject(i);NativeStaticMesh m=NativeWorldBank.staticMesh(fd.getFd(),e.getString("name"));JSONObject report=new JSONObject(m.report);require(m.positions.length==e.getInt("vertices")*3&&m.indices.length==e.getInt("triangles")*3,"Real vertex/triangle counts");
    if(e.getString("name").equals("MESH_TG_REDCOIN_01")){JSONObject material=report.getJSONArray("material_records").getJSONObject(0);require(material.getLong("features")==5,"Real reflection candidate feature 5");require(material.getJSONArray("maps").getInt(1)==1749&&material.getJSONArray("maps").getInt(3)==27,"Real reflection candidate diffuse and reflection map IDs");}
    ByteBuffer vertices=ByteBuffer.allocate(m.positions.length*4).order(ByteOrder.LITTLE_ENDIAN);for(float x:m.positions){require(!Float.isNaN(x)&&!Float.isInfinite(x),"Finite mesh position");vertices.putFloat(x);}String vs=sha(vertices.array());require(vs.equals(e.getString("positions_f32_sha256")),"Every packed position matches independent reference");
    require(m.normals.length==m.positions.length,"Normal array shape");ByteBuffer normals=ByteBuffer.allocate(m.normals.length*4).order(ByteOrder.LITTLE_ENDIAN);for(float value:m.normals){require(!Float.isNaN(value)&&!Float.isInfinite(value)&&Math.abs(value)<=1.01f,"Finite bounded source normal");normals.putFloat(value);}String ns=sha(normals.array());require(ns.equals(e.getString("normals_f32_sha256")),"Every decoded normal matches executed original Windows conversion");
    require(m.tangents.length==e.getInt("tangent_vertices")*4,"Tangent stream shape");ByteBuffer tangents=ByteBuffer.allocate(m.tangents.length*4).order(ByteOrder.LITTLE_ENDIAN);for(float value:m.tangents){require(!Float.isNaN(value)&&!Float.isInfinite(value)&&Math.abs(value)<=1.01f,"Finite tangent component");tangents.putFloat(value);}require(sha(tangents.array()).equals(e.getString("tangents_f32_sha256")),"Every tangent matches original Windows short4 conversion");
    if(e.getString("name").equals("MESH_TG_COIN_GOLD_01")){require(m.tangents.length==146*4,"Gold coin tangent count");require(new JSONObject(m.report).getJSONArray("primitive_tangent_vertices").getInt(0)==146,"Per-primitive tangent metadata");require(m.tangents[0]==32767f/32768f&&m.tangents[3]==-1f,"Retail short4 uses 32768 divisor and preserves handedness");}
    ByteBuffer indices=ByteBuffer.allocate(m.indices.length*4).order(ByteOrder.LITTLE_ENDIAN);for(int x:m.indices){require(x>=0&&x<m.positions.length/3,"Every triangle index in range");indices.putInt(x);}String is=sha(indices.array());require(is.equals(e.getString("indices_u32_sha256")),"Every triangle, strip restart and winding matches reference");
    require(m.uv.length==m.positions.length/3*2&&m.triangleMaterials.length==m.indices.length/3,"UV and material routing dimensions");ByteBuffer uv=ByteBuffer.allocate(m.indices.length*8).order(ByteOrder.LITTLE_ENDIAN);for(int index:m.indices){uv.putFloat(m.uv[index*2]);uv.putFloat(m.uv[index*2+1]);}require(sha(uv.array()).equals(e.getString("loop_uv_f32_sha256")),"Every corner UV matches independent reference without V flip");
    ByteBuffer routed=ByteBuffer.allocate(m.triangleMaterials.length*4).order(ByteOrder.LITTLE_ENDIAN);for(int material:m.triangleMaterials){require(material>=0&&material<report.getInt("materials"),"Material slot in range");routed.putInt(material);}require(sha(routed.array()).equals(e.getString("triangle_materials_u32_sha256")),"Every triangle material matches reference");
    require(report.getInt("lod0_bytes")==e.getInt("lod0_bytes")&&report.getInt("primitives")==e.getInt("primitives"),"LOD framing and primitive count");JSONArray bounds=report.getJSONArray("bounds"),want=e.getJSONArray("bounds");for(int axis=0;axis<6;axis++)require(Math.abs(bounds.getDouble(axis)-want.getDouble(axis))<1e-5,"Stored model bounds");
    JSONArray computed=report.getJSONArray("computed_bounds"),computedRef=e.getJSONArray("computed_bounds");for(int axis=0;axis<6;axis++)require(Math.abs(computed.getDouble(axis)-computedRef.getDouble(axis))<1e-5,"Computed bounds match reference geometry");
    results.put(new JSONObject().put("name",e.getString("name")).put("report",report).put("positions_sha256",vs).put("indices_sha256",is).put("normals_sha256",ns));
   }
   boolean missing=false;try{NativeWorldBank.staticMesh(fd.getFd(),"MESH_SLOPPORT_NOT_PRESENT");}catch(IOException good){missing=true;}require(missing,"Missing mesh rejected");
  }
  return new JSONObject().put("status","pass").put("checks",checks).put("meshes",results).put("independent_geometry_match",true).put("material_features_preserved",true).put("original_normal_match",true).put("original_tangent_match",true).put("gold_tangent_vertices",146);
 }
}
