package org.slopport.fable.tests;
import org.slopport.fable.NativeWorldBank;
import android.os.ParcelFileDescriptor;
import android.system.Os;
import java.io.*;
import java.nio.*;
import java.security.MessageDigest;
import java.util.*;
import org.json.*;

final class NativeWorldChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private interface Action{void run()throws Exception;}
 private void reject(Action action,String name)throws Exception{boolean rejected=false;try{action.run();}catch(IOException expected){rejected=true;}require(rejected,name);}
 private static String sha(byte[] bytes)throws Exception{byte[] hash=MessageDigest.getInstance("SHA-256").digest(bytes);StringBuilder text=new StringBuilder();for(byte b:hash)text.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return text.toString();}
 private byte[] fixture(){
  ByteBuffer b=ByteBuffer.allocate(97).order(ByteOrder.LITTLE_ENDIAN);
  b.put(new byte[]{'B','B','B','B'}).putInt(115).putInt(2).putInt(1).putInt(4).putInt(1).putInt(1).putInt(36);
  b.put(new byte[]{1,2,3,4});b.putInt(1).putInt(0).putInt(1);
  b.putInt(42).putInt(1).putInt(0).putInt(4).putInt(32).putInt(0);
  b.putInt(9).put(new byte[]{'t','i','n','y','.','t','n','g',0}).putInt(0).putInt(0).putInt(0);
  return b.array();
 }
 private void write(File file,byte[] bytes)throws Exception{try(FileOutputStream out=new FileOutputStream(file)){out.write(bytes);}}
 JSONObject run(File archive,File temporary,InputStream expectedStream)throws Exception {
  byte[] valid=fixture();write(temporary,valid);
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)) {
   require(NativeWorldBank.index(fd.getFd()).length==1,"Synthetic WAD index");
   require(Arrays.equals(NativeWorldBank.read(fd.getFd(),"TINY.TNG"),new byte[]{1,2,3,4}),"WAD case-insensitive read");
   reject(()->NativeWorldBank.read(fd.getFd(),"missing.tng"),"Missing WAD entry");
   reject(()->NativeWorldBank.read(fd.getFd(),null),"Missing WAD filename");
   require(Os.fstat(fd.getFileDescriptor()).st_size==valid.length,"WAD preserves caller fd");
  }
  for(int[] mutation:new int[][]{{16,3},{20,2},{28,-1},{44,2},{48,0},{64,35},{89,4097},{93,1}}) {
   byte[] broken=valid.clone();ByteBuffer.wrap(broken).order(ByteOrder.LITTLE_ENDIAN).putInt(mutation[0],mutation[1]);write(temporary,broken);
   try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)){reject(()->NativeWorldBank.index(fd.getFd()),"WAD mutation "+mutation[0]);}
  }
  for(int length:new int[]{0,31,valid.length-1}) {
   write(temporary,Arrays.copyOf(valid,length));
   try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)){reject(()->NativeWorldBank.index(fd.getFd()),"Truncated WAD "+length);}
  }
  byte[] embedded=valid.clone();embedded[77]=0;write(temporary,embedded);
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)){reject(()->NativeWorldBank.index(fd.getFd()),"Embedded NUL WAD filename");}
  reject(()->NativeWorldBank.index(-1),"Invalid WAD descriptor");
  ByteArrayOutputStream buffer=new ByteArrayOutputStream();try(InputStream source=expectedStream){byte[] chunk=new byte[4096];int count;while((count=source.read(chunk))!=-1)buffer.write(chunk,0,count);}
  JSONObject expected=new JSONObject(new String(buffer.toByteArray(),"UTF-8"));JSONArray maps=expected.getJSONArray("maps"),results=new JSONArray();
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(archive,ParcelFileDescriptor.MODE_READ_ONLY)) {
   String[] names=NativeWorldBank.index(fd.getFd());require(names.length==expected.getInt("entry_count"),"Retail WAD count");
   StringBuilder joined=new StringBuilder();for(String name:names)joined.append(name).append('\n');
   require(sha(joined.toString().getBytes("UTF-8")).equals(expected.getString("names_sha256")),"All WAD names and order");
   for(int i=0;i<maps.length();i++) {
    JSONObject item=maps.getJSONObject(i);String name=item.getString("name");byte[] bytes=NativeWorldBank.read(fd.getFd(),name);String digest=sha(bytes);
    require(bytes.length==item.getInt("bytes")&&digest.equals(item.getString("sha256")),"Retail WAD payload "+name);
    if(name.endsWith(".tng")) {
     java.util.regex.Matcher matcher=java.util.regex.Pattern.compile("(?m)^NewThing ").matcher(new String(bytes,"US-ASCII"));int count=0;while(matcher.find())count++;
     require(count==item.getInt("entities"),"Retail TNG entity count "+name);
    }
    results.put(new JSONObject().put("name",name).put("bytes",bytes.length).put("sha256",digest));
   }
   require(Os.fstat(fd.getFileDescriptor()).st_size==archive.length(),"Retail WAD fd ownership");
  }
  return new JSONObject().put("status","pass").put("checks",checks).put("entries",expected.getInt("entry_count")).put("payloads",results);
 }
}
