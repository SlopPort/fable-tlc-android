package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;
final class ScriptedCameraPointChecks {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static String fixture(){return "Version 2;\nXXXSectionStart NULL;\nNewThing Thing;\nUID 1;\nDefinitionType CAMERA_POINT_SCRIPTED;\nScriptName own_camera;\nStartCTCPhysicsStandard;\nPositionX 3;\nPositionY 4;\nPositionZ 5;\nRHSetUpX 0;\nRHSetUpY 0;\nRHSetUpZ 1;\nRHSetForwardX 0;\nRHSetForwardY 1;\nRHSetForwardZ 0;\nEndCTCPhysicsStandard;\nStartCTCCameraPointScripted;\nCutInto FALSE;\nCutOutOf FALSE;\nTestAngleBeforeActivation FALSE;\nSelfTerminate TRUE;\nHeroIsSubject FALSE;\nFOV 72.0;\nIsCoordBaseRelativeToParent TRUE;\nCoordBase C3DCoordF(0,0,0);\nCoordAxisUp C3DCoordF(0,0,1);\nCoordAxisFwd C3DCoordF(1,0,0);\nUsingRelativeCoords FALSE;\nUsingRelativeOrientation FALSE;\nLookDirection.X 1.0;\nLookDirection.Y 0.0;\nLookDirection.Z 0.0;\nLookDirectionEnd.X 1.0;\nLookDirectionEnd.Y 0.0;\nLookDirectionEnd.Z 0.0;\nStartPos.X 0;\nStartPos.Y 0;\nStartPos.Z 0;\nEndPos.X 0;\nEndPos.Y 0;\nEndPos.Z 0;\nTransitionTime 0;\nEndCTCCameraPointScripted;\nEndThing;\nXXXSectionEnd;\n";}
 static int[] run(NativeScene scene,Context context)throws Exception{
  ByteArrayOutputStream data=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("scripted-camera-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)data.write(b,0,n);}JSONArray cases=new JSONObject(new String(data.toByteArray(),"UTF-8")).getJSONArray("cases");JSONObject initial=WorldState.capture(scene,"own-camera-source-probe");int values=0,rejected=0;
  try{
   LinkedHashSet<String> sections=new LinkedHashSet<>();String[] current=scene.worldSections();if(current!=null)Collections.addAll(sections,current);for(int i=0;i<cases.length();i++)sections.add(cases.getJSONObject(i).getString("section"));scene.setWorldSections(sections.toArray(new String[0]));
   for(int i=0;i<cases.length();i++){
    JSONObject expected=cases.getJSONObject(i);NativeScriptedCameraPoint point=scene.scriptedCameraPointByUid(expected.getString("uid"));check(point!=null,"Missing source camera "+i);check(point.uid.equals(expected.getString("uid"))&&point.script.equals(expected.getString("script"))&&point.definition.equals(expected.getString("definition"))&&point.section.equals(expected.getString("section")),"Camera identity "+i);check(point.flags==expected.getInt("flags"),"Camera flags "+i);
    float[] actual=point.values();JSONArray bits=expected.getJSONArray("bits");check(actual.length==38&&bits.length()==38,"Camera shape");for(int k=0;k<38;k++){check(Float.floatToRawIntBits(actual[k])==(int)bits.getLong(k),"Camera source float bits "+i+"/"+k);values++;}
    float fov=point.fov();actual[0]=0;check(point.fov()==fov,"Camera values array shared");
   }
   NativeScriptedCameraPoint first=scene.scriptedCameraPoint("CAM_OIF_SHOT1");check(first!=null&&first.uid.equals("18446741874686308397")&&first.fov()==72f&&first.transitionTime()==0&&first.flags==40,"Actual Macro6 camera metadata");
   int[] configuration=first.controllerConfiguration(15,-1,53);check(configuration.length==2&&configuration[0]==0&&configuration[1]==Float.floatToRawIntBits(.2f),"Actual camera controller configuration");
   float[] evaluated=first.evaluateVectors(first.parentWorldPosition(),null,null);check(evaluated.length==15&&Arrays.equals(Arrays.copyOfRange(evaluated,9,12),first.parentWorldPosition())&&Arrays.equals(Arrays.copyOfRange(evaluated,12,15),first.parentWorldPosition()),"Actual camera position getter");check(Arrays.equals(Arrays.copyOfRange(evaluated,3,6),Arrays.copyOfRange(first.values(),11,14)),"Actual camera direction getter");
   check(Arrays.equals(first.parentWorldPosition(),new float[]{3537.488281f,928.993286f,14.623255f}),"Camera used another map origin or local coordinates");check(scene.scriptedCameraPoint("cam_oif_shot1")==null&&scene.scriptedCameraPoint("own_missing_camera")==null,"Camera query matching");
   scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","CAM_OIF_SHOT1","NULL");boolean ambiguous=false;try{scene.scriptedCameraPoint("CAM_OIF_SHOT1");}catch(IllegalStateException expected){ambiguous=true;}check(ambiguous&&scene.scriptedCameraPointByUid(first.uid)!=null,"Camera/runtime ambiguity or UID lookup");
   scene.setWorldSections(new String[0]);check(scene.scriptedCameraPointByUid(first.uid)==null,"Inactive camera resolved");
   String source=fixture();NativeScriptedCameraPoint own=NativeScriptedCameraPoint.inspect(source.getBytes("US-ASCII"),new float[]{10,20,30},"1");check(own.flags==40&&Arrays.equals(own.parentWorldPosition(),new float[]{13,24,35}),"Own camera origin fixture");
   String signed=source.replace("LookDirection.Z 0.0;","LookDirection.Z -0.0;");check(Float.floatToRawIntBits(NativeScriptedCameraPoint.inspect(signed.getBytes("US-ASCII"),new float[3],"1").values()[13])==0x80000000,"Camera negative zero lost");
   String[] malformed={source.replace("FOV 72.0;","FOV NaN;"),source.replace("FOV 72.0;", ""),source.replace("CutInto FALSE;","CutInto 1;"),source.replace("CoordBase C3DCoordF(0,0,0);","CoordBase C3DCoordF(0,0);"),source.replace("FOV 72.0;","FOV 72.0;\nFOV 60.0;"),source.replace("FOV 72.0;","FOV 72.0;\nUnknownField 1;"),source.replace("RHSetUpZ 1;",""),source.replace("EndCTCCameraPointScripted;","EndCTCCameraPointScripted;\nStartCTCCameraPointScripted;\nEndCTCCameraPointScripted;")};
   for(String invalid:malformed){boolean failed=false;try{NativeScriptedCameraPoint.inspect(invalid.getBytes("US-ASCII"),new float[3],"1");}catch(IllegalStateException expected){failed=true;}check(failed,"Malformed camera accepted");rejected++;}
   for(float[] origin:new float[][]{null,new float[2],{Float.NaN,0,0}}){boolean failed=false;try{NativeScriptedCameraPoint.inspect(source.getBytes("US-ASCII"),origin,"1");}catch(IllegalStateException expected){failed=true;}check(failed,"Invalid map origin accepted");rejected++;}
   String without=source.replaceAll("(?s)StartCTCCameraPointScripted;.*?EndCTCCameraPointScripted;","");check(NativeScriptedCameraPoint.inspect(without.getBytes("US-ASCII"),new float[3],"1")==null,"Non-camera source invented camera");
   return new int[]{cases.length(),values,rejected};
  }finally{WorldState.restore(scene,initial,"own-camera-source-probe");}
 }
}
