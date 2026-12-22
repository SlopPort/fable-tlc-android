package org.slopport.fable;
/** Data read from the user's definitions; indices retain their separate meanings. */
public final class NativeDefinitionRecord {
 public final String name,type;
 public final int globalIndex;
 public final long classIndex;
 public final byte[] payload;
 public NativeDefinitionRecord(String name,String type,int globalIndex,long classIndex,byte[] payload){this.name=name;this.type=type;this.globalIndex=globalIndex;this.classIndex=classIndex;this.payload=payload;}
}
