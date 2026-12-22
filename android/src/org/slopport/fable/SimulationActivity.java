package org.slopport.fable;
import android.app.Activity;
import android.os.Bundle;
import android.view.Choreographer;
import android.view.View;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.widget.*;
import java.util.Locale;

/** Visible synthetic movement only; scene geometry is a later milestone. */
public final class SimulationActivity extends Activity implements Choreographer.FrameCallback {
 private NativeSimulation simulation;
 private TextView status;
 private MotionView motion;
 private boolean running;
 private int fps=60;
 private long nextFrame;
 private volatile long completedFrames;
 private volatile double[] lastState;
 private volatile RuntimeMetrics metrics=new RuntimeMetrics();
 private long nextStatus;
 public org.json.JSONObject metricsSnapshot()throws org.json.JSONException{return metrics.snapshot().put("selected_fps",fps).put("interval_kind","presentation_callback");}
 @Override public void onCreate(Bundle state){
  super.onCreate(state);simulation=new NativeSimulation();
  LinearLayout layout=new LinearLayout(this);layout.setOrientation(1);layout.setPadding(24,24,24,24);
  TextView title=new TextView(this);title.setText("Próba ruchu / stały krok 60 Hz");title.setTextSize(24);layout.addView(title);
  TextView note=new TextView(this);note.setText("Ruch testowy, bez świata gry. Zmiana 30/60 FPS powinna zachować prędkość punktu.");layout.addView(note);
  LinearLayout controls=new LinearLayout(this);
  for(int rate:new int[]{30,60}){Button button=new Button(this);button.setText(rate+" FPS");button.setOnClickListener(v->{fps=rate;nextFrame=0;nextStatus=0;metrics=new RuntimeMetrics();});controls.addView(button);}
  layout.addView(controls);status=new TextView(this);layout.addView(status);
  motion=new MotionView();layout.addView(motion,new LinearLayout.LayoutParams(-1,0,1));setContentView(layout);
 }
 @Override protected void onResume(){super.onResume();simulation.resetClock();nextFrame=0;running=true;Choreographer.getInstance().postFrameCallback(this);}
 @Override protected void onPause(){running=false;Choreographer.getInstance().removeFrameCallback(this);simulation.resetClock();metrics.pause();super.onPause();}
 @Override protected void onDestroy(){simulation.close();super.onDestroy();}
 @Override public void doFrame(long now){
  if(!running)return;
  try{
   if(nextFrame==0||now>=nextFrame){
    long begin=System.nanoTime(),cpu=android.os.Debug.threadCpuTimeNanos();
    double[] state=simulation.frame(now);motion.position=state[8];lastState=state;completedFrames++;motion.invalidate();
    if(now>=nextStatus){status.setText(String.format(Locale.ROOT,"Limit: %d FPS\nCzas symulacji: %.2f s\nPozycja: %.3f / %.3f / %.3f\nPominięte kroki: %.0f",fps,state[0]/60,state[1],state[2],state[3],state[6]));nextStatus=now+250000000L;}
    long interval=1000000000L/fps;
    if(nextFrame==0)nextFrame=now+interval;else nextFrame+=(1+(now-nextFrame)/interval)*interval;
    metrics.frame(now,System.nanoTime()-begin,android.os.Debug.threadCpuTimeNanos()-cpu);
   }
   Choreographer.getInstance().postFrameCallback(this);
  }catch(RuntimeException error){running=false;status.setText("Próba zatrzymana: "+error.getMessage());}
 }
 private final class MotionView extends View {
  private final Paint paint=new Paint(3);double position;
  private volatile long completedDraws;
  MotionView(){super(SimulationActivity.this);}
  @Override protected void onDraw(Canvas canvas){
   canvas.drawColor(0xff18222e);paint.setColor(0xffe5bd69);
   float width=Math.max(1,getWidth()-40);float x=20+(float)((position%30)/30)*width;
   canvas.drawCircle(x,getHeight()/2f,14,paint);
   completedDraws++;
  }
 }
}
