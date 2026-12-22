package org.slopport.fable;
import android.app.Activity;
import android.content.res.ColorStateList;
import android.graphics.*;
import android.graphics.drawable.*;
import android.os.ParcelFileDescriptor;
import android.view.View;
import android.widget.*;
import java.io.File;
import java.nio.ByteBuffer;
import java.util.*;

/** Step 294: menu theme made of the game's own GUI sprites, read at run time from the player's frontend.big / textures.big.
 * The APK contains none of them. Without the files (or on an error) the plain Android widgets stay. */
final class FableUi {
 static final int INK=0xFF2A1C0C;
 private static final String G="GRAPHIC_INVENTORY_",H="HUD_HEALTH_BAR_";
 private static final List<String> FRONT=Arrays.asList("FRONTEND_BACKDROP_01","FRONTEND_TITLE_01_SPRITE","FRONTEND_TITLE_02_SPRITE","FRONTEND_BUTTON_L_SPRITE","FRONTEND_BUTTON_M_SPRITE","FRONTEND_BUTTON_R_SPRITE",
  "FE_BUTTON_ON_L","FE_BUTTON_ON_M","FE_BUTTON_ON_R","FE_BUTTON_OFF_L","FE_BUTTON_OFF_M","FE_BUTTON_OFF_R");
 private static final List<String> MAIN=Arrays.asList(G+"BACKGROUND_TL",G+"BACKGROUND_TC",G+"BACKGROUND_TR",G+"BACKGROUND_BL",G+"BACKGROUND_BC",G+"BACKGROUND_BR",G+"BANNER_L",G+"BANNER_C",G+"BANNER_R",
  G+"MAIN_MENU_BUTTON_L",G+"MAIN_MENU_BUTTON_C",G+"MAIN_MENU_BUTTON_R",G+"OPTION_BUTTON_L_OFF",G+"OPTION_BUTTON_C_OFF",G+"OPTION_BUTTON_R_OFF",
  H+"RING",H+"HEART",H+"MIDDLE",H+"END",H+"HEALTH_SEGMENT","HUD_EXP_RING_GENERAL","HUD_EXP_RING_STRENGTH","HUD_EXP_RING_SKILL","HUD_EXP_RING_WILL","HUD_STATBOX_MORALITY_GOOD","HUD_STATBOX_MORALITY_NEUTRAL","HUD_STATBOX_MORALITY_EVIL",H+"STAMINA_SEGMENT","SPRITE_LIGHTNING_TRAIL_01","SPRITE_LIGHTNING_GLOW_01","SPRITE_FLAME_BUNCH_02","SPRITE_FLAME_BUNCH_03","SPRITE_FIRE_GLOW_01","SPRITE_PALE_PARTICLE_SWHIRL_01","SPRITE_WATER_VAPOUR_01","SPRITE_FLAME_TRAIL_01","SPRITE_RAINBOW_EFFECT_02","SPRITE_WEAPON_FLARECIRCLE_01","SPRITE_LAMP_GLOW_01","SPRITE_PALE_FLASH_01","SPRITE_DUST_02","SPRITE_WEAPON_HIT_03","SPRITE_WEAPON_SMALLGLOW_01","SPRITE_FLY","SPRITE_BUTTERFLY_FLYING_01","SPRITE_BUTTERFLY_FLYING_02");
 /** Step 326: icon of a touch button by its label; the spell icons are the game's own (HUD_ICON_*). */
 private static final String[][] TOUCH={{"Porozmawiaj","SPEAK"},{"Uderz","SWORD"},{"Kopnij","OLD_BOOT"},{"Mocny cios","FLOURISH"},{"Furia","FLOURISH"},{"Blok","SHIELD"},{"Łuk","ARROW"},{"Unik","INTERACT"},{"Otwórz drzwi","KEY_GOLD"},{"Zamknij drzwi","KEY_GOLD"},
  {"Błyskawica","LIGHTNING"},{"Kula ognia","FIREBALL"},{"Leczenie","HEAL"},{"Podpalenie","ENFLAME"},{"Tarcza","PHYSICAL_SHIELD"},{"Wysysanie życia","DRAIN"},{"Pchnięcie mocy","FORCE_PUSH"},{"Szał bojowy","BERSERK"},{"Wiele strzał","MULTI_ARROW"},{"Spowolnienie","SLOW_TIME"},{"Seria ciosów","MULTI_STRIKE"},{"Szarża","BATTLE_CHARGE"},{"Skok","ASSASSIN_RUSH"},{"Boski gniew","DIVINE_WRATH"},{"Przeciągnij","TURNCOAT"},{"Miecze","GHOST_SWORD"},{"Przywołanie","SUMMON"},{"Piekielny","UNHOLY_POWER"}};
 private static final String[] TOUCH_MORE={"HUD_COMBAT_RING_0","HUD_COMBAT_RING_BLACK","HUD_ABXY_MIDDLE","HUD_CROSSHAIR_GREEN_UP","HUD_CROSSHAIR_RED_UP","HUD_CONTROLLER_THUMBSTICK_LEFT"};
 private static List<String> main(){Set<String> l=new LinkedHashSet<>(MAIN);for(String[] t:TOUCH)l.add("HUD_ICON_"+t[1]);l.addAll(Arrays.asList(TOUCH_MORE));return new ArrayList<>(l);}
 private static final Map<String,Bitmap> cut=new HashMap<>();
 /** Trimmed sprite, cached; UI thread only. */
 static Bitmap cut(String n){Bitmap b=cut.get(n);if(b==null&&get(n)!=null)cut.put(n,b=trim(get(n)));return b;}
 static void disc(Canvas c,Bitmap b,float x,float y,float size,Paint p){c.save();Path q=new Path();q.addCircle(x,y,size*0.485f,Path.Direction.CW);c.clipPath(q);fit(c,b,x,y,size,p);c.restore();}
 static void fit(Canvas c,Bitmap b,float x,float y,float size,Paint p){if(b==null)return;float k=size/Math.max(b.getWidth(),b.getHeight()),w=b.getWidth()*k/2,h=b.getHeight()*k/2;c.drawBitmap(b,null,new RectF(x-w,y-h,x+w,y+h),p);}
 /** Round touch button: dark disc, the bronze combat ring and the icon that belongs to the label. */
 static final class Round extends Drawable{final Button b;final Paint p=new Paint(Paint.FILTER_BITMAP_FLAG|Paint.ANTI_ALIAS_FLAG),disc=new Paint(Paint.ANTI_ALIAS_FLAG);boolean down;
  private static final ColorFilter GOLD=new LightingColorFilter(0xFFFFE090,0x403000);
  Round(Button b){this.b=b;}
  @Override public boolean isStateful(){return true;}
  @Override protected boolean onStateChange(int[] st){boolean d=false;for(int s:st)d|=s==P||s==F;if(d==down)return false;down=d;invalidateSelf();return true;}
  @Override public void draw(Canvas c){Rect r=getBounds();float x=r.exactCenterX(),y=r.exactCenterY(),s=Math.min(r.width(),r.height())*(down?0.94f:1f);String t=b.getText().toString();
   disc.setColor(down?0xD0382810:0x9014100C);c.drawCircle(x,y,s*0.43f,disc);p.setColorFilter(down?GOLD:null);fit(c,cut("HUD_COMBAT_RING_0"),x,y,s,p);p.setColorFilter(null);float i=s*0.5f,iy=y;
   if(t.equals("Namierz")||t.equals("Puść cel")){Bitmap h=cut(t.equals("Namierz")?"HUD_CROSSHAIR_GREEN_UP":"HUD_CROSSHAIR_RED_UP");if(h!=null)for(int k=0;k<4;k++){c.save();c.rotate(90*k,x,iy);fit(c,h,x,iy-s*0.17f,s*0.31f,p);fit(c,h,x,iy-s*0.17f,s*0.31f,p);c.restore();}return;}
   if(t.equals("Zmień czar")){fit(c,cut("HUD_ABXY_MIDDLE"),x,iy,i,p);return;}
   if(t.equals("II")){disc.setColor(0xFFE8D7A0);c.drawRect(x-s*0.12f,y-s*0.15f,x-s*0.035f,y+s*0.15f,disc);c.drawRect(x+s*0.035f,y-s*0.15f,x+s*0.12f,y+s*0.15f,disc);return;}
   for(String[] k:TOUCH)if(t.startsWith(k[0])){fit(c,cut("HUD_ICON_"+k[1]),x,iy,i,p);return;}}
  @Override public void setAlpha(int a){}@Override public void setColorFilter(ColorFilter f){}@Override public int getOpacity(){return PixelFormat.TRANSLUCENT;}}
 /** The label stays as a small caption on the lower edge of the ring. */
 static void roundButton(Button b,boolean caption){b.setBackground(new Round(b));b.setPadding(0,0,0,0);b.setMinHeight(0);b.setMinimumHeight(0);b.setMinWidth(0);b.setMinimumWidth(0);b.setAllCaps(false);b.setStateListAnimator(null);b.setIncludeFontPadding(false);b.setTypeface(Typeface.SERIF,Typeface.BOLD);
  b.setGravity(android.view.Gravity.BOTTOM|android.view.Gravity.CENTER_HORIZONTAL);b.setMaxLines(1);b.setTextColor(caption?0xFFF6EED2:0);b.setShadowLayer(caption?5:0,0,1,Color.BLACK);b.setTextSize(9.5f);}
 private static volatile Map<String,Bitmap> art;
 static Bitmap get(String n){Map<String,Bitmap> a=art;return a==null?null:a.get(n);}

