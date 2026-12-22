#include "world.hpp"
#include "level.hpp"
#include "terrain.hpp"
#include "mesh.hpp"
#include "static-object.hpp"
#include "placements.hpp"
#include "world-layout.hpp"
#include "map-placements.hpp"
#include <jni.h>
#include <unistd.h>
#include <memory>

namespace {
using File=std::unique_ptr<FILE,decltype(&fclose)>;
File openWorld(int fd) {
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Cannot duplicate WAD descriptor");
 FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open WAD descriptor");}
 return File(raw,fclose);
}
void worldFailure(JNIEnv* env,const std::exception& error) {
 if(!env->ExceptionCheck()){auto type=env->FindClass("java/io/IOException");if(type){env->ThrowNew(type,error.what());env->DeleteLocalRef(type);}}
}
}
namespace {
std::vector<uint8_t> boundedWorldText(JNIEnv* env,jbyteArray source,size_t limit){
 if(!source||size_t(env->GetArrayLength(source))>limit)throw std::runtime_error("Invalid world text source");jsize size=env->GetArrayLength(source);std::vector<uint8_t> bytes(size);if(size)env->GetByteArrayRegion(source,0,size,reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())throw std::runtime_error("World text input read failed");return bytes;
}
std::vector<slopport::PlacementRecord> placementInput(JNIEnv* env,jbyteArray source){return slopport::parsePlacements(boundedWorldText(env,source,8*1024*1024));}
}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeWorldBank_worldLayout(JNIEnv* env,jclass,jbyteArray source){try{auto text=slopport::worldLayoutReport(slopport::parseWorldLayout(boundedWorldText(env,source,4*1024*1024)));return env->NewStringUTF(text.c_str());}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeWorldBank_worldPlacementMatrices(JNIEnv* env,jclass,jbyteArray world,jbyteArray tng,jstring level,jfloat appearance){try{
 if(!level||env->GetStringUTFLength(level)>4096)throw std::runtime_error("Invalid WLD level query");const char* raw=env->GetStringUTFChars(level,nullptr);if(!raw)return nullptr;std::string query(raw);env->ReleaseStringUTFChars(level,raw);auto layout=slopport::parseWorldLayout(boundedWorldText(env,world,4*1024*1024));auto origin=slopport::worldLayoutMap(layout,query).origin;auto values=slopport::placementMatrices(placementInput(env,tng),origin,appearance);auto out=env->NewFloatArray(values.size());if(out&&!values.empty())env->SetFloatArrayRegion(out,0,values.size(),values.data());return out;
}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeWorldBank_placements(JNIEnv* env,jclass,jbyteArray source){try{auto text=slopport::placementsReport(placementInput(env,source));return env->NewStringUTF(text.c_str());}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeWorldBank_loadMapPlacements(JNIEnv* env,jclass,jint fd,jbyteArray world,jstring level,jfloat appearance){try{
 if(!level||env->GetStringUTFLength(level)>4096)throw std::runtime_error("Invalid WLD level query");slopport::coordinates::finite(appearance);const char* raw=env->GetStringUTFChars(level,nullptr);if(!raw)return nullptr;std::string query(raw);env->ReleaseStringUTFChars(level,raw);
 auto layout=slopport::parseWorldLayout(boundedWorldText(env,world,4*1024*1024));auto file=openWorld(fd);slopport::Input input(file.get());auto loaded=slopport::loadMapPlacements(input,layout,query);auto values=slopport::placementMatrices(loaded.records,loaded.map.origin,appearance);auto json=slopport::mapPlacementsReport(loaded);
 auto report=env->NewStringUTF(json.c_str());auto matrices=env->NewFloatArray(values.size());if(!report||!matrices)return nullptr;if(!values.empty())env->SetFloatArrayRegion(matrices,0,values.size(),values.data());auto type=env->FindClass("org/slopport/fable/NativeMapPlacements");if(!type)return nullptr;auto ctor=env->GetMethodID(type,"<init>","(Ljava/lang/String;[F)V");if(!ctor)return nullptr;auto out=env->NewObject(type,ctor,report,matrices);env->DeleteLocalRef(report);env->DeleteLocalRef(matrices);env->DeleteLocalRef(type);return out;
}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeWorldBank_placementMatrices(JNIEnv* env,jclass,jbyteArray source,jfloatArray origin,jfloat appearance){try{
 if(!origin||env->GetArrayLength(origin)!=3)throw std::runtime_error("Expected map origin XYZ");slopport::coordinates::Vec3 offset;env->GetFloatArrayRegion(origin,0,3,offset.data());if(env->ExceptionCheck())return nullptr;auto values=slopport::placementMatrices(placementInput(env,source),offset,appearance);auto out=env->NewFloatArray(values.size());if(out&&!values.empty())env->SetFloatArrayRegion(out,0,values.size(),values.data());return out;
}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
namespace {
jobject meshObject(JNIEnv* env,const slopport::StaticMesh& mesh){
 std::vector<float> vertices,texcoords,normals,tangents;std::vector<jint> indices,materials;
 for(const auto& p:mesh.primitives){jint base=jint(vertices.size()/3);vertices.insert(vertices.end(),p.positions.begin(),p.positions.end());texcoords.insert(texcoords.end(),p.uv.begin(),p.uv.end());normals.insert(normals.end(),p.normals.begin(),p.normals.end());tangents.insert(tangents.end(),p.tangents.begin(),p.tangents.end());for(auto index:p.indices)indices.push_back(base+index);for(auto m:p.triangleMaterials)materials.push_back(jint(m));}
 auto v=env->NewFloatArray(vertices.size());auto i=env->NewIntArray(indices.size());if(!v||!i)return nullptr;
 env->SetFloatArrayRegion(v,0,vertices.size(),vertices.data());env->SetIntArrayRegion(i,0,indices.size(),indices.data());auto text=slopport::staticMeshReport(mesh);auto report=env->NewStringUTF(text.c_str());
 auto uv=env->NewFloatArray(texcoords.size());auto tm=env->NewIntArray(materials.size());if(!uv||!tm)return nullptr;env->SetFloatArrayRegion(uv,0,texcoords.size(),texcoords.data());env->SetIntArrayRegion(tm,0,materials.size(),materials.data());
 auto normal=env->NewFloatArray(normals.size());if(!normal)return nullptr;env->SetFloatArrayRegion(normal,0,normals.size(),normals.data());
 auto tangent=env->NewFloatArray(tangents.size());if(!tangent)return nullptr;env->SetFloatArrayRegion(tangent,0,tangents.size(),tangents.data());
 auto type=env->FindClass("org/slopport/fable/NativeStaticMesh");if(!type||!report)return nullptr;auto ctor=env->GetMethodID(type,"<init>","([F[I[F[I[F[FLjava/lang/String;)V");if(!ctor)return nullptr;auto out=env->NewObject(type,ctor,v,i,uv,tm,normal,tangent,report);env->DeleteLocalRef(v);env->DeleteLocalRef(i);env->DeleteLocalRef(uv);env->DeleteLocalRef(tm);env->DeleteLocalRef(normal);env->DeleteLocalRef(tangent);env->DeleteLocalRef(report);env->DeleteLocalRef(type);return out;
}
}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeWorldBank_staticMesh(JNIEnv* env,jclass,jint fd,jstring name){
 try{if(!name||env->GetStringUTFLength(name)>4096)throw std::runtime_error("Invalid mesh name");const char* raw=env->GetStringUTFChars(name,nullptr);if(!raw)return nullptr;std::string query(raw);env->ReleaseStringUTFChars(name,raw);auto file=openWorld(fd);slopport::Input input(file.get());return meshObject(env,slopport::loadStaticMesh(input,query));}catch(const std::exception& e){worldFailure(env,e);return nullptr;}
}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeWorldBank_decodeStaticMesh(JNIEnv* env,jclass,jbyteArray source,jstring name){
 try{if(!source||!name||env->GetArrayLength(source)>8*1024*1024||env->GetStringUTFLength(name)>4096)throw std::runtime_error("Invalid mesh source");auto size=env->GetArrayLength(source);std::vector<uint8_t> bytes(size);env->GetByteArrayRegion(source,0,size,reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return nullptr;const char* raw=env->GetStringUTFChars(name,nullptr);if(!raw)return nullptr;std::string query(raw);env->ReleaseStringUTFChars(name,raw);return meshObject(env,slopport::parseStaticMesh(bytes,query));}catch(const std::exception& e){worldFailure(env,e);return nullptr;}
}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeWorldBank_inspectLevel(JNIEnv* env,jclass,jbyteArray source) {
 try {
  if(!source)throw std::runtime_error("Missing LEV data");jsize length=env->GetArrayLength(source);
  if(length<47||length>8*1024*1024)throw std::runtime_error("LEV size outside limits");
  std::vector<uint8_t> bytes(length);env->GetByteArrayRegion(source,0,length,reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return nullptr;
  auto report=slopport::inspectLevel(bytes);return env->NewStringUTF(report.c_str());
 }catch(const std::exception& error){worldFailure(env,error);return nullptr;}
}
namespace {
slopport::Terrain terrainFromJava(JNIEnv* env,jbyteArray source) {
 if(!source)throw std::runtime_error("Missing terrain LEV");jsize size=env->GetArrayLength(source);if(size<47||size>8*1024*1024)throw std::runtime_error("Terrain LEV exceeds limit");
 std::vector<uint8_t> bytes(size);env->GetByteArrayRegion(source,0,size,reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())throw std::runtime_error("Terrain input unavailable");return slopport::readTerrain(bytes);
}
}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeWorldBank_terrainHeights(JNIEnv* env,jclass,jbyteArray source){try{auto t=terrainFromJava(env,source);auto out=env->NewFloatArray(t.heights.size());if(out)env->SetFloatArrayRegion(out,0,t.heights.size(),t.heights.data());return out;}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeWorldBank_terrainChunks(JNIEnv* env,jclass,jbyteArray source){try{auto t=terrainFromJava(env,source);auto out=slopport::terrainReport(t);return env->NewStringUTF(out.c_str());}catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeWorldBank_index(JNIEnv* env,jclass,jint fd) {
 try {
  auto file=openWorld(fd);slopport::Input input(file.get());auto entries=slopport::wadIndex(input);
  auto type=env->FindClass("java/lang/String");if(!type)return nullptr;
  auto out=env->NewObjectArray(entries.size(),type,nullptr);if(!out)return nullptr;
  for(size_t i=0;i<entries.size();++i){auto name=env->NewStringUTF(entries[i].name.c_str());if(!name)return nullptr;env->SetObjectArrayElement(out,i,name);env->DeleteLocalRef(name);if(env->ExceptionCheck())return nullptr;}
  env->DeleteLocalRef(type);return out;
 }catch(const std::exception& e){worldFailure(env,e);return nullptr;}
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeWorldBank_read(JNIEnv* env,jclass,jint fd,jstring name) {
 try {
  if(!name)throw std::runtime_error("Missing WAD filename");
  if(env->GetStringUTFLength(name)>65536)throw std::runtime_error("Oversized WAD query");
  const char* raw=env->GetStringUTFChars(name,nullptr);if(!raw)return nullptr;
  auto release=[&](const char* p){env->ReleaseStringUTFChars(name,p);};
  std::unique_ptr<const char,decltype(release)> owned(raw,release);
  std::string query(raw);
  auto file=openWorld(fd);slopport::Input input(file.get());auto bytes=slopport::readWadEntry(input,query);
  auto out=env->NewByteArray(bytes.size());if(out&&!bytes.empty())env->SetByteArrayRegion(out,0,bytes.size(),reinterpret_cast<const jbyte*>(bytes.data()));
  return out;
 }catch(const std::exception& e){worldFailure(env,e);return nullptr;}
}

extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeWorldBank_loadStaticObject(JNIEnv* env,jclass,jint namesFd,jint gameFd,jint graphicsFd,jstring definition,jstring bank){try{
 if(!definition||!bank||env->GetStringUTFLength(definition)>256||env->GetStringUTFLength(bank)>256)throw std::runtime_error("Invalid static object query");
 auto get=[&](jstring text){const char* raw=env->GetStringUTFChars(text,nullptr);if(!raw)throw std::runtime_error("Cannot read static object query");std::string out(raw);env->ReleaseStringUTFChars(text,raw);return out;};auto wanted=get(definition),wantedBank=get(bank);
 auto n=openWorld(namesFd),g=openWorld(gameFd),b=openWorld(graphicsFd);slopport::Input names(n.get()),game(g.get()),graphics(b.get());auto source=slopport::resolveStaticObject(names,game,graphics,wanted,wantedBank);return meshObject(env,slopport::loadStaticMesh(graphics,source.mesh));
 }catch(const std::exception& e){worldFailure(env,e);return nullptr;}}
