package org.slopport.fable;
import android.content.Context;
import android.graphics.Canvas;
import android.view.View;

/** Android world overlay. UI/HUD ordering is chosen by its containing activity. */
public final class CutsceneFadeView extends View implements CutsceneScreenFade.Surface {
 private int tint;
 public CutsceneFadeView(Context context){super(context);setClickable(false);setFocusable(false);}
 @Override public synchronized void show(int argb,float coverage){
  if(!Float.isFinite(coverage))throw new IllegalArgumentException("Nonfinite fade coverage");
  int alpha=Math.round(((argb>>>24)&255)*Math.max(0,Math.min(1,coverage)));tint=(argb&0xffffff)|(alpha<<24);postInvalidate();
 }
 @Override protected synchronized void onDraw(Canvas canvas){super.onDraw(canvas);canvas.drawColor(tint);}
}
