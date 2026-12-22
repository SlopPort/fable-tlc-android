package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCameraController;
final class CameraConfigChecks {
 static int run(Context context)throws Exception{
  ArrayList<String[]> inputs=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-config-inputs.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null)inputs.add(line.trim().split("\\s+"));}
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-config-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]),precision=Integer.parseInt(columns[1]);String[] source=inputs.get(index);
   int[] actual=NativeCameraController.configuration(number(source[0]),number(source[1]),number(source[2]),Integer.parseInt(source[3]),precision);
   if(actual.length!=2||actual[0]!=Integer.parseInt(columns[2])||actual[1]!=(int)Long.parseLong(columns[3]))throw new AssertionError("Camera configuration "+index+"/"+precision);
   observations++;
  }}
  if(inputs.size()!=4096||observations!=8192)throw new AssertionError("Camera configuration coverage");return observations;
 }
 private static float number(String word){return Float.intBitsToFloat((int)Long.parseLong(word));}
}
