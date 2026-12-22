package org.slopport.fable.tests;
import org.slopport.fable.NativeWorldBank;
import android.os.ParcelFileDescriptor;
import java.io.*;
import java.nio.*;
import java.security.MessageDigest;
import org.json.*;

final class NativeTerrainChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private String sha(byte[] bytes)throws Exception{StringBuilder s=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(bytes))s.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return s.toString();}
 private void near(double a,double b,String name){require(Math.abs(a-b)<=1e-6+Math.abs(b)*1e-8,name);}
 private byte[] fixture(){
  int w=17,h=19;ByteBuffer b=ByteBuffer.allocate(80000).order(ByteOrder.LITTLE_ENDIAN);
  b.putInt(25).putShort((short)6404).put(new byte[3]).putInt(0).putInt(0).putInt(0).putInt(0);
  b.put((byte)34).put((byte)8).put(new byte[]{1,0,9}).putLong(1).putInt(w).putInt(h).put((byte)1);b.put(new byte[33792]).putInt(3).putInt(1).put(new byte[33792]).putInt(0);
  for(int y=0;y<=h;y++)for(int x=0;x<=w;x++){byte[] cell=new byte[21];ByteBuffer.wrap(cell).order(ByteOrder.LITTLE_ENDIAN).putFloat(5,(x+2*y)/2048f);b.put(cell);}
  int obs=b.position();b.putInt(4);int nav=b.position();b.putInt(nav+8).putInt(0);b.putInt(13,obs).putInt(21,nav);return java.util.Arrays.copyOf(b.array(),b.position());
 }
 private void reject(byte[] bytes)throws Exception{boolean bad=false;try{NativeWorldBank.terrainHeights(bytes);}catch(IOException expected){bad=true;}require(bad,"Invalid terrain rejected");}
 JSONObject run(File archive,InputStream manifest)throws Exception{
  byte[] synthetic=fixture();float[] heights=NativeWorldBank.terrainHeights(synthetic);require(heights.length==360,"Non-square synthetic sample count");for(int y=0;y<=19;y++)for(int x=0;x<=17;x++)require(heights[y*18+x]==x+2*y,"Known asymmetric slope axis/height");
  JSONObject sample=new JSONObject(NativeWorldBank.terrainChunks(synthetic));JSONArray chunks=sample.getJSONArray("chunks");require(chunks.length()==4,"Partial chunks created");require(chunks.getJSONObject(3).getInt("width")==1&&chunks.getJSONObject(3).getInt("height")==3,"Final partial chunk extent");require(sample.getBoolean("mesh_verified")&&sample.getInt("mesh_indices")==17*19*6,"Synthetic mesh topology");
  int grid=25+22+33792+8+33792+4;
  for(int bits:new int[]{0x7fc00000,0x7f800000,0xff800000,0x7f7fffff}){byte[] bad=synthetic.clone();ByteBuffer.wrap(bad).order(ByteOrder.LITTLE_ENDIAN).putInt(grid+5,bits);reject(bad);}reject(null);reject(java.util.Arrays.copyOf(synthetic,synthetic.length-1));
  ByteArrayOutputStream buffer=new ByteArrayOutputStream();try(InputStream in=manifest){byte[] temp=new byte[4096];int n;while((n=in.read(temp))!=-1)buffer.write(temp,0,n);}
  JSONArray maps=new JSONObject(new String(buffer.toByteArray(),"UTF-8")).getJSONArray("maps"),result=new JSONArray();
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(archive,ParcelFileDescriptor.MODE_READ_ONLY)){
   for(int m=0;m<maps.length();m++){
    JSONObject expected=maps.getJSONObject(m),ref=expected.getJSONObject("report");byte[] bytes=NativeWorldBank.read(fd.getFd(),expected.getString("name"));require(sha(bytes).equals(expected.getString("sha256")),"Original terrain LEV identity");float[] actual=NativeWorldBank.terrainHeights(bytes);ByteBuffer packed=ByteBuffer.allocate(actual.length*4).order(ByteOrder.LITTLE_ENDIAN);for(float h:actual)packed.putFloat(h);String digest=sha(packed.array());require(digest.equals(expected.getString("heights_le_sha256")),"Every height matches independent upstream");
    JSONObject report=new JSONObject(NativeWorldBank.terrainChunks(bytes));require(report.getInt("width")==ref.getInt("width")&&report.getInt("height")==ref.getInt("height")&&actual.length==ref.getInt("samples"),"Terrain dimensions/samples");near(report.getDouble("min_z"),ref.getDouble("min_z"),"Terrain min Z");near(report.getDouble("max_z"),ref.getDouble("max_z"),"Terrain max Z");
    JSONArray a=report.getJSONArray("chunks"),b=ref.getJSONArray("chunks");require(a.length()==b.length(),"Chunk count");int area=0,vertices=0,indices=0;
    for(int i=0;i<a.length();i++){JSONObject c=a.getJSONObject(i),e=b.getJSONObject(i);for(String key:new String[]{"x","y","width","height","vertices","indices"})require(c.getInt(key)==e.getInt(key),"Chunk "+key);near(c.getDouble("min_z"),e.getDouble("min_z"),"Chunk min Z");near(c.getDouble("max_z"),e.getDouble("max_z"),"Chunk max Z");area+=c.getInt("width")*c.getInt("height");vertices+=c.getInt("vertices");indices+=c.getInt("indices");}
    require(area==ref.getInt("width")*ref.getInt("height"),"Chunks cover terrain exactly");require(report.getBoolean("mesh_verified")&&report.getInt("mesh_vertices")==vertices&&report.getInt("mesh_indices")==indices,"Real mesh vertices, indices and winding verified");result.put(new JSONObject().put("name",expected.getString("name")).put("heights_sha256",digest).put("report",report));
   }
  }
  return new JSONObject().put("status","pass").put("checks",checks).put("maps",result).put("independent_height_match",true);
 }
}
