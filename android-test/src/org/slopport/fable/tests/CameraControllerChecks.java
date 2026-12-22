package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCameraController;
final class CameraControllerChecks {
 static int[] run(Context context)throws Exception{
  ArrayList<ArrayList<int[]>> cases=new ArrayList<>(),resets=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-controller-inputs.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int now=Integer.parseInt(columns[0]),duration=Integer.parseInt(columns[1]),count=Integer.parseInt(columns[4]);float[] vectors=new float[12];for(int i=0;i<12;i++)vectors[i]=number(columns[i+5]);
    NativeCameraController controller=new NativeCameraController(vectors,now,duration,number(columns[3]),Integer.parseInt(columns[2])!=0);int[] initial=controller.stateWords();if(initial[12]!=now+duration||initial[14]!=(duration<=0?1:0))throw new AssertionError("Controller initialization metadata");initial[12]=0;if(controller.stateWords()[12]!=now+duration)throw new AssertionError("Shared controller state");
    ArrayList<int[]> steps=new ArrayList<>(),resetSteps=new ArrayList<>();for(int k=0;k<count;k++){int offset=17+k*8,time=Integer.parseInt(columns[offset]),mode=Integer.parseInt(columns[offset+1]);float[] eye=new float[3],subject=new float[3];for(int i=0;i<3;i++){eye[i]=number(columns[offset+2+i]);subject[i]=number(columns[offset+5+i]);}
     NativeCameraController.Frame frame=controller.step(eye,time,mode==1?subject:null);int[] state=controller.stateWords(),result=new int[20];System.arraycopy(state,0,result,0,12);for(int i=0;i<3;i++){result[12+i]=Float.floatToRawIntBits(frame.eye()[i]);result[15+i]=Float.floatToRawIntBits(frame.target()[i]);}result[18]=Float.floatToRawIntBits(frame.fov);result[19]=frame.finished?1:0;steps.add(result);
     NativeCameraController.Frame reset=controller.resetOwner(time);if(!Arrays.equals(state,controller.stateWords())||reset.finished!=frame.finished)throw new AssertionError("Owner reset changed controller/deadline");
     int[] resetBits=new int[7];for(int i=0;i<3;i++){resetBits[i]=Float.floatToRawIntBits(reset.eye()[i]);resetBits[3+i]=Float.floatToRawIntBits(reset.target()[i]);}resetBits[6]=Float.floatToRawIntBits(reset.fov);resetSteps.add(resetBits);
     float[] detached=reset.eye();detached[0]=Float.NaN;if(Float.floatToRawIntBits(reset.eye()[0])!=resetBits[0])throw new AssertionError("Shared reset frame array");
    }cases.add(steps);resets.add(resetSteps);
   }
  }
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-controller-reference.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]),tick=Integer.parseInt(columns[2]);int[] actual=cases.get(index).get(tick);
    for(int i=0;i<20;i++){int bits=(int)Long.parseLong(columns[3+i]);if(i==19){if(actual[i]!=bits)throw new AssertionError("Controller completion boundary "+index+"/"+tick);}else{float value=Float.intBitsToFloat(actual[i]),expected=Float.intBitsToFloat(bits);if(!Float.isFinite(value)||!Float.isFinite(expected)||(i==18?actual[i]!=bits:Math.abs(value-expected)>0.00002f))throw new AssertionError("Controller value "+index+"/"+columns[1]+"/"+tick+"/"+i);}}
    observations++;
   }
  }
  if(cases.size()!=256||observations!=6144)throw new AssertionError("Controller corpus coverage");int resetObservations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-reset-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]),tick=Integer.parseInt(columns[2]);int[] actual=resets.get(index).get(tick);for(int i=0;i<7;i++)if(actual[i]!=(int)Long.parseLong(columns[3+i]))throw new AssertionError("Owner reset bits "+index+"/"+columns[1]+"/"+tick+"/"+i);resetObservations++;}}
  if(resetObservations!=6144)throw new AssertionError("Owner reset coverage");return new int[]{observations,resetObservations};
 }
 private static float number(String word){return Float.intBitsToFloat((int)Long.parseLong(word));}
}
