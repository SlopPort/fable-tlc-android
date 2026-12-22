#include "camera-hero.hpp"
#include "camera-view-install.hpp"
#include "camera-view.hpp"
#include "scripted-camera-config.hpp"
#include "scripted-camera-controller.hpp"
#include "scripted-camera-pose.hpp"
#include "scripted-camera-math.hpp"
#include "cutscene-flags.hpp"
#include "cutscene-facing.hpp"
#include "cutscene-pause.hpp"
#include "cutscene.hpp"
#include "cutscene-lexer.hpp"
#include "cutscene-verbs.hpp"
#include "cutscene-frames.hpp"
#include "cutscene-float.hpp"
#include "cutscene-clock.hpp"
#include "cutscene-verb-groups.hpp"
#include "definition-payload.hpp"
#include "object-definition.hpp"
#include "static-object.hpp"
#include <jni.h>
#include <unistd.h>
#include <memory>
namespace {
using File=std::unique_ptr<FILE,decltype(&fclose)>;
template<size_t N> std::array<float,N> facingInput(JNIEnv* env,jfloatArray input){if(!input||env->GetArrayLength(input)!=N)throw std::runtime_error("Invalid facing shape");std::array<float,N> values;env->GetFloatArrayRegion(input,0,N,values.data());return values;}
template<size_t N> jfloatArray facingOutput(JNIEnv* env,const std::array<float,N>& values){auto result=env->NewFloatArray(N);if(result)env->SetFloatArrayRegion(result,0,N,values.data());return result;}
File openDefinition(int fd){int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid definition descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open definition descriptor");}return File(file,fclose);}
void failure(JNIEnv* env,const std::exception& e){if(!env->ExceptionCheck()){auto type=env->FindClass("java/io/IOException");if(type){env->ThrowNew(type,e.what());env->DeleteLocalRef(type);}}}
std::string query(JNIEnv* env,jstring text){if(!text||env->GetStringUTFLength(text)>256)throw std::runtime_error("Invalid definition query");auto raw=env->GetStringUTFChars(text,nullptr);if(!raw)throw std::runtime_error("Definition query read failed");std::string out(raw);env->ReleaseStringUTFChars(text,raw);return out;}
jobject record(JNIEnv* env,const slopport::DefinitionPayloadRecord& r){auto name=env->NewStringUTF(r.name.c_str()),type=env->NewStringUTF(r.type.c_str());auto bytes=env->NewByteArray(r.payload.size());if(!name||!type||!bytes)return nullptr;if(!r.payload.empty())env->SetByteArrayRegion(bytes,0,r.payload.size(),reinterpret_cast<const jbyte*>(r.payload.data()));auto klass=env->FindClass("org/slopport/fable/NativeDefinitionRecord");if(!klass)return nullptr;auto ctor=env->GetMethodID(klass,"<init>","(Ljava/lang/String;Ljava/lang/String;IJ[B)V");if(!ctor)return nullptr;auto out=env->NewObject(klass,ctor,name,type,jint(r.globalIndex),jlong(r.classIndex),bytes);env->DeleteLocalRef(name);env->DeleteLocalRef(type);env->DeleteLocalRef(bytes);env->DeleteLocalRef(klass);return out;}
}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeCutscene_facingRhs(JNIEnv* env,jclass,jfloatArray input){try{return facingOutput(env,slopport::cutsceneFacing(facingInput<3>(env,input)));}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeCutscene_facingAngles(JNIEnv* env,jclass,jfloatArray input){try{return facingOutput(env,slopport::cutsceneAngles(facingInput<6>(env,input)));}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeDefinitionBank_objectParameters(JNIEnv* env,jclass,jbyteArray bytes){try{if(!bytes)throw std::runtime_error("Missing OBJECT bytes");auto size=env->GetArrayLength(bytes);if(size>65536)throw std::runtime_error("OBJECT size limit");std::vector<uint8_t> raw(size);if(size)env->GetByteArrayRegion(bytes,0,size,reinterpret_cast<jbyte*>(raw.data()));if(env->ExceptionCheck())return nullptr;auto text=slopport::objectParametersJson(slopport::parseObjectParameters(raw));return env->NewStringUTF(text.c_str());}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeDefinitionBank_namedObjectParameters(JNIEnv* env,jclass,jint namesFd,jint gameFd,jstring name){try{auto wanted=query(env,name);if(wanted.empty())throw std::runtime_error("Missing OBJECT name");auto n=openDefinition(namesFd),g=openDefinition(gameFd);slopport::Input names(n.get()),game(g.get());auto r=slopport::readNamedDefinitionPayload(names,game,wanted,"OBJECT");auto text=slopport::objectParametersJson(slopport::parseObjectParameters(r.payload));return env->NewStringUTF(text.c_str());}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeDefinitionBank_named(JNIEnv* env,jclass,jint namesFd,jint gameFd,jstring name,jstring type){try{auto wanted=query(env,name),expected=query(env,type);auto n=openDefinition(namesFd),g=openDefinition(gameFd);slopport::Input names(n.get()),game(g.get());return record(env,slopport::readNamedDefinitionPayload(names,game,wanted,expected));}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeDefinitionBank_indexed(JNIEnv* env,jclass,jint namesFd,jint gameFd,jint index,jstring type){try{if(index<0)throw std::runtime_error("Definition index outside table");auto expected=query(env,type);auto n=openDefinition(namesFd),g=openDefinition(gameFd);slopport::Input names(n.get()),game(g.get());return record(env,slopport::readIndexedDefinitionPayload(names,game,uint32_t(index),expected));}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeDefinitionBank_namedStaticObjectMesh(JNIEnv* env,jclass,jint namesFd,jint gameFd,jint graphicsFd,jstring name,jstring bank){try{auto wanted=query(env,name),wantedBank=query(env,bank);if(wanted.empty()||wantedBank.compare(0,6,"MBANK_")!=0)throw std::runtime_error("Invalid static object mesh query");auto n=openDefinition(namesFd),g=openDefinition(gameFd),b=openDefinition(graphicsFd);slopport::Input names(n.get()),game(g.get()),graphics(b.get());auto resolved=slopport::resolveStaticObject(names,game,graphics,wanted,wantedBank);const auto& mesh=resolved.mesh;auto klass=env->FindClass("org/slopport/fable/NativeMeshBinding");if(!klass)return nullptr;auto ctor=env->GetMethodID(klass,"<init>","(Ljava/lang/String;Ljava/lang/String;JIJJ)V");if(!ctor)return nullptr;auto bankText=env->NewStringUTF(wantedBank.c_str()),meshText=env->NewStringUTF(mesh.name.c_str());if(!bankText||!meshText)return nullptr;auto out=env->NewObject(klass,ctor,bankText,meshText,jlong(mesh.id),jint(mesh.kind),jlong(mesh.offset),jlong(mesh.length));env->DeleteLocalRef(bankText);env->DeleteLocalRef(meshText);env->DeleteLocalRef(klass);return out;}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeCutscene_parse(JNIEnv* env,jclass,jbyteArray bytes){try{
 if(!bytes||env->GetArrayLength(bytes)>65536)throw std::runtime_error("Invalid cutscene payload");
 std::vector<uint8_t> raw(size_t(env->GetArrayLength(bytes)));
 if(!raw.empty())env->GetByteArrayRegion(bytes,0,jsize(raw.size()),reinterpret_cast<jbyte*>(raw.data()));
 if(env->ExceptionCheck())return nullptr;const auto arrays=slopport::parseCutscene(raw);
 auto stringType=env->FindClass("java/lang/String");if(!stringType)return nullptr;
 auto arrayType=env->FindClass("[Ljava/lang/String;");if(!arrayType){env->DeleteLocalRef(stringType);return nullptr;}
 auto result=env->NewObjectArray(jsize(arrays.size()),arrayType,nullptr);env->DeleteLocalRef(arrayType);
 if(!result){env->DeleteLocalRef(stringType);return nullptr;}
 for(size_t field=0;field<arrays.size();++field){
  auto values=env->NewObjectArray(jsize(arrays[field].size()),stringType,nullptr);if(!values)return nullptr;
  for(size_t i=0;i<arrays[field].size();++i){
   auto value=env->NewStringUTF(arrays[field][i].c_str());if(!value)return nullptr;
   env->SetObjectArrayElement(values,jsize(i),value);env->DeleteLocalRef(value);if(env->ExceptionCheck())return nullptr;
  }
  env->SetObjectArrayElement(result,jsize(field),values);env->DeleteLocalRef(values);if(env->ExceptionCheck())return nullptr;
 }
 env->DeleteLocalRef(stringType);return result;
 }catch(const std::exception& e){failure(env,e);return nullptr;}}

namespace {
slopport::CutscenePause& pauseState(jlong h){if(!h)throw std::runtime_error("Closed cutscene pause");return *reinterpret_cast<slopport::CutscenePause*>(h);}
}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeCutscenePause_create(JNIEnv* env,jclass,jfloat seconds){try{return reinterpret_cast<jlong>(new slopport::CutscenePause(seconds));}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeCutscenePause_destroy(JNIEnv*,jclass,jlong h){delete reinterpret_cast<slopport::CutscenePause*>(h);}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutscenePause_needsSkipCheck(JNIEnv* env,jclass,jlong h){try{return pauseState(h).needsSkipCheck();}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutscenePause_finished(JNIEnv* env,jclass,jlong h){try{return pauseState(h).finished();}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutscenePause_advance(JNIEnv* env,jclass,jlong h,jboolean skipped){try{return pauseState(h).advance(skipped);}catch(const std::exception& e){failure(env,e);return false;}}

namespace {
std::string cutsceneToken(JNIEnv* env,jstring value){
 if(!value)return {};if(env->GetStringUTFLength(value)>32768)throw std::runtime_error("Cutscene token size limit");
 const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read cutscene token");
 std::string result(raw);env->ReleaseStringUTFChars(value,raw);return result;
}
}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeCutscene_tokenFlags(JNIEnv* env,jclass,jstring value){try{return jint(slopport::cutsceneTokenFlags(cutsceneToken(env,value)));}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeCutscene_createFlags(JNIEnv* env,jclass,jstring fourth,jstring seventh){try{
 const auto flags=slopport::cutsceneCreateFlags(cutsceneToken(env,fourth),cutsceneToken(env,seventh));
 return (flags.trackCreatedThing?1:0)|(flags.attachScriptController?2:0);
 }catch(const std::exception& e){failure(env,e);return 0;}}

extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeCutsceneLexer_create(JNIEnv* env,jclass){try{return reinterpret_cast<jlong>(new slopport::CutsceneLexer());}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeCutsceneLexer_destroy(JNIEnv*,jclass,jlong h){delete reinterpret_cast<slopport::CutsceneLexer*>(h);}
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeCutsceneLexer_parse(JNIEnv* env,jclass,jlong h,jstring line){try{
 if(!h||!line)throw std::runtime_error("Invalid cutscene lexer input");auto values=reinterpret_cast<slopport::CutsceneLexer*>(h)->parse(cutsceneToken(env,line));
 auto type=env->FindClass("java/lang/String");if(!type)return nullptr;auto out=env->NewObjectArray(jsize(values.size()),type,nullptr);env->DeleteLocalRef(type);if(!out)return nullptr;
 for(size_t i=0;i<values.size();++i){auto value=env->NewStringUTF(values[i].c_str());if(!value)return nullptr;env->SetObjectArrayElement(out,jsize(i),value);env->DeleteLocalRef(value);if(env->ExceptionCheck())return nullptr;}return out;
 }catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeCutscene_firstVerbPrefix(JNIEnv* env,jclass,jstring dispatch){try{
 if(!dispatch)throw std::runtime_error("Missing cutscene dispatch text");const auto text=cutsceneToken(env,dispatch);
 for(unsigned char c:text)if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene dispatch character");
 const auto prefix=slopport::firstCutsceneVerbPrefix(text);return env->NewStringUTF(std::string(prefix).c_str());
 }catch(const std::exception& e){failure(env,e);return nullptr;}}

namespace {slopport::CutsceneFrames& frameState(jlong h){if(!h)throw std::runtime_error("Closed cutscene frames");return *reinterpret_cast<slopport::CutsceneFrames*>(h);}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeCutscene_integerToken(JNIEnv* env,jclass,jstring token){try{return slopport::cutsceneInteger(cutsceneToken(env,token));}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeCutsceneFrames_create(JNIEnv* env,jclass,jstring token){try{return reinterpret_cast<jlong>(new slopport::CutsceneFrames(cutsceneToken(env,token)));}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeCutsceneFrames_destroy(JNIEnv*,jclass,jlong h){delete reinterpret_cast<slopport::CutsceneFrames*>(h);}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutsceneFrames_finished(JNIEnv* env,jclass,jlong h){try{return frameState(h).finished();}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeCutsceneFrames_remaining(JNIEnv* env,jclass,jlong h){try{return frameState(h).remaining();}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutsceneFrames_advance(JNIEnv* env,jclass,jlong h){try{return frameState(h).advance();}catch(const std::exception& e){failure(env,e);return false;}}

extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeCutscene_floatToken53(JNIEnv* env,jclass,jstring token){try{return slopport::cutsceneFloat53(cutsceneToken(env,token));}catch(const std::exception& e){failure(env,e);return 0;}}

namespace {slopport::CutsceneClockPause& clockState(jlong h){if(!h)throw std::runtime_error("Closed clock pause");return *reinterpret_cast<slopport::CutsceneClockPause*>(h);}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutscene_clockToken(JNIEnv* env,jclass,jstring token){try{return slopport::cutsceneWord(cutsceneToken(env,token),"clock");}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_create(JNIEnv* env,jclass,jfloat seconds,jdouble start){try{return reinterpret_cast<jlong>(new slopport::CutsceneClockPause(seconds,start));}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_destroy(JNIEnv*,jclass,jlong h){delete reinterpret_cast<slopport::CutsceneClockPause*>(h);}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_ready(JNIEnv* env,jclass,jlong h,jdouble now){try{return clockState(h).ready(now);}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_finished(JNIEnv* env,jclass,jlong h){try{return clockState(h).finished();}catch(const std::exception& e){failure(env,e);return false;}}
extern "C" JNIEXPORT jdouble JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_deadline(JNIEnv* env,jclass,jlong h){try{return clockState(h).deadline();}catch(const std::exception& e){failure(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeCutsceneClockPause_cancel(JNIEnv* env,jclass,jlong h){try{clockState(h).cancel();}catch(const std::exception& e){failure(env,e);}}

extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeCutscene_verbGroups(JNIEnv* env,jclass,jstring dispatch){try{
 if(!dispatch)throw std::runtime_error("Missing cutscene dispatch text");const auto text=cutsceneToken(env,dispatch);
 for(unsigned char c:text)if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene dispatch character");
 const auto groups=slopport::cutsceneVerbGroups(text);auto type=env->FindClass("java/lang/String");if(!type)return nullptr;auto out=env->NewObjectArray(jsize(groups.size()),type,nullptr);env->DeleteLocalRef(type);if(!out)return nullptr;
 for(size_t i=0;i<groups.size();++i){auto value=env->NewStringUTF(std::string(groups[i]).c_str());if(!value)return nullptr;env->SetObjectArrayElement(out,jsize(i),value);env->DeleteLocalRef(value);if(env->ExceptionCheck())return nullptr;}return out;
 }catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeCutscene_cameraVectors(JNIEnv* env,jclass,jfloatArray input,jint flags,jint options){try{
 if((flags&~192)||(options&~3))throw std::runtime_error("Unsupported camera transform flags");
 const auto v=facingInput<15>(env,input);for(float x:v)if(!std::isfinite(x))throw std::runtime_error("Nonfinite camera vector");
 slopport::CameraVector value={v[0],v[1],v[2]},origin={v[3],v[4],v[5]},axis={v[6],v[7],v[8]},reference={v[9],v[10],v[11]},base={v[12],v[13],v[14]};
 auto direction=slopport::cameraOrientation(value,axis,(flags&128)!=0,(options&2)?&reference:nullptr);
 auto position=slopport::cameraCoordinates(value,origin,axis,flags,(options&1)?&base:nullptr,(options&2)?&reference:nullptr);
 return facingOutput(env,std::array<float,6>{direction[0],direction[1],direction[2],position[0],position[1],position[2]});
}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeCutscene_cameraPose(JNIEnv* env,jclass,jfloatArray input,jint flags,jfloatArray parent,jfloatArray base,jfloatArray reference){try{
 if(flags&~255)throw std::runtime_error("Unsupported camera point flags");
 auto source=facingInput<38>(env,input);auto current=facingInput<3>(env,parent);slopport::CameraVector offset{},forward{};
 if(base)offset=facingInput<3>(env,base);if(reference)forward=facingInput<3>(env,reference);
 for(float x:source)if(!std::isfinite(x))throw std::runtime_error("Nonfinite camera source");
 for(const auto& vector:{current,offset,forward})for(float x:vector)if(!std::isfinite(x))throw std::runtime_error("Nonfinite camera pose input");
 return facingOutput(env,slopport::cameraPose(source,unsigned(flags),current,base?&offset:nullptr,reference?&forward:nullptr));
}catch(const std::exception& e){failure(env,e);return nullptr;}}

namespace {
std::array<jint,16> controllerWords(const slopport::ScriptedCameraController& state){std::array<jint,16> out{};for(unsigned i=0;i<3;++i){out[i]=slopport::sphereBits(state.eyeDelta[i]);out[3+i]=slopport::sphereBits(state.targetDelta[i]);out[6+i]=slopport::sphereBits(state.target[i]);out[9+i]=slopport::sphereBits(state.initialEye[i]);}out[12]=state.deadline;out[13]=slopport::sphereBits(state.fov);out[14]=state.stationary;out[15]=state.selfTerminate;return out;}
slopport::ScriptedCameraController controllerState(JNIEnv* env,jintArray input){if(!input||env->GetArrayLength(input)!=16)throw std::runtime_error("Invalid camera controller state");std::array<jint,16> words;env->GetIntArrayRegion(input,0,16,words.data());slopport::ScriptedCameraController out;
 for(unsigned i=0;i<12;++i)if(!std::isfinite(slopport::sphereFloat(words[i])))throw std::runtime_error("Nonfinite camera controller state");
 for(unsigned i=0;i<3;++i){out.eyeDelta[i]=slopport::sphereFloat(words[i]);out.targetDelta[i]=slopport::sphereFloat(words[3+i]);out.target[i]=slopport::sphereFloat(words[6+i]);out.initialEye[i]=slopport::sphereFloat(words[9+i]);}
 out.deadline=words[12];out.fov=slopport::sphereFloat(words[13]);if(!std::isfinite(out.fov)||words[14]<0||words[14]>1||words[15]<0||words[15]>1)throw std::runtime_error("Invalid camera controller metadata");out.stationary=words[14]!=0;out.selfTerminate=words[15]!=0;return out;}
template<size_t N> jintArray controllerOutput(JNIEnv* env,const std::array<jint,N>& words){auto out=env->NewIntArray(N);if(out)env->SetIntArrayRegion(out,0,N,words.data());return out;}
}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraController_initialize(JNIEnv* env,jclass,jfloatArray input,jint now,jint duration,jfloat fov,jboolean terminate){try{auto vectors=facingInput<12>(env,input);for(float x:vectors)if(!std::isfinite(x))throw std::runtime_error("Nonfinite camera controller vector");if(!std::isfinite(fov))throw std::runtime_error("Nonfinite camera controller FOV");return controllerOutput(env,controllerWords(slopport::ScriptedCameraController::create(vectors,now,duration,fov,terminate!=0)));}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraController_advance(JNIEnv* env,jclass,jintArray input,jfloatArray owner,jint now,jfloatArray subject){try{auto state=controllerState(env,input);auto eye=facingInput<3>(env,owner);slopport::CameraVector position{};if(subject)position=facingInput<3>(env,subject);for(const auto& vector:{eye,position})for(float x:vector)if(!std::isfinite(x))throw std::runtime_error("Nonfinite camera controller update");state.update(eye,now,subject?&position:nullptr);auto words=controllerWords(state);std::array<jint,21> out{};std::copy(words.begin(),words.end(),out.begin());for(unsigned i=0;i<3;++i)out[16+i]=slopport::sphereBits(eye[i]);out[19]=slopport::sphereBits(state.fov);out[20]=state.finished(now);return controllerOutput(env,out);}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraController_configuration(JNIEnv* env,jclass,jfloat fov,jfloat transition,jfloat overrideFov,jint frequency,jint precision){try{const auto config=slopport::cameraConfig(fov,transition,overrideFov,frequency,unsigned(precision));return controllerOutput(env,std::array<jint,2>{config.duration,jint(slopport::sphereBits(config.fovTurns))});}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraController_reset(JNIEnv* env,jclass,jintArray input,jint now){try{const auto state=controllerState(env,input);const auto eye=state.resetEye();const auto words=controllerWords(state);std::array<jint,21> out{};std::copy(words.begin(),words.end(),out.begin());for(unsigned i=0;i<3;++i)out[16+i]=slopport::sphereBits(eye[i]);out[19]=slopport::sphereBits(state.fov);out[20]=state.finished(now);return controllerOutput(env,out);}catch(const std::exception& e){failure(env,e);return nullptr;}}

namespace {
slopport::CameraViewWords cameraViewInput(JNIEnv* env,jintArray input){if(!input||env->GetArrayLength(input)!=14)throw std::runtime_error("Invalid camera view shape");std::array<jint,14> raw;env->GetIntArrayRegion(input,0,14,raw.data());slopport::CameraViewWords view;for(unsigned i=0;i<14;++i)view[i]=uint32_t(raw[i]);return view;}
jintArray cameraViewOutput(JNIEnv* env,const slopport::CameraViewWords& view){std::array<jint,14> raw;for(unsigned i=0;i<14;++i)raw[i]=jint(view[i]);return controllerOutput(env,raw);}
}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraView_pointAt(JNIEnv* env,jclass,jintArray input,jfloatArray target){try{return cameraViewOutput(env,slopport::cameraViewPointAt(cameraViewInput(env,input),facingInput<3>(env,target)));}catch(const std::exception& e){failure(env,e);return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraView_setFov(JNIEnv* env,jclass,jintArray input,jint fov,jint auxiliary){try{return cameraViewOutput(env,slopport::cameraViewFov(cameraViewInput(env,input),uint32_t(fov),uint32_t(auxiliary)));}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraView_pointAtRoll(JNIEnv* env,jclass,jintArray input,jfloatArray target,jfloat turns){try{const auto aimed=slopport::cameraViewPointAt(cameraViewInput(env,input),facingInput<3>(env,target));return cameraViewOutput(env,slopport::cameraViewRoll(aimed,turns));}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeCameraView_stageShotWords(JNIEnv* env,jclass,jintArray input,jfloatArray eyeInput,jfloatArray targetInput,jint fov,jfloat roll,jboolean present,jint flags,jint type,jfloat measurement){try{if(flags<0||flags>255||type<0||type>255)throw std::runtime_error("Invalid camera subject flags");const auto value=slopport::cameraStageView(cameraViewInput(env,input),facingInput<3>(env,eyeInput),facingInput<3>(env,targetInput),uint32_t(fov),roll,present!=0,uint8_t(flags),uint8_t(type),measurement);const auto words=slopport::cameraInstallationWords(value);std::array<jint,47> raw;for(unsigned i=0;i<47;++i)raw[i]=jint(words[i]);return controllerOutput(env,raw);}catch(const std::exception& e){failure(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeCameraHero_geometry(JNIEnv* env,jclass,jfloatArray input,jboolean found){try{const auto v=facingInput<12>(env,input);for(float x:v)if(!std::isfinite(x))throw std::runtime_error("Nonfinite Hero geometry sample");return facingOutput(env,slopport::cameraHeroGeometry({v[0],v[1],v[2]},{v[3],v[4],v[5]},found!=0,{v[6],v[7],v[8]},{v[9],v[10],v[11]}));}catch(const std::exception& e){failure(env,e);return nullptr;}}
