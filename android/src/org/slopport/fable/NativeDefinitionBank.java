package org.slopport.fable;
import java.io.IOException;
/** Bounded definition access; expected class is required, without type fallback. */
public final class NativeDefinitionBank {
 static {System.loadLibrary("slopport");}
 public static native NativeDefinitionRecord named(int namesFd,int gameFd,String name,String expectedClass)throws IOException;
 /** Global table ordinal, including anonymous records; not a class-local index. */
 public static native NativeDefinitionRecord indexed(int namesFd,int gameFd,int globalIndex,String expectedClass)throws IOException;
 public static native NativeMeshBinding namedStaticObjectMesh(int namesFd,int gameFd,int graphicsFd,String name,String bank)throws IOException;
 private NativeDefinitionBank(){}
 /** Strict OBJECT fields as JSON. Template/null prefixes are not yet supported. */
 public static native String objectParameters(byte[] payload)throws IOException;
 /** Resolve a named OBJECT and interpret its parameters from user files. */
 public static native String namedObjectParameters(int namesFd,int gameFd,String name)throws IOException;
}
