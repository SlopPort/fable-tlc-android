package org.slopport.fable;
import java.io.IOException;
import java.util.Arrays;
import java.util.List;

/** JNI texture reader. Native failures propagate; no silent Java fallback. */
public final class NativeTextureBank {
 public static final boolean AVAILABLE;
 static {boolean loaded=false;try{System.loadLibrary("slopport");loaded=true;}catch(UnsatisfiedLinkError e){android.util.Log.w("SlopPort","Native textures unavailable",e);}AVAILABLE=loaded;}
 private static native TextureBank.Entry[] indexNative(int fd) throws IOException;
 private static native TextureBank.Image loadNative(int fd,long offset,long length,byte[] descriptor,int maxDimension,boolean compressedBase) throws IOException;
 /** Mesh material texture lookup in GBANK_MAIN_PC, ignoring colliding GUI IDs. */
 public static native String environmentPolicy(int namesFd,int gameFd) throws IOException;
 public static native byte[] lightingPixels(byte[] tga) throws IOException;
 public static native float[] lightingRow(byte[] tga,int row) throws IOException;
 public static native byte[] worldPixels(int fd,int id) throws IOException;
 public static native byte[] decode(byte[] bytes,int width,int height,int format) throws IOException;
 public static native byte[] decompressLzo(byte[] bytes,int expectedSize) throws IOException;
 public static native byte[] decompressFable(byte[] bytes,int expectedSize) throws IOException;
 public static List<TextureBank.Entry> index(int fd) throws IOException {return Arrays.asList(indexNative(fd));}
 public static TextureBank.Image load(int fd,TextureBank.Entry entry,int maxDimension) throws IOException {
  return loadNative(fd,entry.offset,entry.length,entry.descriptor,maxDimension,true);
 }
 /** Raw mip mode retained for byte comparison against the independent Java reader. */
 public static TextureBank.Image loadRaw(int fd,TextureBank.Entry entry,int maxDimension) throws IOException {
  return loadNative(fd,entry.offset,entry.length,entry.descriptor,maxDimension,false);
 }
 private NativeTextureBank() {}
}
