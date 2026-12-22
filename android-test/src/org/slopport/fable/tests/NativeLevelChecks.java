package org.slopport.fable.tests;
import org.slopport.fable.NativeWorldBank;
import android.os.ParcelFileDescriptor;
import java.io.*;
import java.nio.*;
import java.security.MessageDigest;
import java.util.*;
import org.json.*;

final class NativeLevelChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private void reject(byte[] data)throws Exception{boolean rejected=false;try{NativeWorldBank.inspectLevel(data);}catch(IOException expected){rejected=true;}require(rejected,"Malformed LEV rejected");}
 private String sha(byte[] bytes,int offset,int length)throws Exception{MessageDigest d=MessageDigest.getInstance("SHA-256");d.update(bytes,offset,length);StringBuilder s=new StringBuilder();for(byte b:d.digest())s.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return s.toString();}
 private void same(Object a,Object b,String path)throws Exception{
  if(a instanceof JSONObject){require(b instanceof JSONObject,"Object at "+path);JSONObject x=(JSONObject)a,y=(JSONObject)b;require(x.length()==y.length(),"Keys at "+path);Iterator<String> keys=x.keys();while(keys.hasNext()){String k=keys.next();same(x.get(k),y.get(k),path+"/"+k);}}
  else if(a instanceof JSONArray){require(b instanceof JSONArray,"Array at "+path);JSONArray x=(JSONArray)a,y=(JSONArray)b;require(x.length()==y.length(),"Length at "+path);for(int i=0;i<x.length();i++)same(x.get(i),y.get(i),path+"/"+i);}
  else if(a instanceof Number){require(b instanceof Number&&((Number)a).doubleValue()==((Number)b).doubleValue(),"Number at "+path);}
  else require(a.equals(b),"Value at "+path);
 }
 private byte[] fixture(int sub,boolean navSection){
  ByteBuffer b=ByteBuffer.allocate(70000).order(ByteOrder.LITTLE_ENDIAN);
  b.putInt(25).putShort((short)6404).put(new byte[3]).putInt(0).putInt(0).putInt(0).putInt(0);
  b.put((byte)34).put((byte)8).put(new byte[]{1,0,(byte)sub}).putLong(-1L).putInt(1).putInt(1).put((byte)1);
  b.put(new byte[33792]).putInt(3).putInt(2).put(new byte[33792]);if(sub==9)b.putInt(0);
  b.putInt(4).put(new byte[]{'T','E','S','T'}).put(new byte[84]);int obs=b.position();b.putInt(4);int nav=b.position(),first=nav+(navSection?20:8);
  b.putInt(first).putInt(navSection?1:0);if(navSection)b.putInt(4).put(new byte[]{'N','U','L','L'}).putInt(first).putInt(first+12).putInt(8).putInt(0xacbdef12);
  b.putInt(13,obs).putInt(21,nav);return Arrays.copyOf(b.array(),b.position());
 }
 JSONObject run(File archive,InputStream manifest)throws Exception{
  for(int sub:new int[]{8,9})for(boolean nav:new boolean[]{false,true}){
   byte[] valid=fixture(sub,nav);JSONObject result=new JSONObject(NativeWorldBank.inspectLevel(valid));require(result.getString("uid").equals("18446744073709551615"),"64-bit UID retained");require(result.getInt("cell_count")==4&&result.getJSONArray("navigation").length()==(nav?1:0),"Synthetic LEV spans");
  }
  byte[] valid=fixture(9,true);JSONObject synthetic=new JSONObject(NativeWorldBank.inspectLevel(valid));JSONArray spans=synthetic.getJSONArray("spans");
  for(int i=0;i<spans.length();i++){JSONObject s=spans.getJSONObject(i);reject(Arrays.copyOf(valid,s.getInt("offset")));if(s.getInt("length")>0)reject(Arrays.copyOf(valid,s.getInt("offset")+s.getInt("length")-1));}
  int obs=ByteBuffer.wrap(valid).order(ByteOrder.LITTLE_ENDIAN).getInt(13),nav=ByteBuffer.wrap(valid).order(ByteOrder.LITTLE_ENDIAN).getInt(21),payload=synthetic.getJSONArray("navigation").getJSONObject(0).getInt("offset");
  for(int[] change:new int[][]{{0,24},{13,0},{21,-1},{38,-1},{42,4097},{33839,4},{33843,1025},{obs,5},{nav,nav+8},{nav+4,257},{nav+16,payload+1},{payload,valid.length-1},{payload+4,9},{valid.length-4,0}}){byte[] broken=valid.clone();ByteBuffer.wrap(broken).order(ByteOrder.LITTLE_ENDIAN).putInt(change[0],change[1]);reject(broken);}
  for(int offset:new int[]{4,26,29}){byte[] broken=valid.clone();broken[offset]=0;reject(broken);}reject(null);reject(new byte[8*1024*1024+1]);
  ByteArrayOutputStream buffer=new ByteArrayOutputStream();try(InputStream source=manifest){byte[] chunk=new byte[4096];int n;while((n=source.read(chunk))!=-1)buffer.write(chunk,0,n);}
  JSONArray maps=new JSONObject(new String(buffer.toByteArray(),"UTF-8")).getJSONArray("maps"),reports=new JSONArray();require(maps.length()==3,"Three prologue LEVs");
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(archive,ParcelFileDescriptor.MODE_READ_ONLY)){
   for(int i=0;i<maps.length();i++){
    JSONObject map=maps.getJSONObject(i);byte[] data=NativeWorldBank.read(fd.getFd(),map.getString("name"));require(sha(data,0,data.length).equals(map.getString("sha256")),"Retail LEV identity");
    JSONObject actual=new JSONObject(NativeWorldBank.inspectLevel(data));same(map.getJSONObject("expected"),actual,map.getString("name"));JSONArray ranges=actual.getJSONArray("spans"),digests=map.getJSONArray("span_sha256");int at=0;
    for(int j=0;j<ranges.length();j++){JSONObject s=ranges.getJSONObject(j);int offset=s.getInt("offset"),length=s.getInt("length");require(offset==at,"Contiguous span coverage");at+=length;require(sha(data,offset,length).equals(digests.getString(j)),"Retail LEV span digest");}
    require(at==data.length,"Whole LEV accounted for");reports.put(new JSONObject().put("name",map.getString("name")).put("sha256",map.getString("sha256")).put("layout",actual));
   }
  }
  return new JSONObject().put("status","pass").put("checks",checks).put("maps",reports).put("scope","Container ranges only; terrain, obstacles and nav nodes not decoded");
 }
}