 /** Loads the sprites once (worker thread), then runs apply on the UI thread; apply is not called when loading fails. */
 static void load(Activity act,File data,Runnable apply){new Thread(()->{try{synchronized(FableUi.class){if(art==null){long t=System.nanoTime();Map<String,Bitmap> m=new HashMap<>();
   read(new File(data,"graphics/pc/frontend.big"),FRONT,m);read(new File(data,"graphics/pc/textures.big"),main(),m);art=m;android.util.Log.i("SlopPort","ui theme: "+m.size()+" sprites in "+(System.nanoTime()-t)/1000000+" ms");}}
   act.runOnUiThread(()->{if(!act.isDestroyed())apply.run();});}catch(Exception e){android.util.Log.w("SlopPort","ui theme unavailable: "+e);}},"ui-theme").start();}
 private static void read(File f,List<String> want,Map<String,Bitmap> out) throws Exception{int got=0;
  try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(f,ParcelFileDescriptor.MODE_READ_ONLY)){for(TextureBank.Entry e:NativeTextureBank.index(fd.getFd())){if(!want.contains(e.name)||out.containsKey(e.name))continue;
   if(e.frames>1){e.descriptor[10]=1;e.descriptor[11]=0;} /* step 297: read the sheet as one image, the first frame is cut out below */TextureBank.Image i=NativeTextureBank.load(fd.getFd(),e,1024);Bitmap b=Bitmap.createBitmap(i.width,i.height,Bitmap.Config.ARGB_8888);b.setPremultiplied(true);
   int[] px=new int[i.width*i.height];for(int k=0;k<px.length;k++)px[k]=(i.rgba[k*4+3]&255)<<24|(i.rgba[k*4]&255)<<16|(i.rgba[k*4+1]&255)<<8|(i.rgba[k*4+2]&255);b.setPixels(px,0,i.width,0,0,i.width,i.height);
   if(e.frameWidth>0&&e.frameHeight>0&&(e.frameWidth<i.width||e.frameHeight<i.height))b=Bitmap.createBitmap(b,0,0,Math.min(i.width,e.frameWidth),Math.min(i.height,e.frameHeight));out.put(e.name,b);got++;}}
  if(got!=want.size())throw new java.io.IOException(f.getName()+": "+got+"/"+want.size()+" sprites");}

 /** Bitmap cut into columns and rows that are alternately fixed and stretched (first one fixed). */
 static final class Slices extends Drawable{final Bitmap b;final int[] xs,ys;final float scale;final Paint p=new Paint(Paint.FILTER_BITMAP_FLAG);final Rect s=new Rect();final RectF d=new RectF();
  /** scale 0 = fit the bitmap height to the view height. */
  Slices(Bitmap b,int[] xs,int[] ys,float scale){this.b=b;this.xs=xs;this.ys=ys;this.scale=scale;}
  private static float[] place(int[] c,float from,float size,float k){float fixed=0;int n=0;for(int i=0;i+1<c.length;i++)if(i%2==0)fixed+=(c[i+1]-c[i])*k;else n++;if(fixed>size){k*=size/fixed;fixed=size;}float st=n==0?0:(size-fixed)/n;
   float[] o=new float[c.length];o[0]=from;for(int i=0;i+1<c.length;i++)o[i+1]=o[i]+(i%2==0?(c[i+1]-c[i])*k:st);return o;}
  @Override public void draw(Canvas c){Rect r=getBounds();float k=scale>0?scale:r.height()/(float)b.getHeight();float[] x=place(xs,r.left,r.width(),k),y=scale>0?place(ys,r.top,r.height(),k):new float[]{r.top,r.bottom};
   for(int j=0;j+1<y.length;j++)for(int i=0;i+1<x.length;i++){s.set(xs[i],scale>0?ys[j]:0,xs[i+1],scale>0?ys[j+1]:b.getHeight());d.set(Math.round(x[i]),Math.round(y[j]),Math.round(x[i+1]),Math.round(y[j+1]));c.drawBitmap(b,s,d,p);}}
  @Override public void setAlpha(int a){p.setAlpha(a);}@Override public void setColorFilter(ColorFilter f){p.setColorFilter(f);}@Override public int getOpacity(){return PixelFormat.TRANSLUCENT;}}

 private static Rect opaque(Bitmap b){int l=b.getWidth(),t=b.getHeight(),r=0,m=0;for(int y=0;y<b.getHeight();y++)for(int x=0;x<b.getWidth();x++)if((b.getPixel(x,y)>>>24)>8){l=Math.min(l,x);t=Math.min(t,y);r=Math.max(r,x+1);m=Math.max(m,y+1);}return new Rect(l,t,r,m);}
 static Bitmap trim(Bitmap b){Rect o=opaque(b);return Bitmap.createBitmap(b,o.left,o.top,o.width(),o.height());}
 /** Left cap + stretched middle + right cap, transparent margins removed. */
 private static Slices bar(String l,String m,String r){Bitmap a=get(l),b=get(m),c=get(r);int w=a.getWidth(),n=b.getWidth();Bitmap o=Bitmap.createBitmap(w+n+c.getWidth(),a.getHeight(),Bitmap.Config.ARGB_8888);Canvas q=new Canvas(o);q.drawBitmap(a,0,0,null);q.drawBitmap(b,w,0,null);q.drawBitmap(c,w+n,0,null);
  Rect t=opaque(o);o=Bitmap.createBitmap(o,t.left,t.top,t.width(),t.height());return new Slices(o,new int[]{0,w-t.left,w+n-t.left,t.width()},null,0);}
 private static Slices tint(Slices s,int mul,int add){s.setColorFilter(new LightingColorFilter(mul,add));return s;}
 private static void state(StateListDrawable s,Drawable d,int... st){s.addState(st,d);}
 private static void base(Button b,Drawable bg,int side,int h){b.setBackground(bg);b.setPadding(side,0,side,0);b.setMinHeight(0);b.setMinimumHeight(h);b.setMinWidth(0);b.setMinimumWidth(0);b.setAllCaps(false);b.setTypeface(Typeface.SERIF,Typeface.BOLD);b.setStateListAnimator(null);b.setIncludeFontPadding(false);}
 private static final int P=android.R.attr.state_pressed,F=android.R.attr.state_focused,E=android.R.attr.state_enabled;

 /** In-game menu button on parchment. */
 static void menuButton(Button b){StateListDrawable s=new StateListDrawable();String n=G+"MAIN_MENU_BUTTON_",o=G+"OPTION_BUTTON_";
  state(s,bar(o+"L_OFF",o+"C_OFF",o+"R_OFF"),-E);state(s,tint(bar(n+"L",n+"C",n+"R"),0xFFFFE8A8,0x302000),P);state(s,tint(bar(n+"L",n+"C",n+"R"),0xFFFFE8A8,0x302000),F);state(s,bar(n+"L",n+"C",n+"R"));
  base(b,s,28,84);b.setTextColor(new ColorStateList(new int[][]{{-E},{}},new int[]{0xFF3A3428,INK}));b.setTextSize(b.getText().length()>20&&b.getText().toString().startsWith("Grafika")?12:17);
  android.view.ViewGroup.LayoutParams lp=b.getLayoutParams();if(lp instanceof LinearLayout.LayoutParams)((LinearLayout.LayoutParams)lp).setMargins(0,7,0,7);}
 /** Touch button over the world: the front-end ornament bar. */
 static void worldButton(Button b){StateListDrawable s=new StateListDrawable();state(s,bar("FE_BUTTON_ON_L","FE_BUTTON_ON_M","FE_BUTTON_ON_R"),P);state(s,bar("FE_BUTTON_OFF_L","FE_BUTTON_OFF_M","FE_BUTTON_OFF_R"));
  base(b,s,120,96);b.setMinimumWidth(360);b.setMinWidth(360);b.setTextColor(0xFFF6EED2);b.setShadowLayer(4,1,2,Color.BLACK);b.setTextSize(17);}
 /** Title-screen button (black pill with the blue frame). */
 static void titleButton(Button b){String n="FRONTEND_BUTTON_";StateListDrawable s=new StateListDrawable();state(s,tint(bar(n+"L_SPRITE",n+"M_SPRITE",n+"R_SPRITE"),0xFFFFFFFF,0x203040),P);state(s,bar(n+"L_SPRITE",n+"M_SPRITE",n+"R_SPRITE"));
  base(b,s,150,84);b.setTextColor(new ColorStateList(new int[][]{{-E},{}},new int[]{0xFF6A7480,0xFFDDEBFF}));b.setTextSize(15);}
 /** Parchment page in its gold frame (middle of the inventory background). */
 static Drawable parchment(){Bitmap o=Bitmap.createBitmap(640,512,Bitmap.Config.ARGB_8888);Canvas c=new Canvas(o);int y=0;for(String k:new String[]{"T","B"}){c.drawBitmap(get(G+"BACKGROUND_"+k+"L"),0,y,null);c.drawBitmap(get(G+"BACKGROUND_"+k+"C"),256,y,null);c.drawBitmap(get(G+"BACKGROUND_"+k+"R"),384,y,null);y+=256;}
  o=Bitmap.createBitmap(o,174,40,294,399);return new Slices(o,new int[]{0,16,122,170,278,294},new int[]{0,30,370,399},2f);}
 static void page(View v){v.setBackground(parchment());v.setPadding(56,52,56,60);}
 static void banner(TextView t){t.setBackground(bar(G+"BANNER_L",G+"BANNER_C",G+"BANNER_R"));t.setTextColor(INK);t.setShadowLayer(0,0,0,0);t.setTypeface(Typeface.SERIF,Typeface.BOLD);t.setTextSize(24);t.setPadding(110,30,110,0);t.setGravity(android.view.Gravity.CENTER);
  LinearLayout.LayoutParams lp=new LinearLayout.LayoutParams(760,116);lp.gravity=android.view.Gravity.CENTER_HORIZONTAL;lp.setMargins(0,0,0,12);t.setLayoutParams(lp);}
 static void ink(TextView t){t.setTextColor(INK);t.setTypeface(Typeface.SERIF);}
 static void icon(TextView t,String sprite,int size){BitmapDrawable d=new BitmapDrawable(t.getResources(),trim(get(sprite)));d.setBounds(0,0,size,size);t.setCompoundDrawables(d,null,null,null);t.setCompoundDrawablePadding(12);}
 private static Bitmap ring,heart;private static final Paint BP=new Paint(Paint.FILTER_BITMAP_FLAG);
 /** Heart ring and bar as in the game's HUD; false when the sprites are not loaded. */
 static boolean health(Canvas c,float w,float h,float part,float mana){if(art==null)return false;if(ring==null){ring=trim(get(H+"RING"));heart=trim(get(H+"HEART"));}
  float k=h/ring.getHeight(),bh=16*k,t=(h-bh)/2,x0=h*0.8f,end=8*k;RectF d=new RectF(x0,t,w-end,t+bh);c.drawBitmap(get(H+"MIDDLE"),null,d,BP);d.set(w-end,t,w,t+bh);c.drawBitmap(get(H+"END"),null,d,BP);
  float x1=x0+(w-end/2-x0)*Math.max(0,Math.min(1,part));if(x1>x0){d.set(x0,t,x1,t+bh);c.drawBitmap(get(H+"HEALTH_SEGMENT"),null,d,BP);}
  if(mana>=0){float mh=bh*0.6f,my=t+bh,me=x0+(w-end-x0)*0.85f;d.set(x0,my,me,my+mh);c.drawBitmap(get(H+"MIDDLE"),null,d,BP);d.set(me,my,me+end*0.6f,my+mh);c.drawBitmap(get(H+"END"),null,d,BP);float mx=x0+(me-x0)*Math.min(1,mana);if(mx>x0){d.set(x0,my,mx,my+mh);c.drawBitmap(get(H+"STAMINA_SEGMENT"),null,d,BP);}} /* step 296: mana, the game's blue segment */
  d.set(0,0,h,h);c.drawBitmap(ring,null,d,BP);float m=h*0.2f;d.set(m,m*1.1f,h-m,h-m*0.9f);c.drawBitmap(heart,null,d,BP);return true;}
 /** Step 296: 128x64 ARGB: left half = cross-section of the game's lightning trail, right half = its glow. */
 /** 256x256, 4x4 tiles (step 301: 8 rainbow of DRAIN_LEVEL1, 9 flare circle of DRAIN_ABSORB, 10 lamp glow and 11 pale flash of the shield hits; step 304: 12 dust of FORCE_PUSH_EARTH, 13 hit and 14 small glow of FORCE_PUSH_LEVEL_1): 0 lightning trail, 1 lightning glow, 2 and 3 flame bunch, 4 fire glow, 5 pale swirl, 6 vapour, 7 flame trail (the sprites of the game effects FIREBALL_SPELL_FIREBALL_01 and HEAL_LEVEL1). */
 static int[] boltAtlas(){Bitmap a=Bitmap.createBitmap(256,512,Bitmap.Config.ARGB_8888);Canvas c=new Canvas(a);String[] n={"SPRITE_LIGHTNING_TRAIL_01","SPRITE_LIGHTNING_GLOW_01","SPRITE_FLAME_BUNCH_02","SPRITE_FLAME_BUNCH_03","SPRITE_FIRE_GLOW_01","SPRITE_PALE_PARTICLE_SWHIRL_01","SPRITE_WATER_VAPOUR_01","SPRITE_FLAME_TRAIL_01","SPRITE_RAINBOW_EFFECT_02","SPRITE_WEAPON_FLARECIRCLE_01","SPRITE_LAMP_GLOW_01","SPRITE_PALE_FLASH_01","SPRITE_DUST_02","SPRITE_WEAPON_HIT_03","SPRITE_WEAPON_SMALLGLOW_01"};Paint q=new Paint(Paint.FILTER_BITMAP_FLAG);
  for(int i=0;i<n.length;i++)c.drawBitmap(get(n[i]),null,new Rect(i%4*64,i/4*64,i%4*64+64,i/4*64+64),q);q.setColorFilter(new PorterDuffColorFilter(0xFFFF2010,PorterDuff.Mode.MULTIPLY));c.drawBitmap(get("SPRITE_WATER_VAPOUR_01"),null,new Rect(192,192,256,256),q); /* step 313: tile 15 = red vapour of ALIGNMENT_EVIL_RAYS */q.setColorFilter(null);String[] dark={"SPRITE_FLY","SPRITE_BUTTERFLY_FLYING_01","SPRITE_BUTTERFLY_FLYING_02"};for(int i=0;i<3;i++)c.drawBitmap(get(dark[i]),null,new Rect(i*64,256,i*64+64,320),q); /* step 314: tiles 16..18 */q.setColorFilter(new PorterDuffColorFilter(0xFFA040FF,PorterDuff.Mode.MULTIPLY));c.drawBitmap(get("SPRITE_LAMP_GLOW_01"),null,new Rect(192,256,256,320),q);q.setColorFilter(null); /* step 317: tile 19 = purple glow of a blade ready for the special blow */q.setColorFilter(new PorterDuffColorFilter(0xFF90FF50,PorterDuff.Mode.MULTIPLY));c.drawBitmap(get("SPRITE_LAMP_GLOW_01"),null,new Rect(0,320,64,384),q);q.setColorFilter(new PorterDuffColorFilter(0xFFFFC040,PorterDuff.Mode.MULTIPLY));c.drawBitmap(get("SPRITE_LAMP_GLOW_01"),null,new Rect(64,320,128,384),q);q.setColorFilter(null); /* step 324: tile 21 = mark over the locked enemy */ /* step 322: tile 20 = the wood nymph as a light */int[] p=new int[256*512];a.getPixels(p,0,256,0,0,256,512);return p;}
 private FableUi(){}
 /** step 435: yes/no question on the game's parchment (same look as WalkActivity.fableAsk), for any activity. */
 static void ask(android.app.Activity a,String text,String yesText,String noText,Runnable yes){if(a.isFinishing())return;boolean art=get("GRAPHIC_INVENTORY_BACKGROUND_TL")!=null;
  android.app.Dialog d=new android.app.Dialog(a,android.R.style.Theme_Translucent_NoTitleBar_Fullscreen);android.widget.LinearLayout page=new android.widget.LinearLayout(a);page.setOrientation(android.widget.LinearLayout.VERTICAL);page.setGravity(android.view.Gravity.CENTER);
  android.widget.TextView t=new android.widget.TextView(a);t.setText(text);t.setTextSize(19);t.setGravity(android.view.Gravity.CENTER);t.setPadding(40,30,40,30);page.addView(t,new android.widget.LinearLayout.LayoutParams(-1,-2));android.widget.LinearLayout row=new android.widget.LinearLayout(a);row.setGravity(android.view.Gravity.CENTER);page.addView(row,new android.widget.LinearLayout.LayoutParams(-1,-2));
  if(art){page(page);ink(t);}else{page.setBackgroundColor(0xE0281C10);t.setTextColor(0xFFFFFFFF);}
  for(int i=0;i<2;i++){final boolean y=i==0;android.widget.Button b=new android.widget.Button(a);b.setText(y?yesText:noText);if(art)menuButton(b);b.setOnClickListener(v->{d.dismiss();if(y)yes.run();});android.widget.LinearLayout.LayoutParams lp=new android.widget.LinearLayout.LayoutParams(0,-2,1);lp.setMargins(24,12,24,12);row.addView(b,lp);}
  android.widget.FrameLayout f=new android.widget.FrameLayout(a);f.setBackgroundColor(0x60000000);f.addView(page,new android.widget.FrameLayout.LayoutParams(Math.min(1080,a.getResources().getDisplayMetrics().widthPixels-40),-2,android.view.Gravity.CENTER));d.setContentView(f);d.show();}
}
