package org.slopport.fable;
/** Resolved archive metadata, not an activated or rendered scene instance. */
public final class NativeMeshBinding {
 public final String bank,name;
 public final long id,offset,bytes;
 public final int kind;
 public NativeMeshBinding(String bank,String name,long id,int kind,long offset,long bytes){this.bank=bank;this.name=name;this.id=id;this.kind=kind;this.offset=offset;this.bytes=bytes;}
}
