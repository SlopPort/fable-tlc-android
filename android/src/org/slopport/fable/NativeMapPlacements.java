package org.slopport.fable;
/** One selected WLD map and its archive-loaded records, without activation. */
public final class NativeMapPlacements {
 public final String report;
 /** Column-major matrices for oriented records, in source order. */
 public final float[] matrices;
 public NativeMapPlacements(String report,float[] matrices){this.report=report;this.matrices=matrices;}
}
