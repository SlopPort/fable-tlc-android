package org.slopport.fable;

import java.io.File;
import java.io.FileOutputStream;
import java.nio.charset.StandardCharsets;
import org.json.JSONObject;

/**
 * Claude 2026-11-30 (step 41): prototype save slot (roadmap week 46). One JSON document per slot, versioned ("version"),
 * with a CRC32 of the body. Commit = write slotN.json.tmp, fsync, keep the previous slotN.json as slotN.json.bak, rename tmp -> json.
 * Load tries slotN.json, then slotN.json.bak; a document with a bad CRC, unknown version or unparsable JSON is rejected, so an
 * interrupted write never destroys the last good save. This is SlopPort's own format, not Fable's .sav.
 */
final class SaveSlot {
 static final int VERSION=1;
 private final File dir;private final String name;
 SaveSlot(File dir,String name){this.dir=dir;this.name=name;}
 /** Step 148: keep a copy of a save that could not be restored, before autosave replaces it. */
 void keepFailed(){try{File cur=new File(dir,name+".json");if(cur.exists())java.nio.file.Files.copy(cur.toPath(),new File(dir,name+".failed-"+System.currentTimeMillis()+".json").toPath());}catch(Exception ignored){}}
 private static long crc(String s){java.util.zip.CRC32 c=new java.util.zip.CRC32();c.update(s.getBytes(StandardCharsets.UTF_8));return c.getValue();}

 synchronized void save(JSONObject body)throws Exception{
  if(!dir.isDirectory()&&!dir.mkdirs())throw new java.io.IOException("Cannot create "+dir);
  String b=body.toString();JSONObject doc=new JSONObject();doc.put("version",VERSION);doc.put("crc",crc(b));doc.put("body",b);
  File tmp=new File(dir,name+".json.tmp"),cur=new File(dir,name+".json"),bak=new File(dir,name+".json.bak");
  try(FileOutputStream o=new FileOutputStream(tmp)){o.write(doc.toString().getBytes(StandardCharsets.UTF_8));o.flush();o.getFD().sync();}
  if(cur.exists()){
   boolean validCurrent;
   try{readBody(cur);validCurrent=true;}catch(Exception invalid){validCurrent=false;}
   if(validCurrent){
    if(bak.exists()&&!bak.delete())throw new java.io.IOException("Cannot drop old backup");
    if(!cur.renameTo(bak))throw new java.io.IOException("Cannot keep backup");
   }else if(!cur.delete())throw new java.io.IOException("Cannot remove invalid primary save");
  }
  if(!tmp.renameTo(cur))throw new java.io.IOException("Cannot commit save");}

 private static JSONObject readBody(File file)throws Exception{
  JSONObject document=new JSONObject(new String(java.nio.file.Files.readAllBytes(file.toPath()),StandardCharsets.UTF_8));
  if(document.getInt("version")!=VERSION)throw new java.io.IOException("Unsupported save version");
  String body=document.getString("body");
  if(document.getLong("crc")!=crc(body))throw new java.io.IOException("Save CRC mismatch");
  return new JSONObject(body);
 }

 /** The newest valid body, or null; why[0] gets a short report. */
 synchronized JSONObject load(String[] why){StringBuilder r=new StringBuilder();
  for(String ext:new String[]{".json",".json.bak"}){File f=new File(dir,name+ext);if(!f.exists()){r.append(ext).append(":missing ");continue;}
   try{JSONObject body=readBody(f);
    r.append(ext).append(":ok");if(why!=null)why[0]=r.toString();return body;}
   catch(Exception e){r.append(ext).append(":rejected(").append(e.getMessage()).append(") ");}}
  if(why!=null)why[0]=r.toString();return null;}
}
