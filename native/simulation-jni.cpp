#include "simulation.hpp"
#include <jni.h>
#include <memory>

static slopport::Simulation& state(jlong handle) {
 if(!handle)throw std::runtime_error("Simulation is closed");
 return *reinterpret_cast<slopport::Simulation*>(static_cast<intptr_t>(handle));
}
static void fail(JNIEnv* env,const std::exception& error) {
 if(env->ExceptionCheck())return;
 auto type=env->FindClass("java/lang/IllegalStateException");
 if(type){env->ThrowNew(type,error.what());env->DeleteLocalRef(type);}
}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeSimulation_create(JNIEnv* env,jclass) {
 try{return reinterpret_cast<intptr_t>(new slopport::Simulation());}catch(const std::exception& error){fail(env,error);return 0;}
}
extern "C" JNIEXPORT jdoubleArray JNICALL Java_org_slopport_fable_NativeSimulation_advance(JNIEnv* env,jclass,jlong handle,jlong now) {
 try{
  if(now<0)throw std::runtime_error("Negative simulation timestamp");
  auto& sim=state(handle);sim.frame(uint64_t(now));auto values=sim.snapshot();auto p=sim.interpolated();
  jdouble data[11];for(size_t i=0;i<8;++i)data[i]=values[i];for(size_t i=0;i<3;++i)data[8+i]=p[i];
  auto result=env->NewDoubleArray(11);if(result)env->SetDoubleArrayRegion(result,0,11,data);return result;
 }catch(const std::exception& error){fail(env,error);return nullptr;}
}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeSimulation_reset(JNIEnv* env,jclass,jlong handle) {
 try{state(handle).resetClock();}catch(const std::exception& error){fail(env,error);}
}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeSimulation_destroy(JNIEnv*,jclass,jlong handle) {
 delete reinterpret_cast<slopport::Simulation*>(static_cast<intptr_t>(handle));
}
