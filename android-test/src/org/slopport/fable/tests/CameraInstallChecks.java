package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.*;
final class CameraInstallChecks {
 static int run(Context context)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-install-inputs.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");boolean present=Integer.parseInt(columns[0])!=0;int flags=Integer.parseInt(columns[1]),type=Integer.parseInt(columns[2]);int[] view=new int[14];for(int i=0;i<14;i++)view[i]=word(columns[i+3]);float[] eye=new float[3],target=new float[3];for(int i=0;i<3;i++){eye[i]=number(columns[i+17]);target[i]=number(columns[i+20]);}int fov=word(columns[23]);float roll=number(columns[24]),measure=number(columns[25]);
   int[] before=view.clone();NativeCameraShot shot=NativeCameraView.stageShot(view,eye,target,fov,roll,present,flags,type,measure);if(!Arrays.equals(view,before)||!Arrays.equals(shot.savedView(),before)||!Arrays.equals(shot.currentView(),shot.historyView()))throw new AssertionError("Shot history/input semantics");int[] actual=shot.words();actual[0]^=1;if(shot.words()[0]!=shot.currentView()[0])throw new AssertionError("Shared shot words");results.add(shot.words());
   float[] vectors=new float[12];System.arraycopy(target,0,vectors,0,3);System.arraycopy(target,0,vectors,3,3);System.arraycopy(eye,0,vectors,6,3);System.arraycopy(eye,0,vectors,9,3);
   boolean finite=true;for(float x:vectors)finite&=Float.isFinite(x);if(finite){NativeCameraController controller=new NativeCameraController(vectors,100,0,Float.intBitsToFloat(fov),true);int[] state=controller.stateWords();NativeCameraShot combined=controller.stageShot(view,100,roll,present,flags,type,measure);if(!Arrays.equals(combined.words(),shot.words())||!Arrays.equals(controller.stateWords(),state))throw new AssertionError("Controller/shot composition");}
  }}
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-install-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<47;i++){int bits=word(columns[i+2]);boolean computed=actual[42]!=0&&((i>=3&&i<9)||(i>=17&&i<23));float value=Float.intBitsToFloat(actual[i]),expected=Float.intBitsToFloat(bits);boolean equal=actual[i]==bits||(computed&&((Float.isNaN(value)&&Float.isNaN(expected))||(Float.isFinite(value)&&Float.isFinite(expected)&&Math.abs(value-expected)<=1e-12f)));if(!equal)throw new AssertionError("Shot value "+index+"/"+columns[1]+"/"+i);}observations++;}}
  if(observations!=4096||results.size()!=2048)throw new AssertionError("Shot coverage");return observations;
 }
 private static int word(String value){return (int)Long.parseLong(value);}
 private static float number(String value){return Float.intBitsToFloat(word(value));}
}
