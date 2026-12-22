package org.slopport.fable;
import android.app.Activity;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import android.provider.DocumentsContract;
import android.widget.*;
import java.io.File;
import java.util.concurrent.*;

/** AI-authored native Android host; retail data is supplied separately. */
public final class MainActivity extends Activity {
 private static final boolean NATIVE;
 static { boolean loaded=false; try { System.loadLibrary("slopport"); loaded=true; } catch(UnsatisfiedLinkError e) { android.util.Log.w("SlopPort", "Native reader unavailable", e); } NATIVE=loaded; }
 private static native String inspectBank(int fd);
 private static long unsigned(int value){return value&0xffffffffL;}
 private static String inspect(ParcelFileDescriptor fd) throws Exception {
  if(NATIVE)return inspectBank(fd.getFd());
  byte[] header=new byte[16];readAt(fd,header,0);
  java.nio.ByteBuffer h=java.nio.ByteBuffer.wrap(header).order(java.nio.ByteOrder.LITTLE_ENDIAN);
  if(h.getInt()!=0x42474942||h.getInt()!=100)throw new Exception("Nieprawidłowy BIGB v100");
  long offset=unsigned(h.getInt()),size=unsigned(h.getInt());
  long fileSize=android.system.Os.fstat(fd.getFileDescriptor()).st_size;
  if(offset<16||offset>fileSize||size>fileSize-offset||size<4||size>1024*1024)throw new Exception("Nieprawidłowy katalog BIGB");
  byte[] directory=new byte[(int)size];readAt(fd,directory,offset);
  java.nio.ByteBuffer d=java.nio.ByteBuffer.wrap(directory).order(java.nio.ByteOrder.LITTLE_ENDIAN);
  long banks=unsigned(d.getInt());if(banks>1024)throw new Exception("Zbyt wiele banków");
  StringBuilder result=new StringBuilder("Podgląd Java / moduł C++ niedostępny\nBIGB v100 | "+fileSize+" B\n");
  for(long i=0;i<banks;i++){
   StringBuilder name=new StringBuilder();int c;while((c=d.get()&255)!=0){if(name.length()>4096)throw new Exception("Zbyt długa nazwa");name.append(c>=32&&c<127?(char)c:'?');}
   long version=unsigned(d.getInt()),count=unsigned(d.getInt()),toc=unsigned(d.getInt()),length=unsigned(d.getInt()),align=unsigned(d.getInt());
   if(toc<16||toc>offset||length>offset-toc||align==0||(align&(align-1))!=0)throw new Exception("Nieprawidłowy indeks");
   result.append(name).append(" v").append(version).append(": ").append(count).append(" wpisów\n");
  }
  if(d.hasRemaining())throw new Exception("Nieoczekiwane dane katalogu");
  return result.append("Sprawdzono nagłówek i katalog; bez walidacji wpisów i dekodowania zasobów.").toString();
 }
 private static void readAt(ParcelFileDescriptor fd,byte[] bytes,long offset)throws Exception {
  int n=0;while(n<bytes.length){int got=android.system.Os.pread(fd.getFileDescriptor(),bytes,n,bytes.length-n,offset+n);if(got<=0)throw new Exception("Ucięty plik");n+=got;}
 }
 /* Claude 2026-12-07 (step 134, roadmap week 50): files the walk needs, relative to Fable's data folder. Imported from the folder
  * chosen with "Importuj dane" (install dir or its data dir) into getExternalFilesDir/Fable/data, so no ADB is needed. */
 static final String[] OPTIONAL={"Bones/hero_strong.bncfg","Bones/hero_weak.bncfg","Bones/hero_tall.bncfg","Bones/hero_berserk.bncfg", /* step 315 */"Sound/CUTSCENE-Feet.ogg","Sound/CUTSCENE-DeadDad.ogg","Sound/CUTSCENE-GuildArrival.ogg","Video/1_raid_on_oak_vale_comp.mp4","Video/1_Raid_On_Oak_Vale_Comp.txt"}; /* step 147: mp4 = .wmv converted on the PC (tools/transcode-video.ps1) */ // step 145: outro music; import copies it when present, missing is fine
 static final String[] REQUIRED={"graphics/pc/frontend.big","graphics/pc/textures.big","graphics/graphics.big","Levels/FinalAlbion.wad","Levels/FinalAlbion.wld",
  "CompiledDefs/names.bin","CompiledDefs/game.bin","CompiledDefs/script.bin","LightingTable/lighting_colours.tga","lang/English/text.big","lang/English/Dialogue.lut",
  "lang/English/dialogue.big","lang/English/ScriptDialogue.lut","Defs/dialoguesnds.bin","Defs/scriptdialoguesnds.bin","Sound/village.lug","Sound/Ingame.lug"};
 private Button walkButton;
 File dataDir(){return new File(getExternalFilesDir(null),"Fable/data");}
 String missingLocal(){StringBuilder m=new StringBuilder();for(String r:REQUIRED){File f=new File(dataDir(),r);if(!f.isFile()||f.length()==0)m.append(r).append('\n');}return m.toString();}
 /** Child document by case-insensitive name: {id,mime,size} or null. */
 private String[] child(Uri tree,String parent,String name){String[] cols={DocumentsContract.Document.COLUMN_DOCUMENT_ID,DocumentsContract.Document.COLUMN_DISPLAY_NAME,DocumentsContract.Document.COLUMN_MIME_TYPE,DocumentsContract.Document.COLUMN_SIZE};
  try(Cursor c=getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree,parent),cols,null,null,null)){if(c==null)return null;while(c.moveToNext())if(name.equalsIgnoreCase(c.getString(1)))return new String[]{c.getString(0),c.getString(2),c.isNull(3)?"-1":c.getString(3)};}return null;}
 private void importTree(Uri tree){importTree(tree,false);}
 /* step 436: music=true copies every .ogg of data/Sound (region music, fanfares, cutscene music, about 110 MB) and nothing else. */
 private void importTree(Uri tree,boolean music){busy();worker.execute(()->{StringBuilder log=new StringBuilder();try{
   String root=DocumentsContract.getTreeDocumentId(tree);String[] d=child(tree,root,"data");String base=d!=null&&DocumentsContract.Document.MIME_TYPE_DIR.equals(d[1])?d[0]:root;
   java.util.List<String[]> plan=new java.util.ArrayList<>();long need=0;
   java.util.List<String> wanted=new java.util.ArrayList<>();java.util.Set<String> opt=new java.util.HashSet<>(java.util.Arrays.asList(OPTIONAL));
   if(music){String[] snd=child(tree,base,"Sound");if(snd==null||!DocumentsContract.Document.MIME_TYPE_DIR.equals(snd[1]))throw new Exception("Brak folderu Sound w wybranym folderze.\nWybierz katalog instalacji Fable albo jego folder data.");
    String[] cols={DocumentsContract.Document.COLUMN_DISPLAY_NAME};try(Cursor c=getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree,snd[0]),cols,null,null,null)){while(c!=null&&c.moveToNext()){String nm=c.getString(0);if(nm!=null&&nm.toLowerCase(java.util.Locale.ROOT).endsWith(".ogg")){wanted.add("Sound/"+nm);opt.add("Sound/"+nm);}}}
    if(wanted.isEmpty())throw new Exception("W folderze Sound nie ma plików muzyki (.ogg).");}
   else{wanted.addAll(java.util.Arrays.asList(REQUIRED));wanted.addAll(java.util.Arrays.asList(OPTIONAL));}
   for(String rel:wanted){boolean optional=opt.contains(rel);String cur=base;String[] hit=null;for(String part:rel.split("/")){hit=child(tree,cur,part);if(hit==null)break;cur=hit[0];}
    if(optional&&(hit==null||DocumentsContract.Document.MIME_TYPE_DIR.equals(hit[1]))){log.append("brak (opcjonalny): ").append(rel).append('\n');continue;}
    if(hit==null||DocumentsContract.Document.MIME_TYPE_DIR.equals(hit[1]))throw new Exception("Brak pliku w wybranym folderze: "+rel+"\nWybierz katalog instalacji Fable albo jego folder data.");
    long size=Long.parseLong(hit[2]);File out=new File(dataDir(),rel);if(out.isFile()&&size>=0&&out.length()==size){log.append("jest: ").append(rel).append('\n');continue;}
    plan.add(new String[]{rel,hit[0],String.valueOf(size)});need+=Math.max(0,size);}
   long free=getExternalFilesDir(null).getUsableSpace();if(need>free-200L*1024*1024)throw new Exception("Za mało miejsca: potrzeba "+need/1048576+" MiB, wolne "+free/1048576+" MiB");
   long done=0;byte[] buf=new byte[1<<20];
   for(String[] item:plan){File out=new File(dataDir(),item[0]);File part=new File(out.getPath()+".part");out.getParentFile().mkdirs();
    try(java.io.InputStream in=getContentResolver().openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree,item[1]));java.io.OutputStream o=new java.io.FileOutputStream(part)){
     if(in==null)throw new Exception("Brak dostępu: "+item[0]);int n;long last=0;
     while((n=in.read(buf))>0){o.write(buf,0,n);done+=n;if(done-last>(32L<<20)){last=done;final long dd=done,nn=need;final String nm=item[0];runOnUiThread(()->output.setText("Import danych: "+dd/1048576+" / "+nn/1048576+" MiB\n"+nm));}}}
    long want=Long.parseLong(item[2]);if(want>=0&&part.length()!=want)throw new Exception("Niepełna kopia: "+item[0]);
    if(out.exists()&&!out.delete())throw new Exception("Nie można zastąpić "+item[0]);if(!part.renameTo(out))throw new Exception("Nie można zapisać "+item[0]);
    log.append("skopiowano: ").append(item[0]).append('\n');android.util.Log.i("SlopPort","import "+item[0]+" "+out.length());}
   String miss=missingLocal();android.util.Log.i("SlopPort","import done missing="+miss.length());
   if(music){int nm=0;for(String w:wanted)if(new File(dataDir(),w).isFile())nm++;report("Muzyka zaimportowana: "+nm+" z "+wanted.size()+" utworów. Zagra w regionach gry.\n\n"+log);return;}
   report((miss.isEmpty()?"Dane gotowe, można uruchomić spacer.\n\n":"Nadal brakuje:\n"+miss+"\n")+log);
   runOnUiThread(()->{if(walkButton!=null)walkButton.setEnabled(NATIVE&&miss.isEmpty());});
  }catch(Exception e){android.util.Log.w("SlopPort","import failed",e);report("Import nieudany: "+e.getMessage()+"\n\n"+log);}});}
 private final ExecutorService worker=Executors.newSingleThreadExecutor();
 private TextView output; private Button choose, local, preview;
 private Uri frontend;
 private void report(String message) { runOnUiThread(()->{if(!isDestroyed()){output.setText(message);choose.setEnabled(true);local.setEnabled(true);preview.setEnabled(frontend!=null);}}); }
 /* step 294: the title screen's own backdrop, logo and buttons, once the game files are present */
 void themeMenu(LinearLayout layout,TextView title,TextView note){if(NATIVE)FableUi.load(this,dataDir(),()->{final android.graphics.Bitmap bg=FableUi.get("FRONTEND_BACKDROP_01"),a=FableUi.get("FRONTEND_TITLE_01_SPRITE"),b=FableUi.get("FRONTEND_TITLE_02_SPRITE");
  android.widget.ImageView iv=new android.widget.ImageView(this);iv.setImageBitmap(bg);iv.setScaleType(android.widget.ImageView.ScaleType.CENTER_CROP);iv.setColorFilter(0x66000000,android.graphics.PorterDuff.Mode.SRC_ATOP);
  android.view.ViewGroup par=(android.view.ViewGroup)layout.getParent();par.removeView(layout);android.widget.FrameLayout f=new android.widget.FrameLayout(this);f.setBackgroundColor(android.graphics.Color.BLACK);f.addView(iv,new android.widget.FrameLayout.LayoutParams(-1,-1));f.addView(layout,new android.widget.FrameLayout.LayoutParams(-1,-1));setContentView(f);
  android.graphics.Bitmap logo=android.graphics.Bitmap.createBitmap(a.getWidth()+b.getWidth(),a.getHeight(),android.graphics.Bitmap.Config.ARGB_8888);android.graphics.Canvas c=new android.graphics.Canvas(logo);c.drawBitmap(a,0,0,null);c.drawBitmap(b,a.getWidth(),0,null);
  android.widget.ImageView li=new android.widget.ImageView(this);li.setImageBitmap(logo);layout.addView(li,0,new LinearLayout.LayoutParams(-1,180));title.setVisibility(android.view.View.GONE);
  for(int i=0;i<layout.getChildCount();i++){android.view.View v=layout.getChildAt(i);if(v instanceof Button){FableUi.titleButton((Button)v);LinearLayout.LayoutParams lp=new LinearLayout.LayoutParams(-2,-2);lp.gravity=android.view.Gravity.CENTER_HORIZONTAL;v.setLayoutParams(lp);}}
  for(TextView t:new TextView[]{note,output}){t.setTextColor(0xFFDDEBFF);t.setTypeface(android.graphics.Typeface.SERIF);t.setShadowLayer(3,1,1,android.graphics.Color.BLACK);}note.setGravity(android.view.Gravity.CENTER);});}
 @Override public void onCreate(Bundle state) {
  super.onCreate(state);
  LinearLayout layout=new LinearLayout(this);layout.setOrientation(1);layout.setPadding(24,24,24,24);
  TextView title=new TextView(this);title.setText("SlopPort / Fable TLC");title.setTextSize(26);layout.addView(title);
  TextView note=new TextView(this);note.setText("Prototyp portu / kod przygotowany przez AI\nGrywalny fragment: prolog w Oakvale (spacer).\nWybierz katalog instalacji Fable albo folder data.");layout.addView(note);
  choose=new Button(this);choose.setText("Importuj dane: wybierz folder Fable");layout.addView(choose);
  choose.setOnClickListener(v->startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE).addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION|Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION),1));
  Button tunes=new Button(this);tunes.setText("Importuj muzykę: wybierz folder Fable");layout.addView(tunes); /* step 436 */
  tunes.setOnClickListener(v->startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE).addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION|Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION),2));
  local=new Button(this);local.setText("Sprawdź dane skopiowane przez ADB");layout.addView(local);local.setOnClickListener(v->scanLocal());
  preview=new Button(this);preview.setText("Pokaż tekstury Fable / OpenGL ES");preview.setEnabled(false);layout.addView(preview);
  preview.setOnClickListener(v->{if(frontend!=null)startActivity(new Intent(this,TextureActivity.class).setData(frontend));});
  Button simulation=new Button(this);simulation.setText("Sprawdź ruch 30 / 60 FPS");simulation.setEnabled(NATIVE);layout.addView(simulation);
  simulation.setOnClickListener(v->startActivity(new Intent(this,SimulationActivity.class)));
  Button walk=new Button(this);walk.setText("Spacer po Oakvale (pełny ekran)");walk.setEnabled(NATIVE);layout.addView(walk);walk.setOnClickListener(v->startActivity(new Intent(this,WalkActivity.class)));Button lookBtn=new Button(this);lookBtn.setText("Lookout Point (przybycie do Gildii)");lookBtn.setEnabled(walk.isEnabled());layout.addView(lookBtn);lookBtn.setOnClickListener(v->startActivity(new Intent(this,WalkActivity.class).putExtra("region","lookout")));Button guildBtn=new Button(this);guildBtn.setText("Gildia Bohaterów (podgląd regionu)");guildBtn.setEnabled(walk.isEnabled());layout.addView(guildBtn);guildBtn.setOnClickListener(v->startActivity(new Intent(this,WalkActivity.class).putExtra("region","guild"))); /* step 150 */
  Button fresh=new Button(this);fresh.setText("Nowa gra (od początku)");fresh.setEnabled(NATIVE&&missingLocal().isEmpty());layout.addView(fresh);fresh.setOnClickListener(v->FableUi.ask(this,"Nowa gra\n\nZacząć od początku? Obecny postęp trafi do kopii zapasowej (save_backup) i zastąpi poprzednią kopię.","Zacznij","Anuluj",()->{String e=newGame();if(e==null)startActivity(new Intent(this,WalkActivity.class));else output.setText("Nowa gra nie powiodła się: "+e);})); /* step 435: game parchment instead of AlertDialog */ /* step 205 */
  Button scene=new Button(this);scene.setText("Pokaż scenę 3D C++");scene.setEnabled(NATIVE);layout.addView(scene);scene.setOnClickListener(v->startActivity(new Intent(this,SceneActivity.class)));
  Button terrain=new Button(this);terrain.setText("Pokaż teren ogrodu Oakvale");terrain.setEnabled(NATIVE);layout.addView(terrain);terrain.setOnClickListener(v->startActivity(new Intent(this,SceneActivity.class).putExtra("terrain",true)));
  Button mesh=new Button(this);mesh.setText("Pokaż model niedźwiedzia z Fable");mesh.setEnabled(NATIVE);layout.addView(mesh);mesh.setOnClickListener(v->startActivity(new Intent(this,SceneActivity.class).putExtra("mesh",true).putExtra("textured",true)));
  Button coin=new Button(this);coin.setText("Pokaż monetę z odbiciami");coin.setEnabled(NATIVE);layout.addView(coin);coin.setOnClickListener(v->startActivity(new Intent(this,SceneActivity.class).putExtra("mesh",true).putExtra("textured",true).putExtra("reflection",true)));
  ScrollView scroll=new ScrollView(this);output=new TextView(this);output.setTextIsSelectable(true);output.setTextSize(14);scroll.addView(output);layout.addView(scroll,new LinearLayout.LayoutParams(-1,0,1));setContentView(layout);themeMenu(layout,title,note);
  output.setText("APK nie zawiera danych gry. Odczyt indeksów bez kopiowania całych archiwów do RAM. Moduł C++: "+(NATIVE?"aktywny":"niedostępny")+".");
  {String miss=missingLocal();int n=miss.isEmpty()?0:miss.split("\n").length;
   output.setText(n==0?"Dane gry są na miejscu ("+REQUIRED.length+" plików). Uruchom \"Spacer po Oakvale\".":"Brak danych gry ("+n+" z "+REQUIRED.length+" plików). Skopiuj folder Fable z PC na telefon lub kartę SD i wybierz go przyciskiem \"Importuj dane\".");
   walk.setEnabled(NATIVE&&n==0);walkButton=walk;}
 }
 /* step 205: moves all progress (save/ and the <region>0.* markers) to save_backup/; one backup is kept. On failure (or after an
  * interrupted earlier attempt) the moved files are put back, so progress is never only in save_backup.new. Returns an error or null. */
 private String newGame(){java.io.File d=getExternalFilesDir(null);if(d==null)return "brak pamięci";java.io.File tmp=new java.io.File(d,"save_backup.new"),bak=new java.io.File(d,"save_backup");
  if(!putBack(tmp,d))return "nieukończona poprzednia kopia w save_backup.new";if(!tmp.mkdirs())return "nie można utworzyć kopii";java.io.File[] all=d.listFiles();if(all==null)return "brak dostępu";int n=0;
  for(java.io.File f:all)if(f.getName().equals("save")||f.isFile()&&f.getName().matches("[A-Za-z_]+0[.].+|[a-z0-9]+[.](done|[abcxmr]|race|key|wins|visits|year)")/* step 433: finished quests too */){if(!f.renameTo(new java.io.File(tmp,f.getName()))){putBack(tmp,d);return "nie można przenieść "+f.getName();}n++;}
  if(n==0){tmp.delete();return null;}
  wipe(bak);if(!tmp.renameTo(bak)){putBack(tmp,d);return "nie można zapisać kopii";}android.util.Log.i("SlopPortWalk","new game: moved "+n+" items to save_backup");return null;}
 private static boolean putBack(java.io.File tmp,java.io.File d){java.io.File[] k=tmp.listFiles();if(k==null)return true;for(java.io.File f:k){java.io.File to=new java.io.File(d,f.getName());if(to.exists()||!f.renameTo(to))return false;}return tmp.delete();}
 private static void wipe(java.io.File f){java.io.File[] k=f.listFiles();if(k!=null)for(java.io.File c:k)wipe(c);f.delete();}
 @Override protected void onActivityResult(int request,int result,Intent data) {
  super.onActivityResult(request,result,data);if((request!=1&&request!=2)||result!=RESULT_OK||data==null||data.getData()==null)return;
  Uri tree=data.getData();try{getContentResolver().takePersistableUriPermission(tree,data.getFlags()&Intent.FLAG_GRANT_READ_URI_PERMISSION);getPreferences(0).edit().putString("tree",tree.toString()).apply();importTree(tree,request==2);}catch(Exception e){report("Brak dostępu: "+e.getMessage());}
 }
 private void busy(){frontend=null;preview.setEnabled(false);choose.setEnabled(false);local.setEnabled(false);output.setText("Sprawdzanie archiwów...");}
 private void scanTree(Uri tree){busy();worker.execute(()->{StringBuilder text=new StringBuilder();int[] count={0,0};try{walk(tree,DocumentsContract.getTreeDocumentId(tree),"",0,count,text);}catch(Exception e){text.append("Błąd: ").append(e.getMessage());}report("Znalezione archiwa: "+count[0]+"\n"+text);});}
 private void walk(Uri tree,String id,String path,int depth,int[] count,StringBuilder text)throws Exception{
  if(depth>12)throw new Exception("Zbyt głęboki katalog");
  String[] columns={DocumentsContract.Document.COLUMN_DOCUMENT_ID,DocumentsContract.Document.COLUMN_DISPLAY_NAME,DocumentsContract.Document.COLUMN_MIME_TYPE};
  try(Cursor c=getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree,id),columns,null,null,null)){
   if(c==null)throw new Exception("Brak katalogu");
   while(c.moveToNext()){
    if(++count[1]>50000)throw new Exception("Limit plików");String child=c.getString(0),name=c.getString(1);
    if(DocumentsContract.Document.MIME_TYPE_DIR.equals(c.getString(2)))walk(tree,child,path+name+"/",depth+1,count,text);
    else if(name.toLowerCase(java.util.Locale.ROOT).endsWith(".big")){
     if(++count[0]>64)throw new Exception("Limit archiwów");
     try(ParcelFileDescriptor fd=getContentResolver().openFileDescriptor(DocumentsContract.buildDocumentUriUsingTree(tree,child),"r")){
      if(fd==null)throw new Exception("Brak dostępu do pliku");if(name.equalsIgnoreCase("frontend.big"))frontend=DocumentsContract.buildDocumentUriUsingTree(tree,child);text.append(path).append(name).append('\n').append(inspect(fd)).append("\n\n");
     }catch(Exception e){text.append(name).append(": ").append(e.getMessage()).append('\n');}
    }
   }
  }
 }
 private void scanLocal(){busy();worker.execute(()->{StringBuilder text=new StringBuilder();int[] count={0,0};try{localWalk(new File(getExternalFilesDir(null),"Fable"),"",0,count,text);}catch(Exception e){text.append(e.getMessage());}report("Znalezione archiwa: "+count[0]+"\n"+text);});}
 private void localWalk(File root,String path,int depth,int[] count,StringBuilder text)throws Exception{
  if(depth>12)throw new Exception("Zbyt głęboki katalog");File[] files=root.listFiles();if(files==null)throw new Exception("Brak danych. Wybierz folder lub skopiuj pliki przez ADB.");
  for(File f:files){if(++count[1]>50000)throw new Exception("Limit plików");if(f.isDirectory())localWalk(f,path+f.getName()+"/",depth+1,count,text);
   else if(f.getName().toLowerCase(java.util.Locale.ROOT).endsWith(".big")){if(++count[0]>64)throw new Exception("Limit archiwów");try(ParcelFileDescriptor fd=ParcelFileDescriptor.open(f,ParcelFileDescriptor.MODE_READ_ONLY)){if(f.getName().equalsIgnoreCase("frontend.big"))frontend=Uri.fromFile(f);text.append(path).append(f.getName()).append('\n').append(inspect(fd)).append("\n\n");}}
  }
 }
 @Override protected void onDestroy(){worker.shutdown();super.onDestroy();}
 /* step 234: gamepad in the main menu. D-pad moves focus (Android default); A = click, B = back; the first enabled button gets focus on first pad input. */
