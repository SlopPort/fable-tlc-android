package org.slopport.fable;
import java.io.IOException;

/** Read-only bounded entry access for the world archive, without bulk extraction. */
public final class NativeWorldBank {
 static {System.loadLibrary("slopport");}
 /** Resolve a named OBJECT in an explicit bank and decode its exact LOD0 entry. */
 public static native NativeStaticMesh loadStaticObject(int namesFd,int gameFd,int graphicsFd,String definition,String bank)throws java.io.IOException;
 public static native String[] index(int fd)throws IOException;
 public static native byte[] read(int fd,String archiveName)throws IOException;
 /** Validates LEV framing and returns metadata; cell and nav payloads stay opaque. */
 public static native String inspectLevel(byte[] bytes)throws IOException;
 public static native float[] terrainHeights(byte[] bytes)throws IOException;
 public static native String terrainChunks(byte[] bytes)throws IOException;
 public static native NativeStaticMesh staticMesh(int fd,String name)throws IOException;
 public static native NativeStaticMesh decodeStaticMesh(byte[] lod0,String name)throws IOException;
 /** Serialized records retain their sections; this does not activate entities. */
 public static native String placements(byte[] tng)throws IOException;
 /** Oriented records only, column-major matrices; appearance scale is explicit. */
 public static native float[] placementMatrices(byte[] tng,float[] mapOrigin,float appearanceScale)throws IOException;
 /** Map coordinates and region map references; does not activate quests or regions. */
 public static native String worldLayout(byte[] wld)throws IOException;
 /** Resolves the full level path in WLD before constructing placement matrices. */
 public static native float[] worldPlacementMatrices(byte[] wld,byte[] tng,String levelName,float appearanceScale)throws IOException;
 /** Resolves one WLD map and reads its TNG from WAD; preserves the borrowed fd. */
 public static native NativeMapPlacements loadMapPlacements(int wadFd,byte[] wld,String levelName,float appearanceScale)throws IOException;
 private NativeWorldBank(){}
}
