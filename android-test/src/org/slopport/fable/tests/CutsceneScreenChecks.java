package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import android.graphics.*;
import java.io.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneScreenChecks extends Instrumentation {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-screen-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");int actions=0;
  for(int s=0;s<cases.length();s++){
   JSONObject c=cases.getJSONObject(s);CutsceneScreenFade fade=new CutsceneScreenFade((argb,coverage)->{},c.getBoolean("allow"));JSONArray steps=c.getJSONArray("steps");
   for(int a=0;a<steps.length();a++){
    int accepted=-1;
    switch(a){case 0:accepted=(c.getBoolean("black")?fade.requestBlack((float)c.getDouble("first"),(float)c.getDouble("second")):fade.request((float)c.getDouble("first"),(float)c.getDouble("second"),0xff000000))?1:0;break;
     case 1:case 7:fade.advance(0);break;case 2:case 3:fade.advance(.25f);break;
     case 4:accepted=fade.request(.25f,.75f,0xffffffff)?1:0;break;
     case 5:case 10:case 13:case 15:fade.advance(1);break;
     case 6:case 11:case 14:fade.fadeIn();break;case 8:fade.advance(.1f);break;case 9:fade.advance(.5f);break;
     case 12:accepted=fade.request(.25f,.25f,0xff984f00)?1:0;break;
    }
    JSONObject expected=steps.getJSONObject(a);check(accepted==expected.getInt("accepted"),"Original request gate differs");JSONArray state=expected.getJSONArray("state");int[] actual=fade.state();check(state.length()==actual.length,"State shape differs");
    for(int k=0;k<actual.length;k++)check(actual[k]==(int)state.getLong(k),"Original fade state differs: "+s+"/"+a+"/"+k);actions++;
   }
  }
  CutscenePump.Host host=new CutscenePump.Host(){public void scriptFrame(){}public void sound(int tc){}public boolean skipped(){return false;}};
  CutsceneScreenFade routed=new CutsceneScreenFade((argb,coverage)->{},false);
  try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{"CameraPause FALSE","FadeOut","FadeOut .25,.75,white,override","FadeIn"},host,routed)){
   check(stream.cameraPauseEnabled(),"Wrong initial CameraPause");for(int i=0;i<32&&stream.advance()!=CutsceneCommandStream.State.DONE;i++){}
   check(stream.lineIndex()==4&&!stream.cameraPauseEnabled(),"Command routing incomplete");int[] state=routed.state();check(state[2]==1&&state[3]==Float.floatToIntBits(.5f)&&state[7]==0xff000000,"Defaults or active request rejection differ");
  }
  String[] names={"black","BLACK","white","red","fire","unknown"," white "};int[] colors={0xff000000,0xff000000,0xffffffff,0xffff0000,0xff984f00,0xff000000,0xff000000};
  for(int i=0;i<names.length;i++){CutsceneScreenFade fade=new CutsceneScreenFade((argb,coverage)->{},true);try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{"FadeOut 0,0,'"+names[i]+"'"},host,fade)){for(int n=0;n<8&&stream.advance()!=CutsceneCommandStream.State.DONE;n++){}check(fade.state()[7]==colors[i],"Script color differs");}}
  final int[] pixels=new int[3];runOnMainSync(()->{CutsceneFadeView view=new CutsceneFadeView(getTargetContext());view.layout(0,0,8,8);Bitmap image=Bitmap.createBitmap(8,8,Bitmap.Config.ARGB_8888);Canvas canvas=new Canvas(image);
   image.eraseColor(Color.GREEN);view.show(Color.BLACK,0);view.draw(canvas);pixels[0]=image.getPixel(3,3);
   view.show(Color.BLACK,1);view.draw(canvas);pixels[1]=image.getPixel(3,3);
   view.show(Color.WHITE,1);view.draw(canvas);pixels[2]=image.getPixel(3,3);image.recycle();});
  check(pixels[0]==Color.GREEN&&pixels[1]==Color.BLACK&&pixels[2]==Color.WHITE,"Overlay pixels differ");
  int rejected=0;for(float bad:new float[]{Float.NaN,Float.POSITIVE_INFINITY,-1}){try{routed.advance(bad);}catch(IllegalArgumentException expected){rejected++;}}check(rejected==3,"Invalid deltas accepted");
  result.putString("report",new JSONObject().put("status","pass").put("sequences",cases.length()).put("state_observations",actions).put("colors",names.length).put("overlay_pixels",3).put("invalid_deltas",rejected).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
