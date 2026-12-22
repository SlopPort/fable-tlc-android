#include "prologue.hpp"
#include <jni.h>
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeQuestRules_fatherIntroBoundary(JNIEnv* env,jclass,jint flag,jboolean reached) {
 if(flag<0||flag>255){auto type=env->FindClass("java/io/IOException");if(type){env->ThrowNew(type,"Father intro flag must be a byte");env->DeleteLocalRef(type);}return nullptr;}
 const auto result=slopport::fatherIntroBoundary(uint8_t(flag),reached);
 const jint values[]={jint(result.needsIntro),result.flagAfter,jint(result.needsIntroAfter)};
 auto array=env->NewIntArray(3);if(array)env->SetIntArrayRegion(array,0,3,values);return array;
}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeQuestRules_replayFatherIntro(JNIEnv* env,jclass,jint initial,jintArray events) {
 try {
  if(initial<0||initial>255||!events)throw std::runtime_error("Invalid replay initial state or inputs");
  jsize count=env->GetArrayLength(events);if(count>4096)throw std::runtime_error("Replay exceeds 4096 events");
  std::vector<jint> raw(count);if(count)env->GetIntArrayRegion(events,0,count,raw.data());if(env->ExceptionCheck())return nullptr;
  std::vector<uint8_t> inputs;inputs.reserve(count);
  for(jint value:raw){if(value<0||value>1)throw std::runtime_error("Unknown father replay input");inputs.push_back(uint8_t(value));}
  auto trace=slopport::replayFatherIntro(uint8_t(initial),inputs);std::vector<jint> flat;flat.reserve(trace.size()*6);
  for(const auto& frame:trace){flat.push_back(frame.step);flat.push_back(frame.before);flat.push_back(frame.reached);flat.push_back(frame.result.needsIntro);flat.push_back(frame.result.flagAfter);flat.push_back(frame.result.needsIntroAfter);}
  auto out=env->NewIntArray(flat.size());if(out&&!flat.empty())env->SetIntArrayRegion(out,0,flat.size(),flat.data());return out;
 }catch(const std::exception& error){if(!env->ExceptionCheck()){auto type=env->FindClass("java/io/IOException");if(type){env->ThrowNew(type,error.what());env->DeleteLocalRef(type);}}return nullptr;}
}
