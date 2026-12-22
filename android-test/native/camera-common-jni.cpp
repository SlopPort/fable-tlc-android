#include "../../tools/camera-common-fixture.hpp"
#include <jni.h>
#include "../../native/camera-character.hpp"
#include "../../tools/camera-obstacle-fixture.hpp"
#include "../../tools/camera-world-fixture.hpp"
#include "../../native/terrain-height.hpp"
#include "../../native/terrain-normal.hpp"
#include "../../tools/terrain-march-fixture.hpp"
#include "../../native/terrain-cell-flags.hpp"
#include "../../tools/terrain-boundary-fixture.hpp"
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainBoundaryChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint selector){try{
 if(!input||env->GetArrayLength(input)!=12)throw std::runtime_error("Invalid boundary snapshot");static const BoundaryGrid grid=ownBoundaryGrid();BoundaryFixture host;host.grid=&grid;host.selector=uint32_t(selector);env->GetFloatArrayRegion(input,0,12,host.values.data());auto result=boundaryFixtureResult(host);std::array<jint,11> out{};for(unsigned i=0;i<11;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(11);if(array)env->SetIntArrayRegion(array,0,11,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainFlagsChecks_evaluate(JNIEnv* env,jclass,jintArray input){try{
 if(!input||env->GetArrayLength(input)!=22)throw std::runtime_error("Invalid cell snapshot");std::array<jint,22> values{};env->GetIntArrayRegion(input,0,22,values.data());for(auto value:values)if(value<0||value>255)throw std::runtime_error("Invalid cell byte");std::array<uint8_t,21> cell{};for(unsigned i=0;i<21;++i)cell[i]=uint8_t(values[i+1]);uint32_t raw;std::memcpy(&raw,cell.data()+5,4);std::array<jint,2> out={slopport::terrainCellFlags(cell.data(),uint8_t(values[0])),jint(slopport::sphereBits(slopport::sphereFloat(raw)*2048.0f))};auto result=env->NewIntArray(2);if(result)env->SetIntArrayRegion(result,0,2,out.data());return result;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainMarchChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint kind,jint seed){try{
 if(!input||env->GetArrayLength(input)!=13||kind<0||kind>7||seed<0||seed>99)throw std::runtime_error("Invalid march snapshot");MarchFixture host;host.kind=unsigned(kind);host.seed=unsigned(seed);env->GetFloatArrayRegion(input,0,13,host.values.data());auto result=marchFixtureResult(host);std::array<jint,622> out{};for(unsigned i=0;i<622;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(622);if(array)env->SetIntArrayRegion(array,0,622,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainNormalChecks_evaluate(JNIEnv* env,jclass,jfloatArray input){try{
 if(!input||env->GetArrayLength(input)!=27)throw std::runtime_error("Invalid normal snapshot");std::array<float,27> values{};env->GetFloatArrayRegion(input,0,27,values.data());
 struct Grid {unsigned width=4,height=4;const float* heights;float at(unsigned x,unsigned y)const{return heights[y*5+x];}} grid{4,4,values.data()+2};auto normal=slopport::terrainNormal(grid,values[0],values[1]);std::array<jint,3> out{};for(unsigned i=0;i<3;++i)out[i]=jint(slopport::sphereBits(normal[i]));auto result=env->NewIntArray(3);if(result)env->SetIntArrayRegion(result,0,3,out.data());return result;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_tests_TerrainHeightChecks_evaluate(JNIEnv* env,jclass,jfloatArray input){try{
 if(!input||env->GetArrayLength(input)!=27)throw std::runtime_error("Invalid height snapshot");std::array<float,27> values{};env->GetFloatArrayRegion(input,0,27,values.data());
 struct Grid {unsigned width=4,height=4;const float* heights;float at(unsigned x,unsigned y)const{return heights[y*5+x];}} grid{4,4,values.data()+2};return jint(slopport::sphereBits(slopport::terrainHeight(grid,values[0],values[1])));
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return 0;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_CameraWorldChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint mask,jint mode,jint hits,jint alternate){try{
 if(!input||env->GetArrayLength(input)!=41||(mask&~31)||(hits&~15)||mode<0||mode>3||alternate<0||alternate>1)throw std::runtime_error("Invalid world query snapshot");
 WorldQueryFixture host;host.mask=unsigned(mask);host.mode=unsigned(mode);host.hits=unsigned(hits);host.alternate=unsigned(alternate);env->GetFloatArrayRegion(input,0,41,host.values.data());const auto result=worldQueryFixtureResult(host);std::array<jint,10> out{};for(unsigned i=0;i<10;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(10);if(array)env->SetIntArrayRegion(array,0,10,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_CameraObstacleChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint controls,jint pattern){try{
 if(!input||env->GetArrayLength(input)!=19||(controls&~7)||(pattern&~1023))throw std::runtime_error("Invalid obstacle snapshot");
 ObstacleFixture host;host.controls=unsigned(controls);host.pattern=unsigned(pattern);env->GetFloatArrayRegion(input,0,19,host.values.data());const auto result=obstacleFixtureResult(host);std::array<jint,106> out{};for(unsigned i=0;i<106;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(106);if(array)env->SetIntArrayRegion(array,0,106,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_CameraCharacterChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint controls){try{
 if(!input||env->GetArrayLength(input)!=13||(controls&~7))throw std::runtime_error("Invalid character snapshot");
 std::array<float,13> v{};env->GetFloatArrayRegion(input,0,13,v.data());
 const auto result=slopport::cameraCharacterAdjust({v[0],v[1],v[2]},{v[3],v[4],v[5]},{v[6],v[7],v[8]},v[9],v[10],v[11],v[12],(controls&1)!=0,(controls&2)!=0,(controls&4)!=0);
 std::array<jint,6> out{};for(unsigned i=0;i<3;++i){out[i]=jint(slopport::sphereBits(result.eye[i]));out[i+3]=jint(slopport::sphereBits(result.target[i]));}auto array=env->NewIntArray(6);if(array)env->SetIntArrayRegion(array,0,6,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_CameraCommonChecks_evaluate(JNIEnv* env,jclass,jintArray viewInput,jfloatArray valuesInput,jint controls){try{
 if(!viewInput||env->GetArrayLength(viewInput)!=14||!valuesInput||env->GetArrayLength(valuesInput)!=39||(controls&~15))throw std::runtime_error("Invalid common fixture");
 std::array<jint,14> view;env->GetIntArrayRegion(viewInput,0,14,view.data());CommonFixture host;host.controls=unsigned(controls);env->GetFloatArrayRegion(valuesInput,0,39,host.values.data());slopport::CameraCommonState state;for(unsigned i=0;i<14;++i)state.view[i]=uint32_t(view[i]);std::copy_n(host.values.begin(),3,state.target.begin());std::copy_n(host.values.begin()+3,3,state.eye.begin());std::copy_n(host.values.begin()+6,3,state.parameters.begin());std::copy_n(host.values.begin()+9,4,state.transient.begin());state=slopport::cameraCommonUpdate(state,host);
 std::array<jint,52> out{};unsigned at=0;for(auto x:state.view)out[at++]=jint(x);for(const auto& vector:{state.eye,state.target,state.parameters})for(float x:vector)out[at++]=jint(slopport::sphereBits(x));for(float x:state.transient)out[at++]=jint(slopport::sphereBits(x));out[at++]=state.obstacle;for(float x:host.observed)out[at++]=jint(slopport::sphereBits(x));out[at++]=jint(host.events);out[at++]=jint(host.events>>32);if(at!=52)throw std::runtime_error("Common output layout");auto result=env->NewIntArray(52);if(result)env->SetIntArrayRegion(result,0,52,out.data());return result;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}

#include "../../tools/terrain-surface-fixture.hpp"
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainSurfaceChecks_evaluate(JNIEnv* env,jclass,jfloatArray input,jint mode,jint failure,jdouble base,jdouble extra){try{
 if(!input||env->GetArrayLength(input)!=12||failure<0||failure>4)throw std::runtime_error("Invalid surface snapshot");SurfaceFixture host;host.mode=uint32_t(mode);host.failure=uint32_t(failure);host.base=base;host.extra=extra;env->GetFloatArrayRegion(input,0,12,host.values.data());auto result=surfaceFixtureResult(host);std::array<jint,15> out{};for(unsigned i=0;i<15;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(15);if(array)env->SetIntArrayRegion(array,0,15,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}

#include "../../tools/terrain-water-fixture.hpp"
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_tests_TerrainWaterChecks_evaluate(JNIEnv* env,jclass,jintArray input){try{
 if(!input||env->GetArrayLength(input)!=52)throw std::runtime_error("Invalid water snapshot");std::array<jint,52> values{};env->GetIntArrayRegion(input,0,52,values.data());WaterFixture host;for(unsigned i=0;i<52;++i)host.values[i]=uint32_t(values[i]);host.reset();auto result=waterFixtureResult(host);std::array<jint,19> out{};for(unsigned i=0;i<19;++i)out[i]=jint(result[i]);auto array=env->NewIntArray(19);if(array)env->SetIntArrayRegion(array,0,19,out.data());return array;
 }catch(const std::exception& e){if(!env->ExceptionCheck())env->ThrowNew(env->FindClass("java/io/IOException"),e.what());return nullptr;}}