boolean padStyled;
 @Override public boolean dispatchKeyEvent(android.view.KeyEvent e){int src=e.getSource();boolean pad=(src&android.view.InputDevice.SOURCE_GAMEPAD)==android.view.InputDevice.SOURCE_GAMEPAD||(src&android.view.InputDevice.SOURCE_DPAD)==android.view.InputDevice.SOURCE_DPAD;
  if(!pad)return super.dispatchKeyEvent(e);int k=e.getKeyCode();android.view.View f=getCurrentFocus();if(!padStyled){padStyled=true;java.util.ArrayList<android.view.View> bs=new java.util.ArrayList<>();collect(getWindow().getDecorView(),bs);for(android.view.View v:bs){v.setAlpha(v.isEnabled()?0.7f:0.3f);v.setOnFocusChangeListener((w,h)->{w.setAlpha(h?1f:0.7f);w.setScaleY(h?1.2f:1f);});if(v==f){v.setAlpha(1f);v.setScaleY(1.2f);}}android.util.Log.i("SlopPortMenu","pad styled "+bs.size());}
  if(!(f instanceof Button)){java.util.ArrayList<android.view.View> all=new java.util.ArrayList<>();collect(getWindow().getDecorView(),all);android.util.Log.i("SlopPortMenu","buttons "+all.size()+" focus="+f);for(android.view.View v:all)if(v instanceof Button){v.setFocusableInTouchMode(true);v.setAlpha(v.isEnabled()?0.75f:0.35f);v.setOnFocusChangeListener((w,h)->{w.setAlpha(h?1f:0.75f);w.setScaleX(h?1.04f:1f);w.setScaleY(h?1.15f:1f);});}for(android.view.View v:all)if(v instanceof Button&&v.isEnabled()){v.requestFocus();f=v;break;}
   if(k!=android.view.KeyEvent.KEYCODE_BUTTON_A)return true;}
  if(k==android.view.KeyEvent.KEYCODE_BUTTON_A){if(e.getAction()==android.view.KeyEvent.ACTION_UP&&f!=null)f.performClick();return true;}
  if(k==android.view.KeyEvent.KEYCODE_BUTTON_B){if(e.getAction()==android.view.KeyEvent.ACTION_UP)onBackPressed();return true;}
  return super.dispatchKeyEvent(e);}
 static void collect(android.view.View v,java.util.List<android.view.View> out){if(v instanceof Button)out.add(v);else if(v instanceof android.view.ViewGroup){android.view.ViewGroup g=(android.view.ViewGroup)v;for(int i=0;i<g.getChildCount();i++)collect(g.getChildAt(i),out);}}
}
