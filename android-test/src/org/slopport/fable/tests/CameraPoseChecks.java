package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCutscene;
final class CameraPoseChecks {
 static int run(Context context)throws Exception{
  ArrayList<float[]> results=new ArrayList<>();ArrayList<Integer> flags=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-pose-inputs.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");float[] input=new float[47];for(int i=0;i<47;i++)input[i]=Float.intBitsToFloat((int)Long.parseLong(columns[i+2]));int flag=Integer.parseInt(columns[0]),options=Integer.parseInt(columns[1]);
    results.add(NativeCutscene.cameraPose(Arrays.copyOfRange(input,0,38),flag,Arrays.copyOfRange(input,38,41),(options&1)!=0?Arrays.copyOfRange(input,41,44):null,(options&2)!=0?Arrays.copyOfRange(input,44,47):null));flags.add(flag);
   }
  }
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-pose-reference.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]),flag=flags.get(index);float[] actual=results.get(index);
    for(int i=0;i<15;i++){int bits=(int)Long.parseLong(columns[i+2]);float expected=Float.intBitsToFloat(bits),value=actual[i];boolean exact=i<3||(flag&128)==0||(i>=9&&(flag&64)==0);
     if(!Float.isFinite(value)||!Float.isFinite(expected)||(exact?Float.floatToRawIntBits(value)!=bits:Math.abs(value-expected)>0.00005f))throw new AssertionError("Camera pose mismatch "+index+"/"+columns[1]+"/"+i+": "+value+" vs "+expected);
    }observations++;
   }
  }
  if(observations!=2132||results.size()!=1066)throw new AssertionError("Camera pose corpus coverage");
  return observations;
 }
}
