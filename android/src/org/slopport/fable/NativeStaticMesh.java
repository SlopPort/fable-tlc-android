package org.slopport.fable;
/** Runtime-decoded LOD0 geometry; indices address the flattened XYZ vertex array. */
public final class NativeStaticMesh {
 public final float[] positions;
 public final int[] indices;
 public final float[] uv;
 public final float[] normals;
 /** Present tangent float4 records, grouped by primitive_tangent_vertices in report. */
 public final float[] tangents;
 public final int[] triangleMaterials;
 public final String report;
 public NativeStaticMesh(float[] positions,int[] indices,float[] uv,int[] triangleMaterials,float[] normals,float[] tangents,String report){this.positions=positions;this.indices=indices;this.uv=uv;this.triangleMaterials=triangleMaterials;this.normals=normals;this.tangents=tangents;this.report=report;}
}
