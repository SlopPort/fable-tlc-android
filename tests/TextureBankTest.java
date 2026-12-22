import org.slopport.fable.TextureBank;
import java.io.*;
import java.util.*;
import java.util.zip.CRC32;

public final class TextureBankTest {
    private static void require(boolean ok,String reason){if(!ok)throw new AssertionError(reason);}
    private static int channel(byte[] b,int n){return b[n]&255;}
    private static void selftest() throws Exception {
        byte[] bgra={10,20,30,40};byte[] rgba=TextureBank.decode(bgra,1,1,1);
        require(Arrays.equals(rgba,new byte[]{30,20,10,40}),"BGRA channels");
        byte[] dxt1={(byte)0, (byte)0xf8, (byte)0xe0,7,0,0,0,0};
        rgba=TextureBank.decode(dxt1,4,4,31);require(channel(rgba,0)==255 && channel(rgba,1)==0 && channel(rgba,3)==255,"DXT1 endpoint");
        Arrays.fill(dxt1,4,8,(byte)0xaa);rgba=TextureBank.decode(dxt1,4,4,31);
        require(channel(rgba,0)==170 && channel(rgba,1)==85,"DXT1 interpolated palette");
        byte[] transparent={0,0,(byte)255,(byte)255,(byte)255,(byte)255,(byte)255,(byte)255};
        rgba=TextureBank.decode(transparent,3,2,31);require(rgba.length==24 && channel(rgba,3)==0,"DXT1 transparency and partial block");
        byte[] dxt3=new byte[16];Arrays.fill(dxt3,0,8,(byte)0x10);dxt3[8]=31;
        rgba=TextureBank.decode(dxt3,4,4,32);require(channel(rgba,2)==255 && channel(rgba,3)==0 && channel(rgba,7)==17,"DXT3 alpha nibble order");
        Arrays.fill(dxt3,12,16,(byte)255);rgba=TextureBank.decode(dxt3,4,4,32);
        require(channel(rgba,2)>0,"DXT3 four-colour mode when c0 <= c1");
        boolean rejected=false;try{TextureBank.decode(new byte[7],4,4,31);}catch(IOException e){rejected=true;}
        require(rejected,"Truncated block must fail");
        for(int length:new int[]{0,15,16}) {
            final byte[] archive=new byte[length];
            TextureBank.Source broken=new TextureBank.Source(){
                public long size(){return archive.length;}
                public void read(long offset,byte[] into)throws IOException{if(offset<0||offset+into.length>archive.length)throw new IOException("EOF");System.arraycopy(archive,(int)offset,into,0,into.length);}
            };
            rejected=false;try{TextureBank.index(broken);}catch(IOException e){rejected=true;}
            require(rejected,"Malformed archive header must fail");
        }
        byte[] oversized={66,73,71,66,100,0,0,0,16,0,0,0,(byte)255,(byte)255,(byte)255,127};
        TextureBank.Source hostile=new TextureBank.Source(){
            public long size(){return Long.MAX_VALUE;}
            public void read(long offset,byte[] into)throws IOException{if(offset!=0||into.length!=16)throw new AssertionError("Oversized footer read attempted");System.arraycopy(oversized,0,into,0,16);}
        };
        rejected=false;try{TextureBank.index(hostile);}catch(IOException e){rejected=true;}
        require(rejected,"Oversized footer rejected before allocation or read");
        System.err.println("PASS: 7 pixel decoding and 4 malformed archive checks");
    }
    public static void main(String[] args)throws Exception {
        selftest();if(args.length==0)return;
        try(RandomAccessFile f=new RandomAccessFile(args[0],"r")){
            TextureBank.Source source=new TextureBank.Source(){
                public long size()throws IOException{return f.length();}
                public void read(long offset,byte[] into)throws IOException{f.seek(offset);f.readFully(into);}
            };
            List<TextureBank.Entry> entries=TextureBank.index(source);
            require(entries.size()==394,"Retail frontend entry count");
            for(TextureBank.Entry e:entries){
                try{
                    TextureBank.Image image=TextureBank.load(source,e,512);CRC32 crc=new CRC32();crc.update(image.rgba);
                    System.out.println(e.name+"\t"+image.width+"\t"+image.height+"\t"+image.mip+"\t"+Long.toHexString(crc.getValue()));
                }catch(IOException unsupported){System.err.println("SKIP "+e.name+": "+unsupported.getMessage());}
            }
        }
    }
}
