package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.NativeCutscene;

public final class CutsceneFlagChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 private String token(JSONObject value)throws Exception{return value.isNull("token")?null:value.getString("token");}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-bool-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");int policies=0;
  for(int i=0;i<cases.length();i++){
   JSONObject c=cases.getJSONObject(i);String input=token(c);
   int expected=(c.getBoolean("matches_true")?1:0)|(c.getBoolean("matches_false")?2:0);
   if(NativeCutscene.tokenFlags(input)!=expected)throw new AssertionError("Original word predicate differs: "+i);
   for(int j=0;j<cases.length();j++){
    JSONObject seventh=cases.getJSONObject(j);boolean empty=input==null||input.length()==0;
    int policy=((empty||c.getBoolean("matches_true"))?1:0)|(!seventh.getBoolean("matches_false")?2:0);
    if(NativeCutscene.createFlags(input,token(seventh))!=policy)throw new AssertionError("Create caller defaults differ: "+i+"/"+j);
    policies++;
   }
  }
  if(NativeCutscene.createFlags("true",null)!=3||NativeCutscene.createFlags("0","0")!=2||NativeCutscene.createFlags("false","false")!=0)throw new AssertionError("Create flag semantics collapsed into generic booleans");
  result.putString("report",new JSONObject().put("status","pass").put("original_word_results",cases.length()*2).put("create_policy_pairs",policies).put("numeric_tokens_distinct",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
