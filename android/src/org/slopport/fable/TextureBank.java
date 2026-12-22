package org.slopport.fable;

import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.ArrayList;
import java.util.List;

/** AI-authored read-only GBANK reader. Wire-format reference: FableDecomp BIG.md / TEXTURE.md. */
public final class TextureBank {
    private static long unsigned(int value){return value&0xffffffffL;}
    public interface Source { long size() throws IOException; void read(long offset, byte[] into) throws IOException; }
    public static final class Entry {
        final byte[] descriptor;
        public final String name;
        public final long offset, length;
        public final int width, height, frameWidth, frameHeight, frames, format, mips;
        public final long rawSize, compressedSize;
        private Entry(String name, long offset, long length, byte[] info) throws IOException {
            if (info.length != 34) throw new IOException("Unsupported texture descriptor");
            descriptor=info.clone();
            ByteBuffer b = ByteBuffer.wrap(info).order(ByteOrder.LITTLE_ENDIAN);
            this.name=name; this.offset=offset; this.length=length;
            width=b.getShort(0)&65535; height=b.getShort(2)&65535;
            frameWidth=b.getShort(6)&65535; frameHeight=b.getShort(8)&65535;
            frames=b.getShort(10)&65535; format=b.getInt(12); mips=info[17]&255;
            rawSize=unsigned(b.getInt(20)); compressedSize=unsigned(b.getInt(24));
            if (width<1 || height<1 || width>4096 || height>4096 || frameWidth<1 || frameHeight<1 || frameWidth>width || frameHeight>height || mips<1 || mips>13 || compressedSize>length)
                throw new IOException("Invalid texture dimensions or mip range");
        }
    }
    public static final class Image {
        public final int width,height,mip;
        public final byte[] rgba;
        public final long bytesRead;
        Image(int width,int height,int mip,byte[] rgba,long bytesRead) {
            this.width=width;this.height=height;this.mip=mip;this.rgba=rgba;this.bytesRead=bytesRead;
        }
    }
    private static final class Cursor {
        final ByteBuffer b;
        Cursor(byte[] data) { b=ByteBuffer.wrap(data).order(ByteOrder.LITTLE_ENDIAN); }
        void need(int n) throws IOException { if(n<0 || n>b.remaining()) throw new IOException("Truncated BIGB metadata"); }
        long u32() throws IOException { need(4);return unsigned(b.getInt()); }
        byte[] bytes(int n) throws IOException { need(n);byte[] out=new byte[n];b.get(out);return out; }
        void skip(long n) throws IOException { if(n<0 || n>b.remaining())throw new IOException("Invalid metadata length");b.position(b.position()+(int)n); }
        String lp() throws IOException { long n=u32();if(n>65536)throw new IOException("Name too long");return ascii(bytes((int)n)); }
        String zero() throws IOException {
            StringBuilder s=new StringBuilder();
            while(true){need(1);int v=b.get()&255;if(v==0)return s.toString();if(s.length()>=65536)throw new IOException("Bank name too long");s.append(v>=32&&v<127?(char)v:'?');}
        }
    }
    private static String ascii(byte[] bytes) {
        StringBuilder s=new StringBuilder(bytes.length);
        for(byte v:bytes){int c=v&255;if(c!=0)s.append(c>=32&&c<127?(char)c:'?');}return s.toString();
    }
    private static byte[] read(Source source,long offset,long length,int cap) throws IOException {
        long size=source.size();
        if(offset<0 || length<0 || offset>size || length>size-offset || length>cap)throw new IOException("Invalid archive range");
        byte[] out=new byte[(int)length];source.read(offset,out);return out;
    }
    public static List<Entry> index(Source source) throws IOException {
        Cursor header=new Cursor(read(source,0,16,16));
        if(header.u32()!=0x42474942L || header.u32()!=100)throw new IOException("Expected BIGB v100");
        long footer=header.u32(),footerSize=header.u32();
        if(footer<16)throw new IOException("Invalid footer");
        Cursor directory=new Cursor(read(source,footer,footerSize,1024*1024));
        long banks=directory.u32();if(banks>1024)throw new IOException("Too many banks");
        List<Entry> entries=new ArrayList<>(); long total=0;
        for(int bank=0;bank<banks;bank++){
            String bankName=directory.zero();directory.u32();
            long count=directory.u32(),offset=directory.u32(),size=directory.u32(),align=directory.u32();
            total+=count;
            if(total>1000000 || offset<16 || offset>footer || size>footer-offset || align==0 || (align&(align-1))!=0)throw new IOException("Invalid bank range");
            if(!bankName.startsWith("GBANK_"))continue;
            if(count>20000)throw new IOException("Texture index entry limit");
            Cursor toc=new Cursor(read(source,offset,size,8*1024*1024));
            long stats=toc.u32();
            if(stats==42)toc.b.position(0);
            else {if(stats>=1000)throw new IOException("Invalid stats");long tally=0;for(int i=0;i<stats;i++){toc.u32();tally+=toc.u32();}if(tally!=count)throw new IOException("Stats mismatch");}
            for(int i=0;i<count;i++){
                if(toc.u32()!=42)throw new IOException("Invalid entry marker");
                toc.u32();toc.u32();long length=toc.u32(),payload=toc.u32();toc.u32();
                if(payload<16 || payload>footer || length>footer-payload)throw new IOException("Invalid payload");
                String name=toc.lp();toc.u32();long dependencies=toc.u32();
                if(dependencies>4096)throw new IOException("Too many dependencies");
                for(int j=0;j<dependencies;j++)toc.skip(toc.u32());
                long infoSize=toc.u32();if(infoSize!=34)throw new IOException("Unsupported GBANK entry");
                if(entries.size()>=20000)throw new IOException("Texture index entry limit");
                entries.add(new Entry(name,payload,length,toc.bytes(34)));
            }
            if(toc.b.hasRemaining())throw new IOException("Unexpected TOC bytes");
        }
        if(directory.b.hasRemaining())throw new IOException("Unexpected directory bytes");
        return entries;
    }
    private static int mipBytes(int w,int h,int format) throws IOException {
        if(format==1)return w*h*4;
        if(format==31 || format==32)return ((w+3)/4)*((h+3)/4)*(format==31?8:16);
        throw new IOException("Unsupported pixel format: "+format);
    }
    /** Choose a bounded, raw retail mip. Compressed mip 0 stays untouched. */
    public static Image load(Source source,Entry entry,int maxDimension) throws IOException {
        if(maxDimension<4 || maxDimension>1024)throw new IOException("Invalid preview size");
        if(entry.frames!=1)throw new IOException("Multi-frame texture not supported yet");
        if(entry.rawSize!=mipBytes(entry.width,entry.height,entry.format))throw new IOException("Unsupported frame stride");
        int mip=0,w=entry.width,h=entry.height;long relative=0;
        if(entry.compressedSize!=0){relative=entry.compressedSize;mip=1;w=Math.max(1,w/2);h=Math.max(1,h/2);}
        while(mip<entry.mips && Math.max(w,h)>maxDimension){relative+=mipBytes(w,h,entry.format);w=Math.max(1,w/2);h=Math.max(1,h/2);mip++;}
        if(mip>=entry.mips || Math.max(w,h)>maxDimension)throw new IOException("No usable raw mip");
        int length=mipBytes(w,h,entry.format);
        if(relative>entry.length || length>entry.length-relative)throw new IOException("Mip outside entry");
        byte[] pixels=read(source,entry.offset+relative,length,4*1024*1024);
        return new Image(w,h,mip,decode(pixels,w,h,entry.format),length);
    }
    private static int u16(byte[] b,int o){return (b[o]&255)|((b[o+1]&255)<<8);}
    private static int rgb565(int c){int r=(c>>11)&31,g=(c>>5)&63,b=c&31;return 0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<2)|(g>>4))<<8)|((b<<3)|(b>>2));}
    private static int mix(int a,int b,int wa,int wb,int div){int r=(((a>>16)&255)*wa+((b>>16)&255)*wb)/div,g=(((a>>8)&255)*wa+((b>>8)&255)*wb)/div,bl=((a&255)*wa+(b&255)*wb)/div;return 0xff000000|(r<<16)|(g<<8)|bl;}
    private static void put(byte[] out,int offset,int argb){out[offset]=(byte)(argb>>16);out[offset+1]=(byte)(argb>>8);out[offset+2]=(byte)argb;out[offset+3]=(byte)(argb>>>24);}
    public static byte[] decode(byte[] data,int width,int height,int format) throws IOException {
        if(width<1 || height<1 || width>1024 || height>1024 || data.length!=mipBytes(width,height,format))throw new IOException("Invalid pixel buffer");
        byte[] out=new byte[width*height*4];
        if(format==1){for(int i=0;i<data.length;i+=4){out[i]=data[i+2];out[i+1]=data[i+1];out[i+2]=data[i];out[i+3]=data[i+3];}return out;}
        int[] colours=new int[4];int blockBytes=format==31?8:16,at=0;
        for(int by=0;by<height;by+=4)for(int bx=0;bx<width;bx+=4){
            int colourAt=at+(format==32?8:0),c0=u16(data,colourAt),c1=u16(data,colourAt+2);
            colours[0]=rgb565(c0);colours[1]=rgb565(c1);
            if(format==32 || c0>c1){colours[2]=mix(colours[0],colours[1],2,1,3);colours[3]=mix(colours[0],colours[1],1,2,3);}
            else {colours[2]=mix(colours[0],colours[1],1,1,2);colours[3]=0;}
            for(int y=0;y<4;y++)for(int x=0;x<4;x++){
                int pixel=y*4+x,index=((data[colourAt+4+y]&255)>>(x*2))&3,argb=colours[index];
                if(format==32){int alpha=(((data[at+pixel/2]&255)>>((pixel&1)*4))&15)*17;argb=(argb&0xffffff)|(alpha<<24);}
                if(bx+x<width && by+y<height)put(out,((by+y)*width+bx+x)*4,argb);
            }
            at+=blockBytes;
        }
        return out;
    }
}
