#include "environment-policy.hpp"
#include "lighting-lookup.hpp"
#include "textures.hpp"
#include <jni.h>
#include <unistd.h>
#include <memory>

namespace {
using File=std::unique_ptr<FILE,decltype(&fclose)>;
File openDescriptor(int fd) {
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Cannot duplicate archive descriptor");
 FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open archive descriptor");}
 return File(f,fclose);
}
void fail(JNIEnv* env,const std::exception& e) {
 if(!env->ExceptionCheck()){auto type=env->FindClass("java/io/IOException");if(type){env->ThrowNew(type,e.what());env->DeleteLocalRef(type);}}
}
std::vector<uint8_t> bytes(JNIEnv* env,jbyteArray source,size_t cap) {
 if(!source)throw std::runtime_error("Missing byte buffer");
 auto size=env->GetArrayLength(source);
 if(size<0||size_t(size)>cap)throw std::runtime_error("Byte buffer exceeds limit");
 std::vector<uint8_t> out(size);if(size)env->GetByteArrayRegion(source,0,size,reinterpret_cast<jbyte*>(out.data()));
 return out;
}
jbyteArray array(JNIEnv* env,const std::vector<uint8_t>& data) {
 auto out=env->NewByteArray(data.size());
 if(out&&!data.empty())env->SetByteArrayRegion(out,0,data.size(),reinterpret_cast<const jbyte*>(data.data()));
 return out;
}
}
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeTextureBank_indexNative(JNIEnv* env,jclass,jint fd) {
 try {
  auto file=openDescriptor(fd);slopport::Input input(file.get());auto entries=slopport::textureIndex(input);
  auto type=env->FindClass("org/slopport/fable/TextureBank$Entry");if(!type)return nullptr;
  auto ctor=env->GetMethodID(type,"<init>","(Ljava/lang/String;JJ[B)V");if(!ctor)return nullptr;
  auto out=env->NewObjectArray(entries.size(),type,nullptr);if(!out)return nullptr;
  for(size_t i=0;i<entries.size();++i) {
   const auto& e=entries[i];auto name=env->NewStringUTF(e.name.c_str());auto info=array(env,e.info);
   if(!name||!info)return nullptr;
   auto entry=env->NewObject(type,ctor,name,jlong(e.offset),jlong(e.length),info);
   if(!entry||env->ExceptionCheck())return nullptr;
   env->SetObjectArrayElement(out,i,entry);env->DeleteLocalRef(entry);env->DeleteLocalRef(name);env->DeleteLocalRef(info);
   if(env->ExceptionCheck())return nullptr;
  }
  env->DeleteLocalRef(type);return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeTextureBank_loadNative(JNIEnv* env,jclass,jint fd,jlong offset,jlong length,jbyteArray descriptor,jint maxDimension,jboolean compressedBase) {
 try {
  if(offset<16||length<0)throw std::runtime_error("Invalid texture range");
  auto info=bytes(env,descriptor,34);if(env->ExceptionCheck())return nullptr;
  slopport::TextureEntry entry("",offset,length,std::move(info));
  auto file=openDescriptor(fd);slopport::Input input(file.get());auto image=slopport::loadTexture(input,entry,maxDimension,compressedBase);
  auto type=env->FindClass("org/slopport/fable/TextureBank$Image");if(!type)return nullptr;
  auto ctor=env->GetMethodID(type,"<init>","(III[BJ)V");if(!ctor)return nullptr;
  auto rgba=array(env,image.rgba);if(!rgba)return nullptr;
  auto out=env->NewObject(type,ctor,jint(image.width),jint(image.height),jint(image.mip),rgba,jlong(image.bytesRead));
  env->DeleteLocalRef(rgba);env->DeleteLocalRef(type);return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeTextureBank_decode(JNIEnv* env,jclass,jbyteArray source,jint width,jint height,jint format) {
 try {auto input=bytes(env,source,4*1024*1024);if(env->ExceptionCheck())return nullptr;return array(env,slopport::decodePixels(input,width,height,format));}
 catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeTextureBank_decompressLzo(JNIEnv* env,jclass,jbyteArray source,jint expected) {
 try {
  if(expected<0||expected>4*1024*1024)throw std::runtime_error("Invalid LZO output size");
  auto input=bytes(env,source,4*1024*1024);if(env->ExceptionCheck())return nullptr;
  auto output=slopport::decodeLzo(input,expected);if(output.size()!=size_t(expected))throw std::runtime_error("LZO output size mismatch");
  return array(env,output);
 }catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeTextureBank_decompressFable(JNIEnv* env,jclass,jbyteArray source,jint expected) {
 try {
  if(expected<3||expected>4*1024*1024)throw std::runtime_error("Invalid Fable output size");
  auto input=bytes(env,source,4*1024*1024);if(env->ExceptionCheck())return nullptr;
  return array(env,slopport::decodeFableMip(input,expected));
 }catch(const std::exception& e){fail(env,e);return nullptr;}
}

extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeTextureBank_worldPixels(JNIEnv* env,jclass,jint fd,jint id){try{
 if(id<=0)throw std::runtime_error("Invalid world texture ID");auto file=openDescriptor(fd);slopport::Input input(file.get());auto entries=slopport::textureIndex(input);auto image=slopport::loadTexture(input,slopport::worldTextureEntry(entries,uint32_t(id)),512);return array(env,image.rgba);
}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeTextureBank_lightingPixels(JNIEnv* env,jclass,jbyteArray source){try{auto input=bytes(env,source,4*1024*1024);if(env->ExceptionCheck())return nullptr;return array(env,slopport::decodeLightingLookup(input).rgba);}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeTextureBank_lightingRow(JNIEnv* env,jclass,jbyteArray source,jint row){try{if(row<0)throw std::runtime_error("Negative lighting row");auto input=bytes(env,source,4*1024*1024);if(env->ExceptionCheck())return nullptr;auto values=slopport::decodeLightingLookup(input).row(uint32_t(row));auto out=env->NewFloatArray(values.size());if(out)env->SetFloatArrayRegion(out,0,values.size(),values.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeTextureBank_environmentPolicy(JNIEnv* env,jclass,jint namesFd,jint gameFd){try{auto namesFile=openDescriptor(namesFd),gameFile=openDescriptor(gameFd);slopport::Input names(namesFile.get()),game(gameFile.get());auto p=slopport::readEnvironmentLookupPolicy(names,game);std::string out="{\"texture\":\""+p.texture+"\",\"rows\":[";for(size_t i=0;i<4;++i){if(i)out+=",";out+=std::to_string(p.rows[i]);}out+="],\"verified_tags\":62}";return env->NewStringUTF(out.c_str());}catch(const std::exception& e){fail(env,e);return nullptr;}}
