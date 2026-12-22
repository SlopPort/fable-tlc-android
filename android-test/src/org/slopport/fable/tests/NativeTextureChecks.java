package org.slopport.fable.tests;

import org.slopport.fable.TextureBank;
import org.slopport.fable.NativeTextureBank;
import android.os.ParcelFileDescriptor;
import android.system.Os;
import java.io.*;
import java.util.*;
import java.util.zip.CRC32;
import org.json.JSONObject;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;

final class NativeTextureChecks {
 private int checks;
 private void require(boolean ok,String name) {if(!ok)throw new AssertionError(name);checks++;}
 private interface Action {void run()throws Exception;}
 private void rejected(Action action,String name)throws Exception {
  boolean failed=false;try{action.run();}catch(IOException expected){failed=true;}
  require(failed,name);
 }
 private byte[] archiveFixture() {
  ByteBuffer b=ByteBuffer.allocate(145).order(ByteOrder.LITTLE_ENDIAN);
  b.put(new byte[]{'B','I','G','B'}).putInt(100).putInt(110).putInt(35);
  b.put(new byte[]{10,20,30,40});
  b.putInt(1).putInt(0).putInt(1);
  b.putInt(42).putInt(7).putInt(0).putInt(4).putInt(16).putInt(0);
  b.putInt(4).put(new byte[]{'G','U','I',0}).putInt(0).putInt(0).putInt(34);
  ByteBuffer info=ByteBuffer.allocate(34).order(ByteOrder.LITTLE_ENDIAN);
  info.putShort(0,(short)1).putShort(2,(short)1).putShort(6,(short)1).putShort(8,(short)1).putShort(10,(short)1).putInt(12,1).put(17,(byte)1).putInt(20,4);
  b.put(info.array()).putInt(1).put(new byte[]{'G','B','A','N','K','_','T','E','S','T',0});
  b.putInt(122).putInt(1).putInt(20).putInt(90).putInt(1);
  return b.array();
 }
 private void syntheticArchives(File temporary)throws Exception {
  byte[] valid=archiveFixture();
  try(FileOutputStream out=new FileOutputStream(temporary)){out.write(valid);}
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)) {
   List<TextureBank.Entry> entries=NativeTextureBank.index(fd.getFd());
   require(entries.size()==1,"Synthetic GBANK count");
   TextureBank.Image image=NativeTextureBank.load(fd.getFd(),entries.get(0),512);
   require(Arrays.equals(image.rgba,new byte[]{30,20,10,40}),"Synthetic GBANK pixels");
  }
  int[][] mutations={{8,-1},{28,2},{48,109},{68,4097},{72,33},{76,0},{141,0}};
  for(int[] mutation:mutations) {
   byte[] broken=valid.clone();ByteBuffer.wrap(broken).order(ByteOrder.LITTLE_ENDIAN).putInt(mutation[0],mutation[1]);
   try(FileOutputStream out=new FileOutputStream(temporary)){out.write(broken);}
   try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)) {
    rejected(()->NativeTextureBank.index(fd.getFd()),"GBANK metadata mutation "+mutation[0]);
   }
  }
  byte[] shortMip=valid.clone();ByteBuffer.wrap(shortMip).order(ByteOrder.LITTLE_ENDIAN).putInt(44,1);
  try(FileOutputStream out=new FileOutputStream(temporary)){out.write(shortMip);}
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)) {
   TextureBank.Entry entry=NativeTextureBank.index(fd.getFd()).get(0);
   rejected(()->NativeTextureBank.load(fd.getFd(),entry,512),"Mip exceeds declared payload");
  }
 }
 JSONObject run(File archive,File temporary,InputStream vectorStream)throws Exception {
  require(NativeTextureBank.AVAILABLE,"Native textures available");
  Random random=new Random(0x51ab2026L);int pixelCases=0;
  for(int format:new int[]{1,31,32})for(int width:new int[]{1,2,3,4,5,7,16,31})for(int height:new int[]{1,3,4,9}) {
   int size=format==1?width*height*4:((width+3)/4)*((height+3)/4)*(format==31?8:16);
   byte[] data=new byte[size];random.nextBytes(data);
   require(Arrays.equals(TextureBank.decode(data,width,height,format),NativeTextureBank.decode(data,width,height,format)),"Pixel parity "+format+" "+width+"x"+height);
   pixelCases++;
  }
  rejected(()->NativeTextureBank.decode(new byte[7],4,4,31),"Truncated DXT");
  rejected(()->NativeTextureBank.decode(new byte[0],0,1,1),"Zero dimensions");
  rejected(()->NativeTextureBank.decode(new byte[0],1025,1,1),"Oversized dimensions");
  rejected(()->NativeTextureBank.decode(new byte[8],4,4,99),"Unknown format");
  rejected(()->NativeTextureBank.decode(null,4,4,31),"Missing pixel buffer");
  rejected(()->NativeTextureBank.index(-1),"Invalid archive descriptor");
  for(int length:new int[]{0,15,16}) {
   try(FileOutputStream out=new FileOutputStream(temporary)){out.write(new byte[length]);}
   try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(temporary,ParcelFileDescriptor.MODE_READ_ONLY)) {
    rejected(()->NativeTextureBank.index(fd.getFd()),"Malformed texture archive "+length);
   }
  }
  syntheticArchives(temporary);
  StringBuilder checksums=new StringBuilder();int matched=0,unsupported=0;
  Set<String> expectedSkips=new HashSet<>(Arrays.asList("UI_SCREEN_FILTER_SPRITE_FE","HUD_TEXTBOX_BACK_FE","UI_TABLE_BACK_SPRITE_FE","UI_TABLE_BACK_SPRITE_FOR_DIALOG_FE"));
  long began=System.nanoTime();
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(archive,ParcelFileDescriptor.MODE_READ_ONLY)) {
   TextureBank.Source source=new TextureBank.Source(){
    public long size()throws IOException{try{return Os.fstat(fd.getFileDescriptor()).st_size;}catch(Exception e){throw new IOException(e);}}
    public void read(long offset,byte[] into)throws IOException {
     try{int done=0;while(done<into.length){int n=Os.pread(fd.getFileDescriptor(),into,done,into.length-done,offset+done);if(n<=0)throw new IOException("EOF");done+=n;}}
     catch(Exception e){throw new IOException(e);}
    }
   };
   List<TextureBank.Entry> javaEntries=TextureBank.index(source),nativeEntries=NativeTextureBank.index(fd.getFd());
   require(javaEntries.size()==394&&nativeEntries.size()==394,"Texture index counts");
   for(int i=0;i<javaEntries.size();i++) {
    TextureBank.Entry j=javaEntries.get(i),n=nativeEntries.get(i);
    require(j.name.equals(n.name)&&j.offset==n.offset&&j.length==n.length&&j.width==n.width&&j.height==n.height&&j.frameWidth==n.frameWidth&&j.frameHeight==n.frameHeight&&j.frames==n.frames&&j.format==n.format&&j.mips==n.mips&&j.rawSize==n.rawSize&&j.compressedSize==n.compressedSize,"Index parity "+i);
    if(expectedSkips.contains(j.name)) {
     rejected(()->TextureBank.load(source,j,512),"Java unsupported mip "+j.name);
     rejected(()->NativeTextureBank.loadRaw(fd.getFd(),n,512),"Native legacy raw mip "+j.name);
     unsupported++;continue;
    }
    TextureBank.Image ji=TextureBank.load(source,j,512),ni=NativeTextureBank.loadRaw(fd.getFd(),n,512);
    require(ji.width==ni.width&&ji.height==ni.height&&ji.mip==ni.mip&&ji.bytesRead==ni.bytesRead,"Mip parity "+j.name);
    require(Arrays.equals(ji.rgba,ni.rgba),"RGBA byte parity "+j.name);
    CRC32 crc=new CRC32();crc.update(ni.rgba);
    checksums.append(n.name).append('\t').append(ni.width).append('\t').append(ni.height).append('\t').append(ni.mip).append('\t').append(Long.toHexString(crc.getValue())).append('\n');
    matched++;
   }
   require(matched==390&&unsupported==4,"Retail texture coverage");
   require(Os.fstat(fd.getFileDescriptor()).st_size==archive.length(),"Native textures preserve caller fd");
   rejected(()->NativeTextureBank.load(fd.getFd(),nativeEntries.get(0),0),"Invalid mip limit");
  }
  JSONObject lzo=new NativeLzoChecks().run(archive,vectorStream);
  return new JSONObject().put("status","pass").put("checks",checks).put("pixel_cases",pixelCases).put("entries",394).put("rgba_byte_matches",matched).put("legacy_java_unsupported",unsupported).put("unsupported_lzo",0).put("comparison_ms",(System.nanoTime()-began)/1000000).put("checks_tsv",checksums.toString()).put("lzo",lzo);
 }
}
