package org.slopport.fable.tests;

import org.slopport.fable.TextureBank;
import org.slopport.fable.NativeTextureBank;
import android.os.ParcelFileDescriptor;
import java.io.*;
import java.util.*;
import java.util.zip.CRC32;
import org.json.JSONObject;

final class NativeLzoChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private interface Action{void run()throws Exception;}
 private void rejected(Action action,String name)throws Exception{boolean failed=false;try{action.run();}catch(IOException e){failed=true;}require(failed,name);}
 private static byte[] join(byte[]... blocks)throws IOException{ByteArrayOutputStream out=new ByteArrayOutputStream();for(byte[] b:blocks)out.write(b);return out.toByteArray();}
 private static String row(TextureBank.Entry e,TextureBank.Image image){CRC32 crc=new CRC32();crc.update(image.rgba);return e.name+"\t"+image.width+"\t"+image.height+"\t"+image.mip+"\t"+Long.toHexString(crc.getValue())+"\n";}
 JSONObject run(File archive,InputStream vectorStream)throws Exception {
  int vectorCount;
  try(DataInputStream vectors=new DataInputStream(vectorStream)) {
   require(vectors.readInt()==0x4c5a4f56,"LZO vector magic");vectorCount=vectors.readInt();require(vectorCount==85,"LZO vector count");
   for(int i=0;i<vectorCount;i++) {
    int rawSize=vectors.readInt(),size=vectors.readInt();require(rawSize>0&&rawSize<=65536&&size>0&&size<70000,"LZO vector bounds");
    byte[] stream=new byte[size],raw=new byte[rawSize];vectors.readFully(stream);vectors.readFully(raw);
    require(Arrays.equals(NativeTextureBank.decompressLzo(stream,rawSize),raw),"Independent LZO vector "+i);
    for(int n:new int[]{0,1,size-1}){final byte[] truncated=Arrays.copyOf(stream,n);rejected(()->NativeTextureBank.decompressLzo(truncated,rawSize),"Independent truncated LZO "+i+" "+n);}
   }
   require(vectors.read()==-1,"LZO vector end");
  }
  byte[] literals={21,10,20,30,40,17,0,0};
  require(Arrays.equals(NativeTextureBank.decompressLzo(literals,4),new byte[]{10,20,30,40}),"LZO literals");
  byte[] overlap={18,65,64,0,17,0,0};
  require(Arrays.equals(NativeTextureBank.decompressLzo(overlap,4),new byte[]{65,65,65,65}),"Overlapping LZO match");
  for(int n=0;n<literals.length;n++){final byte[] truncated=Arrays.copyOf(literals,n);rejected(()->NativeTextureBank.decompressLzo(truncated,4),"Truncated LZO "+n);}
  rejected(()->NativeTextureBank.decompressLzo(new byte[]{64,0,17,0,0},3),"LZO reference before output");
  rejected(()->NativeTextureBank.decompressLzo(literals,3),"LZO output overrun");
  rejected(()->NativeTextureBank.decompressLzo(literals,5),"LZO output underrun");
  rejected(()->NativeTextureBank.decompressLzo(join(literals,new byte[]{0}),4),"Trailing LZO data");
  rejected(()->NativeTextureBank.decompressLzo(new byte[]{0,0,0},4),"LZO extension overrun");
  rejected(()->NativeTextureBank.decompressLzo(literals,-1),"Negative LZO size");
  rejected(()->NativeTextureBank.decompressLzo(literals,4*1024*1024+1),"Oversized LZO output");
  Random random=new Random(0x10ba2026);
  for(int i=0;i<2000;i++) {
   byte[] garbage=new byte[random.nextInt(65)];random.nextBytes(garbage);
   try{byte[] decoded=NativeTextureBank.decompressLzo(garbage,64);require(decoded.length==64,"Bounded random LZO output");}catch(IOException expectedFailure){}
  }
  byte[] tail={(byte)200,(byte)201,(byte)202};byte[] expected=join(new byte[]{10,20,30,40},tail);
  byte[] framed=join(new byte[]{8,0},literals,tail);
  require(Arrays.equals(NativeTextureBank.decompressFable(framed,7),expected),"Fable raw nonzero tail");
  require(Arrays.equals(NativeTextureBank.decompressFable(join(new byte[]{(byte)255,(byte)255,8,0,0,0},literals,tail),7),expected),"Fable u32 length escape");
  require(Arrays.equals(NativeTextureBank.decompressFable(join(new byte[]{8,0},literals,new byte[]{8,0},literals,tail),11),join(new byte[]{10,20,30,40,10,20,30,40},tail)),"Multiple Fable chunks");
  require(Arrays.equals(NativeTextureBank.decompressFable(join(new byte[]{0,0,10,20,30,40},tail),7),expected),"Stored Fable chunk");
  for(int n=0;n<framed.length;n++){final byte[] truncated=Arrays.copyOf(framed,n);rejected(()->NativeTextureBank.decompressFable(truncated,7),"Truncated Fable framing "+n);}
  rejected(()->NativeTextureBank.decompressFable(framed,6),"Fable output overrun");
  rejected(()->NativeTextureBank.decompressFable(framed,8),"Fable output underrun");
  StringBuilder previews=new StringBuilder(),bases=new StringBuilder(),rawChecks=new StringBuilder();int count=0;
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(archive,ParcelFileDescriptor.MODE_READ_ONLY);RandomAccessFile file=new RandomAccessFile(archive,"r")) {
   for(TextureBank.Entry e:NativeTextureBank.index(fd.getFd())) {
    TextureBank.Image image=NativeTextureBank.load(fd.getFd(),e,512);previews.append(row(e,image));
    require(image.rgba.length==image.width*image.height*4,"Preview pixels "+e.name);
    TextureBank.Image base=NativeTextureBank.load(fd.getFd(),e,1024);bases.append(row(e,base));
    require(base.mip==0&&base.width==e.width&&base.height==e.height,"Base mip "+e.name);
    byte[] region=new byte[(int)e.compressedSize];file.seek(e.offset);file.readFully(region);
    byte[] pixels=NativeTextureBank.decompressFable(region,(int)e.rawSize);
    require(Arrays.equals(base.rgba,NativeTextureBank.decode(pixels,e.width,e.height,e.format)),"Base load versus decompression "+e.name);
    CRC32 crc=new CRC32();crc.update(pixels);rawChecks.append(e.name).append('\t').append(Long.toHexString(crc.getValue())).append('\n');
    count++;
   }
  }
  require(count==394,"All frontend textures including previous four skips");
  return new JSONObject().put("status","pass").put("checks",checks).put("random_streams",2000).put("independent_vectors",vectorCount).put("decoded_textures",count).put("base_mips",count).put("preview_checks_tsv",previews.toString()).put("base_checks_tsv",bases.toString()).put("raw_checks_tsv",rawChecks.toString());
 }
}
