#include <set>
#include <map>
#include <cctype>
static int skinMaxBones=80; /* step 219 */
#include <cstdio>
#include <algorithm>
#include <android/log.h>
#include "walk-collision.hpp"
#include "text-bank.hpp"
#include "dialogue-audio.hpp"
#include "lipsync.hpp"
#include "sound-bank.hpp"
#include <sstream>
#include "scene-lighting.hpp"
#include "sphere-mapping.hpp"
#include "simulation.hpp"
#include "terrain.hpp"
#include "terrain-height.hpp"
#include "terrain-normal.hpp"
#include "terrain-boundary.hpp"
#include "mesh.hpp"
#include "placed-static-object.hpp"
#include "placed-static-batch.hpp"
#include "batch-materials.hpp"
#include "terrain-themes.hpp"
#include "terrain-loaded-queries.hpp"
#include "anim.hpp"
#include "world-lighting.hpp"
#include "creatures.hpp"
#include "creature-placement.hpp"
#include "scripted-camera.hpp"
#include <chrono>
#include <mutex>
#include <tuple>
#include <limits>
// Front-face winding of Fable meshes after our world transform (verified visually on device).
#define CULL_FRONT_A GL_CCW
#define CULL_FRONT_B GL_CW
#include "materials.hpp"
#include "engine-policy.hpp"
#include "transparent-order.hpp"
#include "material-draw.hpp"
#include <unistd.h>
#include <memory>
#include <GLES2/gl2.h>
#include <EGL/egl.h>
#include <cstring>
#include <jni.h>
#include "material-probe.hpp"
#include "material-grid-probe.hpp"
#include "environment-probe.hpp"
#include "door-clips.hpp"
#include "bump-probe.hpp"
#include <vector>
#include <string>

namespace {
using namespace slopport::coordinates;
struct Scene {
 slopport::Simulation simulation;
 slopport::EnginePolicy enginePolicy{0,0};bool policyReady=false;
 std::unique_ptr<slopport::SceneLighting> lighting;
 GLuint program=0,buffer=0;
 GLint matrix=-1;
 unsigned contexts=0,draws=0;
 std::unique_ptr<slopport::Terrain> terrain;
 struct ChunkGpu{GLuint vertex,index;GLsizei count;uint64_t bytes;uint32_t material=0;GLuint texture=0;bool cutout=false;};
 std::vector<ChunkGpu> terrainBuffers;
 bool terrainDirty=false;
 std::unique_ptr<slopport::PlacedStaticBatch> batch;std::vector<std::vector<ChunkGpu>> batchBuffers;bool batchDirty=false;
 // Claude 2026-11-27: CPU-side per-instance world bounding spheres (computed once per batch),
 // frustum culling and an optional caller camera for gameplay-like views.
 std::vector<std::array<float,4>> batchSpheres;Vec3 batchLow{},batchHigh{};const slopport::PlacedStaticBatch* boundsFor=nullptr;
 /* step 313: looks by character. morphLayers: base texture, side (-1 evil, 1 good), layer pixels of the base's size, in the game's order */struct MorphLayer{uint32_t base;int kind,order;std::vector<uint8_t> rgba;}; /* step 314: kind = column 1 of the record (5 age, 6 evil, 7 good, 8 muscle, 10 will, 11 body hair), order = column 3 */std::vector<MorphLayer> morphLayers;std::map<uint32_t,std::vector<uint8_t>> morphBase;std::set<uint32_t> morphDirty;float haloOpacity=0;
 void morphHero(const std::array<float,12>& weights){for(auto& b:morphBase){auto px=b.second;for(const auto& l:morphLayers){if(l.base!=b.first)continue;float w=weights[size_t(l.kind)];if(w<=0)continue;for(size_t i=0;i+3<px.size();i+=4){float a=w*l.rgba[i+3]/255.f;for(size_t c=0;c<3;++c)px[i+c]=uint8_t(px[i+c]+(float(l.rgba[i+c])-px[i+c])*a+.5f);}}
   auto& to=batchMaterials.images.at(b.first).rgba;if(to!=px){to=std::move(px);morphDirty.insert(b.first);}}}
 /* step 438 bug hunt tool (user request: monster with blue rectangles): appearance logger. Once per creature kind + texture, when its GPU parts are built:
    MISSING = diffuse texture not loaded (grey fallback), ALPHA_NOT_CUT = texture has >=15% transparent pixels but the part is drawn opaque (cards show as
    rectangles), BLUE = mostly blue texels. Tag SlopPortLook, W for problems (tools/bughunt.py groups it), I summary per kind. */
 std::set<std::string> lookSeen;
 std::map<uint32_t,int> clearPctCache; /* step 438: Maze's glow texture (97% clear) was drawn opaque as rectangles */
 int clearPct(uint32_t id){auto c=clearPctCache.find(id);if(c!=clearPctCache.end())return c->second;int r=0;auto it=batchMaterials.images.find(id);if(it!=batchMaterials.images.end()){const auto& im=it->second;size_t n=im.rgba.size()/4,k=0;for(size_t i=0;i<n;++i)if(im.rgba[i*4+3]<128)++k;r=n?int(k*100/n):0;}clearPctCache[id]=r;return r;}
 /* step 439: transparent without the BooleanAlpha flag = ordinary blending in the game (material-state.hpp); used for mostly clear textures (auras of summoners, Maze), hair stays cut out */
 bool blendOf(const slopport::MeshMaterial& m){return m.transparent&&!m.alpha&&clearPct(m.maps[1])>=75;}
 bool cutOf(const slopport::MeshMaterial& m){return m.transparent||clearPct(m.maps[1])>=50;}
 void lookPart(const std::string& kind,uint32_t id,bool missing,bool cut){std::string key=kind+"#"+std::to_string(id);if(!lookSeen.insert(key).second)return;
  if(missing||!id){__android_log_print(ANDROID_LOG_WARN,"SlopPortLook","%s tex %u MISSING (grey fallback)",kind.c_str(),id);return;}
  auto it=batchMaterials.images.find(id);if(it==batchMaterials.images.end())return;const auto& im=it->second;size_t n=im.rgba.size()/4,clear=0,blue=0;
  for(size_t i=0;i<n;++i){const uint8_t* p=&im.rgba[i*4];if(p[3]<128)++clear;else if(p[2]>p[0]+40&&p[2]>p[1]+25)++blue;}
  bool alpha=n&&clear*100>=n*15,bl=n&&blue*100>=(n-clear)*60&&n>clear;
  if((alpha&&!cut)||bl)__android_log_print(ANDROID_LOG_WARN,"SlopPortLook","%s tex %u %dx%d%s%s clear=%zu%% blue=%zu%% cut=%d",kind.c_str(),id,int(im.width),int(im.height),alpha&&!cut?" ALPHA_NOT_CUT":"",bl?" BLUE":"",n?clear*100/n:0,n>clear?blue*100/(n-clear):0,int(cut));
  else __android_log_print(ANDROID_LOG_INFO,"SlopPortLook","%s tex %u ok clear=%zu%% cut=%d",kind.c_str(),id,n?clear*100/n:0,int(cut));}
 slopport::BatchMaterials batchMaterials;bool batchTextured=false;std::map<uint32_t,GLuint> batchTextureNames;GLuint batchFallback=0;uint64_t batchTextureBytes=0;
 // Claude 2026-11-27: static batching for the textured path. Instances are pre-transformed to world
 // space and merged per (24 m XY cell, texture, cutout) into 16-bit-indexed buffers; one draw per group,
 // one bounding sphere per group for culling, groups sorted by texture to minimise binds.
 struct StaticGroup{ChunkGpu gpu;std::array<float,4> sphere;int cx=0,cy=0;float fade=0;};std::vector<StaticGroup> batchGroups;std::set<std::pair<int,int>> batchCellsDirty;
 // Claude 2026-11-27: textured terrain (64x64-cell regions, shared VBO, one IBO per texture, region culling).
 std::unique_ptr<slopport::TerrainThemes> terrainThemes;std::vector<StaticGroup> terrainGroups;std::vector<GLuint> terrainVertexBuffers;
 // Water: flat translucent quad per region below ENGINE SeaHeight (3.25 in LEV height units, read from game.bin ENGINE field 3).
 std::vector<StaticGroup> waterGroups;GLuint waterTexture=0;float seaHeight=3.25f;
 // Claude 2026-11-27: extra LEVs of a multi-level population (e.g. the whole Oakvale region). Only the textured
 // path draws them; vertices are baked relative to terrainOrigin (the first level's origin).
 struct ExtraGround{std::unique_ptr<slopport::Terrain> terrain;std::unique_ptr<slopport::TerrainThemes> themes;Vec3 origin{};bool scenery=false;}; /* scenery: level name prefixed "~" -> half-resolution, unblended terrain */std::vector<ExtraGround> extraGrounds;
 // Claude 2026-11-27: linear distance fog (0..1 by clip w) towards the clear colour; fogEnd<=0 = off. With fog on and a caller camera the far plane = fogEnd (frustum culls beyond it).
 // Claude 2026-11-28: time-of-day world lighting (world-lighting.hpp). sceneLit: vertex colour attribute carries the world
 // normal (terrain: n.xy + blend) and the shaders compute (ambient + diffuse*max(N.L,0) + backlight*max(-N.L,0))*2.
 std::shared_ptr<slopport::WorldLighting> world;std::map<std::string,std::shared_ptr<slopport::WorldLighting>> worldThemes;bool sceneLit=false;float worldHour=11.f;GLint matL[5]{-1,-1,-1,-1,-1},terL[5]{-1,-1,-1,-1,-1};static constexpr const char* litNames[5]={"lit","sunL","ldif","lamb","lback"};
 float fogStart=0,fogEnd=0;GLint materialFog=-1,terrainFog=-1,materialSky=-1,terrainSky=-1;std::array<float,3> sky{0.04f,0.06f,0.09f};
 // Claude 2026-11-28: hero (skinned mesh drawn in bind pose). The mesh is appended to batch->assets without an instance so
 // loadBatchMaterials loads its textures; its GPU buffers are built in uploadBatch (local space) and drawn with a model matrix.
 bool noCull=false; /* step 194 */bool hideTerrain=false; /* step 195 */
 long heroAsset=-1;bool heroVisible=false;Vec3 heroPos{};float heroYaw=0;std::vector<ChunkGpu> heroGpu;
 /* Claude 2026-12-06 (step 121): barrel debris. Extra static meshes (MESH_WOOD_SPLINTER_01, MESH_WOOD_PLANK_01) loaded like the hero
    (before batch materials, so their textures come from textures.big); pieces fly out with gravity and spin, settle on the barrel's
    ground height and shrink away. Own simple simulation, NOT the engine's PARTICLE_SMASH_BARREL_OUTSIDE_01 effect. */
 /* step 301: physical shield, MESH_PHYSICAL_SHIELD_WOOD/IRON/BRONZE/GOLD (effects PHYSICAL_SHIELD_1..4) */std::vector<long> shieldAssets;std::vector<std::vector<ChunkGpu>> shieldGpu;int shieldKind=-1;float shieldOpacity=0,shieldTurn=0;
 std::vector<long> debrisAssets;std::vector<std::vector<ChunkGpu>> debrisGpu;
 struct Debris{size_t kind;float p[3],v[3],ax[3],spin,start,life,ground,scale;};std::vector<Debris> debris;uint32_t debrisSeed=12345;
 float debrisRand(){debrisSeed=debrisSeed*1664525u+1013904223u;return float(debrisSeed>>8)/16777216.f;}
 void spawnDebris(float x,float y,float z,int n){if(debrisGpu.empty())return;float now=clock();
  for(int k=0;k<n;++k){Debris d{};d.kind=size_t(debrisRand()*debrisGpu.size())%debrisGpu.size();float a=debrisRand()*6.2831853f,sp=1.2f+2.2f*debrisRand();
   d.p[0]=x+std::cos(a)*0.2f;d.p[1]=y+std::sin(a)*0.2f;d.p[2]=z+0.3f+0.6f*debrisRand();d.v[0]=std::cos(a)*sp;d.v[1]=std::sin(a)*sp;d.v[2]=1.5f+2.5f*debrisRand();
   float ax=debrisRand()-.5f,ay=debrisRand()-.5f,az=debrisRand()-.5f,al=std::sqrt(ax*ax+ay*ay+az*az)+1e-4f;d.ax[0]=ax/al;d.ax[1]=ay/al;d.ax[2]=az/al;d.spin=4.f+8.f*debrisRand();
   d.start=now;d.life=2.5f+1.5f*debrisRand();d.ground=z;d.scale=0.7f+0.6f*debrisRand();debris.push_back(d);}}
 // Claude 2026-11-28: hero animation. CPU skinning each frame into per-primitive dynamic VBOs (heroPrimVbo[i] = VBO of
 // primitive i or 0). heroClip<0 = bind pose. Clips are decoded once (loadHeroAnimation) and bound by bone name.
 // Claude 2026-11-29: GPU skinning (palette of up to 80 bones = 240 vec4 rows in uniforms) when the GPU has room; CPU path is
 // the fallback. heroSkinGpu: per primitive 16-float vertices (p3, n3, uv2, joints4, weights4) in mesh space.
 GLuint skyProgram=0; // Claude 2026-11-29: sky gradient
 // Claude 2026-11-29: NPCs (placed AICreatures). Meshes live in batch->assets (textures load with the batch); drawn with the
 // GPU skinning program only (no CPU fallback yet), idle clip looped with a per-spawn phase.
 struct ActorPart{GLuint vb,ib;GLsizei count;GLuint texture;bool cutout;std::vector<uint16_t> palette{};bool blend=false; /* step 439: glow cards */};
 struct ReactClip{slopport::Animation anim;std::map<size_t,slopport::AnimBinding> bind; /* by asset */};std::vector<ReactClip> reacts;std::map<std::string,int> reactByName; /* Claude step 42 */
 struct ActorKind{long farKind=-1;size_t asset=0;std::optional<slopport::Animation> anim;slopport::AnimBinding binding;std::vector<slopport::Affine> bindLocal;std::vector<ActorPart> parts;std::vector<GLuint> buffers;std::string name;int visemeSet=-1;std::map<std::string,slopport::AnimBinding> visemeBind;std::vector<char> faceMask; /* step 34 lipsync */std::string rigidBone; /* step 269: rigid weapon on this bone of the owner */slopport::Affine rigidOffset{1,0,0,0,0,1,0,0,0,0,1,0};bool hasShot=false;std::array<float,3> shotPos{}; /* step 290: SHOT_CREATION_DUMMY (0x43681cee) in weapon mesh space */ /* step 270: grip rotation */};
 std::unique_ptr<slopport::WalkCollision> walk; /* Claude 2026-11-29 step 29: triangle collision (built by buildWalkCollision) */
 std::unique_ptr<FILE,int(*)(FILE*)> textFile{nullptr,fclose};std::unique_ptr<slopport::Input> textInput;std::unique_ptr<slopport::TextBank> text; /* Claude 2026-11-30 step 32 */
 std::unique_ptr<FILE,int(*)(FILE*)> voiceFile{nullptr,fclose};std::unique_ptr<slopport::Input> voiceInput;std::unique_ptr<slopport::VoiceBank> voices;std::unique_ptr<slopport::SoundIndex> sounds; /* Claude 2026-11-30 step 33 */
 std::unique_ptr<FILE,int(*)(FILE*)> scriptVoiceFile{nullptr,fclose},scriptLipFile{nullptr,fclose};std::unique_ptr<slopport::Input> scriptVoiceInput,scriptLipInput;std::unique_ptr<slopport::VoiceBank> scriptVoices;std::unique_ptr<slopport::SoundIndex> scriptSounds;std::unique_ptr<slopport::LipsyncBank> scriptLips; /* Claude 2026-11-30 step 39: ScriptDialogue.lug lines */
 std::unique_ptr<FILE,int(*)(FILE*)> lipFile{nullptr,fclose};std::unique_ptr<slopport::Input> lipInput;std::unique_ptr<slopport::LipsyncBank> lips;std::vector<std::map<std::string,slopport::Animation>> visemeSets;
 struct Speech{long spawn=-1;slopport::Lipsync lip;float start=0;} speech; /* Claude 2026-11-30 step 34: one speaking NPC at a time */
 struct SfxBank{std::unique_ptr<FILE,int(*)(FILE*)> file{nullptr,fclose};std::unique_ptr<slopport::Input> input;std::unique_ptr<slopport::SoundBank> bank;};std::vector<SfxBank> sfx; /* Claude 2026-11-30 step 37 */
 uint64_t runtimeActorSequence=0,runtimeRevision=0;
 std::set<std::string> activeWorldSections;bool worldSectionsSelected=false;
 std::set<std::string> brokenBarrelUids;
 std::vector<char> batchHidden; /* Claude 2026-11-30 step 31: batch instances not baked into cells (doors drawn as skinned spawns) */
 const slopport::PlacedStaticBatch::Marker* activeMarker(const std::string& name)const{
  const slopport::PlacedStaticBatch::Marker* found=nullptr;
  if(batch)for(const auto& marker:batch->markers)if(marker.record.script==name&&sectionActive(marker.record.section)){
   if(found)throw std::runtime_error("Ambiguous active marker script");found=&marker;
  }
  /* step 438 bug hunt: cutscene markers of a quest section that is not switched on (e.g. Q_OrchardFarmRaid M_Hero, MK_OFI_GWL_*)
     were missing, so cutscene actors were not created and the hero was not placed. Only markers, only when the name is unique. */
  if(!found&&batch){int n=0;for(const auto& marker:batch->markers)if(marker.record.script==name){found=&marker;++n;}if(n!=1)found=nullptr;}
  return found;
 }
 bool sectionActive(const std::string& section)const{
  return !worldSectionsSelected||activeWorldSections.count(section)!=0;
 }
 /* step 426: the shell of a house is not drawn while the hero is inside its interior mesh (its collision stays) */
 std::vector<char> shellHidden;
 bool shellVisible(size_t i)const{return i>=shellHidden.size()||!shellHidden[i];}
 void updateShells(){if(!batch)return;const auto& in=batch->instances;if(shellHidden.size()!=in.size())shellHidden.assign(in.size(),0);
  for(size_t i=0;i<in.size();++i){if(in[i].inner<0)continue;const auto& a=batch->assets[size_t(in[i].inner)];const auto& m=in[i].model;bool inside=false;
   if(heroVisible){float d[3]={heroPos[0]-m[12],heroPos[1]-m[13],heroPos[2]+1.f-m[14]};inside=true;for(int k=0;k<3&&inside;++k){float x=m[k*4],y=m[k*4+1],z=m[k*4+2],l=x*x+y*y+z*z,v=l>0?(d[0]*x+d[1]*y+d[2]*z)/l:0;if(v<a.minimum[k]||v>a.maximum[k])inside=false;}}
   if(bool(shellHidden[i])!=inside){shellHidden[i]=inside;__android_log_print(ANDROID_LOG_INFO,"SlopPortWalk","shell %s %s",in[i].record.definition.c_str(),inside?"off (hero inside)":"on");
    if(batchTextured&&!batchDirty&&!batchGroups.empty())batchCellsDirty.insert({int(std::floor(m[12]/64)),int(std::floor(m[13]/64))});else batchDirty=true;}}}
 bool staticVisible(size_t index)const{
  return batch&&sectionActive(batch->instances[index].record.section)&&
   (batchHidden.size()!=batch->instances.size()||!batchHidden[index]);
 }
 void applySectionCollision(slopport::WalkCollision& collision)const{
  if(!batch)return;
  for(size_t i=0;i<batch->instances.size()&&i<collision.off.size();++i)
   collision.off[i]=!staticVisible(i);
  // Animated doors hide their static proxy even while closed.
  for(const auto& actor:actorSpawns)if(actor.door>=0&&size_t(actor.door)<collision.off.size())
   collision.off[size_t(actor.door)]=actor.open||!sectionActive(batch->instances[size_t(actor.door)].record.section);
 }
 void applyWorldSections(){
  for(auto& actor:actorSpawns)actor.sectionActive=sectionActive(actor.section);
  if(walk)applySectionCollision(*walk);
  batchDirty=true;
 }
 /* step 307: the world clock can run slower (slow time); setSlow keeps it continuous */
 static double slowClock(double by){static std::mutex mx;static double base=0,div=1;static auto t0=std::chrono::steady_clock::now();std::lock_guard<std::mutex> lock(mx);auto now=std::chrono::steady_clock::now();double t=base+std::chrono::duration<double>(now-t0).count()/div;if(by>0){base=t;t0=now;div=by;}return t;}
 static float clock(){return float(slowClock(0));}
 float saturation=1.f,saturationSet=1.f; /* step 307: every fragment shader of this file ends with a mix towards grey (uniform satD, 0 = normal); a copy of the picture cost 20 FPS with 4x smoothing */
 void applySaturation(){if(saturation==saturationSet&&saturation==1.f)return;saturationSet=saturation;for(GLuint p:{program,materialProgram,terrainProgram,skinProgram,skyProgram,boltProgram,environmentProgram}){if(!p)continue;GLint u=glGetUniformLocation(p,"satD");if(u<0)continue;glUseProgram(p);glUniform1f(u,1.f-saturation);}}
 std::unordered_map<size_t,float> actorTint; /* step 300: burnt, light factor 0..1 */std::unordered_map<size_t,std::array<float,3>> shotPoints; /* step 290: spawn -> world bolt origin, updated while drawing */std::vector<ActorKind> actorKinds;std::vector<slopport::CreatureSpawn> actorSpawns;std::vector<slopport::Affine> actorSkin;std::vector<float> actorRows;
 std::map<size_t,float> actorAlpha; /* step 310 */float heroTint=1.f; /* step 306 */GLuint skinProgram=0;GLint skinM=-1,skinMdl=-1,skinBones=-1,skinFog=-1,skinSky=-1,skinCut=-1,skinOpacity=-1,skinL[5]{-1,-1,-1,-1,-1};bool gpuSkinOk=false;std::vector<GLuint> heroSkinVbo;std::vector<float> heroBoneRows;
 std::vector<GLuint> heroPrimVbo;std::vector<slopport::Animation> heroAnims;std::vector<slopport::AnimBinding> heroBindings;std::vector<slopport::Affine> heroBindLocal,heroSkin,heroDraw;std::map<std::string,std::array<float,3>> heroShape; /* step 315: scale per bone; heroDraw = heroSkin with the scale, for the skin only (weapons keep their size) */
 std::vector<slopport::Affine> heroBindInv;float heroLift=0;
 void shapeHero(const slopport::StaticMesh& mesh){ /* bone i: the skin is scaled in the bone's own axes, its children move with the scaled offset, rotations stay */
  const size_t n=mesh.bones.size();if(heroShape.empty()||heroSkin.size()!=n){heroDraw=heroSkin;return;}
  if(heroBindInv.size()!=n){heroBindInv.clear();for(const auto& b:mesh.bones)heroBindInv.push_back(slopport::affineInverse(b.ibm));}
  std::vector<std::array<float,3>> sc(n,std::array<float,3>{1,1,1});for(size_t i=0;i<n;++i){auto f=heroShape.find(mesh.bones[i].name);if(f!=heroShape.end())sc[i]=f->second;}
  auto place=[&](const std::vector<slopport::Affine>& g){std::vector<std::array<float,3>> at(n);std::vector<char> done(n,0);std::function<void(size_t)> go=[&](size_t i){if(done[i])return;done[i]=1;int p=mesh.bones[i].parent;std::array<float,3> me{g[i][3],g[i][7],g[i][11]};if(p<0){at[i]=me;return;}size_t q=size_t(p);go(q);const auto& R=g[q];float d[3]={me[0]-R[3],me[1]-R[7],me[2]-R[11]},l[3];for(size_t c=0;c<3;++c)l[c]=(R[c]*d[0]+R[4+c]*d[1]+R[8+c]*d[2])/std::max(1e-9f,R[c]*R[c]+R[4+c]*R[4+c]+R[8+c]*R[8+c])*sc[i][c];for(size_t k=0;k<3;++k)at[i][k]=at[q][k]+R[k*4]*l[0]+R[k*4+1]*l[1]+R[k*4+2]*l[2];};for(size_t i=0;i<n;++i)go(i);return at;};
  if(heroLift==0){auto a=place(heroBindInv);float was=1e9f,now=1e9f;for(size_t i=0;i<n;++i)if(mesh.bones[i].name.find("Toe0")!=std::string::npos){was=std::min(was,heroBindInv[i][11]);now=std::min(now,a[i][2]);}heroLift=was<1e8f?was-now:0;if(heroLift==0)heroLift=1e-6f;} /* CHOSEN: longer legs raise the body by what the toes sink in the bind pose */
  std::vector<slopport::Affine> g(n);for(size_t i=0;i<n;++i)g[i]=slopport::affineMul(heroSkin[i],heroBindInv[i]);auto at=place(g);heroDraw.resize(n);
  for(size_t i=0;i<n;++i){auto t=g[i];for(size_t k=0;k<3;++k)t[k*4+3]=at[i][k];t[11]+=heroLift;heroSkin[i]=slopport::affineMul(t,mesh.bones[i].ibm);for(size_t k=0;k<3;++k)for(size_t c=0;c<3;++c)t[k*4+c]*=sc[i][c];heroDraw[i]=slopport::affineMul(t,mesh.bones[i].ibm);}}
int heroClip=-1,heroBase=-1;float heroTime=0,heroBaseTime=0; /* step 295: pose under delta clips */int heroFrom=-1;float heroFromTime=0,heroFade=0;std::vector<float> heroScratch;
 std::vector<std::array<std::string,3>> weaponRules;long heroWeaponKind=-1,heroBowKind=-1;bool heroWeaponShown=true,heroBowOut=false,heroArrow=false;std::vector<slopport::AnimBinding> heroBowBind;std::vector<slopport::Affine> heroBowSkin,heroLegSkin;int heroLegs=-1;float heroLegsTime=0,heroLegsWeight=0; /* step 298 */ /* step 295: bow */  /* step 272/274 */long projectileKind=-1;struct Projectile{float from[3],to[3],start,dur;};std::vector<Projectile> projectiles;long headKind=-1;std::set<size_t> headless;std::vector<std::array<float,12>> flyingHeads; /* step 316: creatures without a head, severed heads (world matrices, metres) */ /* step 278 */ /* step 269: definition substring, weapon mesh, bone */
 std::vector<std::string> creatureTemplates; /* step 141: cutscene-only creature definitions loaded as limbo templates */bool batchCulling=true,batchCamera=false,fadeCulling=false; /* step 137: RenderFadeDistance culling, opt-in (changes the image) */Vec3 cameraEye{},cameraTarget{};float cameraFar=0;
 /* step 296: lightning bolts, drawn last and additively */std::vector<float> bolts,glows; /* step 297: glows = {x,y,z,radius,tile,brightness,angle}; tile+100 = position relative to the casting hand */bool boltLeft=true;GLuint boltProgram=0,boltTexture=0;GLint boltM=-1;std::vector<uint8_t> boltPixels;int boltW=0,boltH=0;std::vector<float> boltVerts;
 void drawBolts(const Mat4& vp){
  if((bolts.empty()&&glows.empty())||boltPixels.empty())return;
  if(!boltProgram){GLuint a=shader(GL_VERTEX_SHADER,"attribute vec3 p;attribute vec3 c;uniform mat4 m;varying vec3 t;void main(){t=c;gl_Position=m*vec4(p,1.0);}"),b=shader(GL_FRAGMENT_SHADER,"precision mediump float;varying vec3 t;uniform sampler2D tex;void main(){vec4 q=texture2D(tex,t.xy);gl_FragColor=t.z<0.0?vec4(q.rgb,-t.z*q.a):vec4(q.rgb*t.z,1.0);}");boltProgram=glCreateProgram();glAttachShader(boltProgram,a);glAttachShader(boltProgram,b);glBindAttribLocation(boltProgram,0,"p");glBindAttribLocation(boltProgram,1,"c");glLinkProgram(boltProgram);glDeleteShader(a);glDeleteShader(b);GLint ok=0;glGetProgramiv(boltProgram,GL_LINK_STATUS,&ok);if(!ok)throw std::runtime_error("Bolt shader link failed");boltM=glGetUniformLocation(boltProgram,"m");}
  glActiveTexture(GL_TEXTURE0);if(!boltTexture){glGenTextures(1,&boltTexture);glBindTexture(GL_TEXTURE_2D,boltTexture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,boltW,boltH,0,GL_RGBA,GL_UNSIGNED_BYTE,boltPixels.data());}
  std::vector<float> seg=bolts;Vec3 hand{heroPos[0],heroPos[1],heroPos[2]+1.4f};if(heroAsset>=0&&batch&&heroVisible){const auto& mesh=batch->assets[size_t(heroAsset)];const char* want=boltLeft?"Bip01 L Hand":"Bip01 R Hand";for(size_t i=0;i<mesh.bones.size()&&i<heroSkin.size();++i)if(mesh.bones[i].name==want){auto g=slopport::affineMul(heroSkin[i],slopport::affineInverse(mesh.bones[i].ibm));auto w=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);for(size_t r=0;r<3;++r){hand[r]=w[r]*g[3]+w[4+r]*g[7]+w[8+r]*g[11]+w[12+r];if(!seg.empty())seg[r]=hand[r];}break;}}
  bool blade=false;Vec3 grip{},tip{};if(heroAsset>=0&&batch&&heroVisible&&heroWeaponShown&&!heroBowOut&&heroWeaponKind>=0&&size_t(heroWeaponKind)<actorKinds.size()){const auto& W=actorKinds[size_t(heroWeaponKind)];const auto& hm=batch->assets[size_t(heroAsset)];const auto& wm=batch->assets[W.asset];
   for(size_t i=0;i<hm.bones.size()&&i<heroSkin.size();++i)if(hm.bones[i].name==W.rigidBone){auto g=slopport::affineMul(slopport::affineMul(heroSkin[i],slopport::affineInverse(hm.bones[i].ibm)),W.rigidOffset);auto w=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);
    float e[3]{(wm.minimum[0]+wm.maximum[0])*0.5f,(wm.minimum[1]+wm.maximum[1])*0.5f,(wm.minimum[2]+wm.maximum[2])*0.5f};size_t ax=0;for(size_t k=1;k<3;++k)if(wm.maximum[k]-wm.minimum[k]>wm.maximum[ax]-wm.minimum[ax])ax=k;e[ax]=std::abs(wm.maximum[ax])>std::abs(wm.minimum[ax])?wm.maximum[ax]:wm.minimum[ax];
    float a[3]{g[3],g[7],g[11]},b[3];for(size_t k=0;k<3;++k)b[k]=g[k*4]*e[0]+g[k*4+1]*e[1]+g[k*4+2]*e[2]+g[k*4+3];for(size_t k=0;k<3;++k){grip[k]=w[k]*a[0]+w[4+k]*a[1]+w[8+k]*a[2]+w[12+k];tip[k]=w[k]*b[0]+w[4+k]*b[1]+w[8+k]*b[2]+w[12+k];}blade=true;break;}}
  uint32_t rng=uint32_t(clock()*20.f)*2654435761u+1u;auto rnd=[&]{rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return float(rng&0xffff)/32767.5f-1.f;}; /* a new shape 20 times a second */
  auto& o=boltVerts;o.clear();auto add=[](Vec3 a,Vec3 b,float k){return Vec3{a[0]+b[0]*k,a[1]+b[1]*k,a[2]+b[2]*k};};auto unit=[](Vec3 a){float l=std::sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);if(l<1e-5f)return Vec3{0,0,1};return Vec3{a[0]/l,a[1]/l,a[2]/l};};auto cross=[](Vec3 a,Vec3 b){return Vec3{a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};};
  auto vert=[&](Vec3 p,float u,float v,float k){o.insert(o.end(),{p[0],p[1],p[2],u,v,k});};
  auto quad=[&](Vec3 a,Vec3 b,Vec3 c,Vec3 d,float u0,float u1,float v0,float v1,float k){vert(a,u0,v0,k);vert(b,u1,v0,k);vert(c,u0,v1,k);vert(c,u0,v1,k);vert(b,u1,v0,k);vert(d,u1,v1,k);};
  auto path=[&](Vec3 a,Vec3 b,float amp,float width,float k){Vec3 d{b[0]-a[0],b[1]-a[1],b[2]-a[2]};float len=std::sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);if(len<0.05f)return;Vec3 f=unit(d),s=unit(cross(f,std::abs(f[2])>0.9f?Vec3{1,0,0}:Vec3{0,0,1})),u=cross(s,f);int n=std::max(3,std::min(24,int(len/0.45f)));Vec3 prev=a,ps{};
   for(int i=1;i<=n;++i){float q=float(i)/n,j=i==n?0.f:amp*std::sin(3.14159f*q)+amp*0.35f;Vec3 p=add(add(add(a,d,q),s,rnd()*j),u,rnd()*j);Vec3 dir{p[0]-prev[0],p[1]-prev[1],p[2]-prev[2]},see{cameraEye[0]-p[0],cameraEye[1]-p[1],cameraEye[2]-p[2]};Vec3 side=unit(cross(dir,see));if(i==1)ps=side;quad(add(prev,ps,-width),add(prev,ps,width),add(p,side,-width),add(p,side,width),0.005f,0.245f,0.0075f,0.015f,k);prev=p;ps=side;}};
  for(size_t i=0;i+6<=seg.size();i+=6){Vec3 a{seg[i],seg[i+1],seg[i+2]},b{seg[i+3],seg[i+4],seg[i+5]};path(a,b,0.20f,0.11f,1.f);path(a,b,0.34f,0.05f,0.7f);path(a,b,0.38f,0.03f,0.5f);
   for(int e=0;e<2;++e){Vec3 c=e?b:a;Vec3 f=unit({cameraEye[0]-c[0],cameraEye[1]-c[1],cameraEye[2]-c[2]}),s=unit(cross(Vec3{0,0,1},f)),u=cross(f,s);float r=(e?0.55f:0.3f)*(1.f+0.25f*rnd());c=add(c,f,0.25f);quad(add(add(c,s,-r),u,r),add(add(c,s,r),u,r),add(add(c,s,-r),u,-r),add(add(c,s,r),u,-r),0.2525f,0.4975f,0.00125f,0.12375f,1.f);}}
  for(size_t i=0;i+7<=glows.size();i+=7){int t=int(glows[i+4]);Vec3 c{glows[i],glows[i+1],glows[i+2]};if(t>=200){ /* step 317: x = share of the hero's blade, 0 grip .. 1 tip */t-=200;if(!blade)continue;c=add(grip,Vec3{tip[0]-grip[0],tip[1]-grip[1],tip[2]-grip[2]},glows[i]);}else if(t>=100){t-=100;c=add(c,hand,1.f);}float r=glows[i+3],cs=std::cos(glows[i+6])*r,sn=std::sin(glows[i+6])*r;Vec3 f=unit({cameraEye[0]-c[0],cameraEye[1]-c[1],cameraEye[2]-c[2]}),s=unit(cross(Vec3{0,0,1},f)),u=cross(f,s);
   float u0=float(t%4)*0.25f+0.003f,v0=float(t/4)*0.125f+0.0015f; /* step 314: 8 rows; negative brightness = alpha blended */auto at=[&](float a,float b){return add(add(c,s,a*cs-b*sn),u,a*sn+b*cs);};quad(at(-1,1),at(1,1),at(-1,-1),at(1,-1),u0,u0+0.244f,v0,v0+0.122f,glows[i+5]);}
  if(o.empty())return;
  glUseProgram(boltProgram);glUniformMatrix4fv(boltM,1,GL_FALSE,vp.data());glBindTexture(GL_TEXTURE_2D,boltTexture);glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE);glDepthMask(GL_FALSE);glDisable(GL_CULL_FACE);glBindBuffer(GL_ARRAY_BUFFER,0);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  for(GLuint k=0;k<5;++k){if(k<2)glEnableVertexAttribArray(k);else glDisableVertexAttribArray(k);}glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,24,o.data());glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,24,o.data()+3);size_t quads=o.size()/36;for(size_t a=0;a<quads;){bool dark=o[a*36+5]<0;size_t b=a+1;while(b<quads&&(o[b*36+5]<0)==dark)++b;glBlendFunc(dark?GL_SRC_ALPHA:GL_ONE,dark?GL_ONE_MINUS_SRC_ALPHA:GL_ONE);glDrawArrays(GL_TRIANGLES,GLint(a*6),GLsizei((b-a)*6));a=b;}glDepthMask(GL_TRUE);glDisable(GL_BLEND);}
 std::unique_ptr<slopport::StaticMesh> staticMesh;
 std::vector<ChunkGpu> meshBuffers;
 bool placed=false,placedObjectVisible=true;Mat4 placedModel{};Vec3 terrainOrigin{};
 bool meshDirty=false,reverseView=false;uint8_t drawAlpha=255;
 struct TransparentGpu{GLuint index;size_t primitive;std::vector<uint16_t> original;};
 std::vector<TransparentGpu> transparentBuffers;
 struct MeshDraw{size_t buffer,first,count;};std::vector<MeshDraw> meshDraws;Mat4 lastOrderView{};bool orderReady=false;
 uint32_t lightingColumn=0;GLuint environmentProgram=0;GLint environmentMatrix=-1;
 bool reflectionMesh()const{return textured&&staticMesh&&std::any_of(staticMesh->materials.begin(),staticMesh->materials.end(),[](const auto& m){return !m.degenerate&&m.maps[3];});}
 bool textured=false;slopport::MaterialImages materialImages;std::map<uint32_t,GLuint> textureNames;GLuint materialProgram=0;GLint materialMatrix=-1,alphaTest=-1,drawOpacity=-1,materialKeep=-1;GLuint terrainProgram=0;GLint terrainMatrix=-1,terrainBlend=-1;
 size_t materialBytes()const{size_t bytes=0;for(const auto& item:materialImages)bytes+=item.second.rgba.size();return bytes;}
 void uploadMesh(){
  transparentBuffers.clear();meshDraws.clear();orderReady=false;
  std::set<GLuint> obsolete;for(auto b:meshBuffers){obsolete.insert(b.vertex);obsolete.insert(b.index);}for(auto id:obsolete)glDeleteBuffers(1,&id);meshBuffers.clear();
  for(auto t:textureNames){GLuint id=t.second;glDeleteTextures(1,&id);}textureNames.clear();
  if(textured)for(const auto& item:materialImages){const auto& image=item.second;GLuint id=0;glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,image.width,image.height,0,GL_RGBA,GL_UNSIGNED_BYTE,image.rgba.data());textureNames.emplace(item.first,id);}
  if(staticMesh){if(buffer){glDeleteBuffers(1,&buffer);buffer=0;}
   for(const auto& p:staticMesh->primitives){std::vector<float> vertices;vertices.reserve(p.positions.size()/3*(textured?(reflectionMesh()?11:8):6));if(p.normals.size()!=p.positions.size())throw std::runtime_error("Mesh normal shape mismatch");
    for(size_t i=0;i<p.positions.size();i+=3){float t=(p.positions[i+2]-staticMesh->minimum[2])/std::max(0.001f,staticMesh->maximum[2]-staticMesh->minimum[2]);std::array<double,3> n{p.normals[i],p.normals[i+1],p.normals[i+2]};double length=std::sqrt(n[0]*n[0]+n[1]*n[1]+n[2]*n[2]);float light=length>0?float(0.3+0.7*std::min(1.0,std::abs((n[0]*0.4-n[1]*0.6+n[2]*0.7)/(length*std::sqrt(1.01))))):0.7f;vertices.insert(vertices.end(),{p.positions[i],p.positions[i+1],p.positions[i+2],textured?light:(0.42f+0.35f*t)*light,textured?light:(0.3f+0.32f*t)*light,textured?light:(0.18f+0.25f*t)*light});if(textured){vertices.insert(vertices.end(),{p.uv[i/3*2],p.uv[i/3*2+1]});if(reflectionMesh())vertices.insert(vertices.end(),{p.normals[i],p.normals[i+1],p.normals[i+2]});}}
    GLuint vertex=0;glGenBuffers(1,&vertex);glBindBuffer(GL_ARRAY_BUFFER,vertex);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(vertices.size()*4),vertices.data(),GL_STATIC_DRAW);
    std::vector<slopport::MaterialGroup> groups;if(textured)groups=slopport::materialGroups(*staticMesh,p);else groups.push_back({p.material,p.indices});bool firstGroup=true;
    for(auto& group:groups){
     GLuint index=0;glGenBuffers(1,&index);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,index);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(group.indices.size()*2),group.indices.data(),GL_STATIC_DRAW);meshBuffers.push_back({vertex,index,GLsizei(group.indices.size()),(firstGroup?vertices.size()*4:0)+group.indices.size()*2,group.slot});if(textured&&slopport::normalMaterialBlendRequired(staticMesh->materials[group.slot].transparent,staticMesh->materials[group.slot].alpha,drawAlpha))transparentBuffers.push_back({index,size_t(&p-staticMesh->primitives.data()),group.indices});firstGroup=false;}
    if(groups.empty())glDeleteBuffers(1,&vertex);
   }
  }if(textured&&staticMesh)std::stable_sort(meshBuffers.begin(),meshBuffers.end(),[&](const ChunkGpu& a,const ChunkGpu& b){return slopport::normalMaterialBlendRequired(staticMesh->materials[a.material].transparent,staticMesh->materials[a.material].alpha,drawAlpha)<slopport::normalMaterialBlendRequired(staticMesh->materials[b.material].transparent,staticMesh->materials[b.material].alpha,drawAlpha);});if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Static mesh GPU upload failed");meshDirty=false;
 }
 /* step 122: static batch geometry, all cells or only `only` (barrel break: no texture/hero/actor/terrain re-upload) */
 void buildBatchGroups(const std::set<std::pair<int,int>>* only){
   struct Key{int cx,cy;GLuint tex;bool cut;int cull;int fade,sx,sy;bool operator<(const Key& o)const{return std::tie(tex,cut,cull,cx,cy,fade,sx,sy)<std::tie(o.tex,o.cut,o.cull,o.cx,o.cy,o.fade,o.sx,o.sy);}}; /* step 137: fade (m, 0=never) + 16 m sub-cell for fading objects */
   struct Part{std::vector<float> v;std::vector<uint16_t> i;};std::map<Key,std::vector<Part>> parts;const float cell=64;
   std::vector<std::vector<std::vector<slopport::MaterialGroup>>> groupsCache(batch->assets.size());
   for(const auto& instance:batch->instances){if(!staticVisible(size_t(&instance-batch->instances.data()))||!shellVisible(size_t(&instance-batch->instances.data())))continue;const auto& mesh=batch->assets.at(instance.asset);const auto& m=instance.model;auto& cache=groupsCache[instance.asset];
    if(cache.empty())for(const auto& p:mesh.primitives)cache.push_back(slopport::materialGroups(mesh,p));
    int cx=int(std::floor(m[12]/cell)),cy=int(std::floor(m[13]/cell));if(only&&!only->count({cx,cy}))continue;int fb=(fadeCulling&&instance.fade>0&&instance.fade<150)?int(std::lround(instance.fade)):0;int sx=fb?int(std::floor(m[12]/16)):0,sy=fb?int(std::floor(m[13]/16)):0;float det=m[0]*(m[5]*m[10]-m[9]*m[6])-m[4]*(m[1]*m[10]-m[9]*m[2])+m[8]*(m[1]*m[6]-m[5]*m[2]);
    for(size_t pi=0;pi<mesh.primitives.size();++pi){const auto& p=mesh.primitives[pi];size_t n=p.positions.size()/3;bool hasUv=p.uv.size()==n*2,hasN=p.normals.size()==p.positions.size();std::vector<int32_t> remap;
     for(const auto& group:cache[pi]){const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);Key key{cx,cy,found==batchTextureNames.end()?batchFallback:found->second,mat.transparent,(mat.twoSided||mat.transparent)?0:(det>0?1:2),fb,sx,sy};
      auto& list=parts[key];if(list.empty()||list.back().v.size()/8+n>65535)list.emplace_back();Part* part=&list.back();remap.assign(n,-1);
      for(auto idx:group.indices){if(idx>=n)throw std::runtime_error("Batch index outside primitive");if(remap[idx]<0){size_t k=size_t(idx)*3;remap[idx]=int32_t(part->v.size()/8);auto w=apply(m,{p.positions[k],p.positions[k+1],p.positions[k+2]});
        float x=hasN?p.normals[k]:0,y=hasN?p.normals[k+1]:0,z=hasN?p.normals[k+2]:1;float wx=m[0]*x+m[4]*y+m[8]*z,wy=m[1]*x+m[5]*y+m[9]*z,wz=m[2]*x+m[6]*y+m[10]*z,len=std::sqrt(wx*wx+wy*wy+wz*wz);
        float light=len>0?float(.45+.55*std::min(1.0,std::abs((wx*.4-wy*.6+wz*.7)/(len*std::sqrt(1.01))))):.8f;
        if(sceneLit){float il=len>0?1.f/len:0.f;part->v.insert(part->v.end(),{w[0],w[1],w[2],len>0?wx*il:0.f,len>0?wy*il:0.f,len>0?wz*il:1.f,hasUv?p.uv[size_t(idx)*2]:0.f,hasUv?p.uv[size_t(idx)*2+1]:0.f});}else
        part->v.insert(part->v.end(),{w[0],w[1],w[2],light,light,light,hasUv?p.uv[size_t(idx)*2]:0.f,hasUv?p.uv[size_t(idx)*2+1]:0.f});}
       part->i.push_back(uint16_t(remap[idx]));}}}}
   for(auto& item:parts)for(auto& part:item.second){if(part.i.empty())continue;float lo[3]={INFINITY,INFINITY,INFINITY},hi[3]={-INFINITY,-INFINITY,-INFINITY};
    for(size_t k=0;k<part.v.size();k+=8)for(int a=0;a<3;++a){lo[a]=std::min(lo[a],part.v[k+a]);hi[a]=std::max(hi[a],part.v[k+a]);}
    std::array<float,4> sp{(lo[0]+hi[0])*.5f,(lo[1]+hi[1])*.5f,(lo[2]+hi[2])*.5f,0};for(size_t k=0;k<part.v.size();k+=8){float dx=part.v[k]-sp[0],dy=part.v[k+1]-sp[1],dz=part.v[k+2]-sp[2];sp[3]=std::max(sp[3],dx*dx+dy*dy+dz*dz);}sp[3]=std::sqrt(sp[3])*1.001f+1e-3f;
    GLuint ids[2]{};glGenBuffers(2,ids);glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(part.v.size()*4),part.v.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(part.i.size()*2),part.i.data(),GL_STATIC_DRAW);
    batchGroups.push_back({{ids[0],ids[1],GLsizei(part.i.size()),part.v.size()*4+part.i.size()*2,uint32_t(item.first.cull),item.first.tex,item.first.cut},sp,item.first.cx,item.first.cy,float(item.first.fade)});
    std::vector<float>().swap(part.v);std::vector<uint16_t>().swap(part.i);}
   if(!only){size_t fg=0;std::map<int,size_t> hist;for(const auto& g:batchGroups)if(g.fade>0){++fg;++hist[int(g.fade)];}std::ostringstream h;for(auto& e:hist)h<<e.first<<"m:"<<e.second<<" ";__android_log_print(ANDROID_LOG_INFO,"SlopPortWalk","batch groups=%zu fading=%zu fades=%s",batchGroups.size(),fg,h.str().c_str());}
 }
 void rebuildBatchCells(){auto cells=std::move(batchCellsDirty);batchCellsDirty.clear();if(cells.empty()||!batch||!batchTextured)return;auto t0=std::chrono::steady_clock::now();size_t before=batchGroups.size();
  for(auto it=batchGroups.begin();it!=batchGroups.end();){if(cells.count({it->cx,it->cy})){glDeleteBuffers(1,&it->gpu.vertex);glDeleteBuffers(1,&it->gpu.index);it=batchGroups.erase(it);}else ++it;}
  buildBatchGroups(&cells);if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Batch cell GPU upload failed");
  __android_log_print(ANDROID_LOG_INFO,"SlopPortWalk","batch cell rebuild cells=%zu groups=%zu->%zu ms=%.1f",cells.size(),before,batchGroups.size(),std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count());}
 /* hide one instance; only its 64 m cell is rebuilt when textures are already resident */
 void hideInstance(size_t i){if(batchHidden.size()!=batch->instances.size())batchHidden.assign(batch->instances.size(),0);batchHidden[i]=1;const auto& m=batch->instances[i].model;
  if(batchTextured&&!batchDirty&&!batchGroups.empty())batchCellsDirty.insert({int(std::floor(m[12]/64)),int(std::floor(m[13]/64))});else batchDirty=true;}
 void uploadBatch(){
  for(const auto& asset:batchBuffers)for(auto b:asset){glDeleteBuffers(1,&b.vertex);glDeleteBuffers(1,&b.index);}batchBuffers.clear();
  for(auto& g:batchGroups){glDeleteBuffers(1,&g.gpu.vertex);glDeleteBuffers(1,&g.gpu.index);}batchGroups.clear();
  {std::set<GLuint> ids;for(auto& b:heroGpu){ids.insert(b.vertex);ids.insert(b.index);}for(auto id:ids)glDeleteBuffers(1,&id);heroGpu.clear();heroPrimVbo.clear();for(auto id:heroSkinVbo)if(id)glDeleteBuffers(1,&id);heroSkinVbo.clear();for(auto& k:actorKinds){for(auto id:k.buffers)glDeleteBuffers(1,&id);k.buffers.clear();k.parts.clear();}}
  for(auto& kind:shieldGpu){std::set<GLuint> ids;for(auto& b:kind){ids.insert(b.vertex);ids.insert(b.index);}for(auto id:ids)glDeleteBuffers(1,&id);}shieldGpu.clear();
  for(auto& kind:debrisGpu){std::set<GLuint> ids;for(auto& b:kind){ids.insert(b.vertex);ids.insert(b.index);}for(auto id:ids)glDeleteBuffers(1,&id);}debrisGpu.clear();
  for(auto& t:batchTextureNames){GLuint id=t.second;glDeleteTextures(1,&id);}batchTextureNames.clear();if(batchFallback){glDeleteTextures(1,&batchFallback);batchFallback=0;}batchTextureBytes=0;batchCellsDirty.clear();
  if(batch&&batchTextured){
   // Textures: GL_LINEAR_MIPMAP_NEAREST on generated mips (cheap minification, less aliasing/bandwidth at distance).
   static float aniso=-1.f;if(aniso<0){const char* ex=(const char*)glGetString(GL_EXTENSIONS);aniso=0;if(ex&&std::strstr(ex,"GL_EXT_texture_filter_anisotropic")){GLfloat mx=0;glGetFloatv(0x84FF,&mx);aniso=std::min(4.f,mx);}__android_log_print(ANDROID_LOG_INFO,"SlopPort","anisotropy %.0f",aniso);} // step 231
   auto texture=[&](uint32_t w,uint32_t h,const uint8_t* rgba){GLuint id=0;glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);if(aniso>1.f)glTexParameterf(GL_TEXTURE_2D,0x84FE,aniso);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,rgba);glGenerateMipmap(GL_TEXTURE_2D);batchTextureBytes+=uint64_t(w)*h*4*4/3;return id;};
   const uint8_t grey[4]={180,170,150,255};batchFallback=texture(1,1,grey);
   for(const auto& item:batchMaterials.images)batchTextureNames.emplace(item.first,texture(item.second.width,item.second.height,item.second.rgba.data()));
   if(heroAsset>=0&&size_t(heroAsset)<batch->assets.size()){const auto& mesh=batch->assets[size_t(heroAsset)];
    for(const auto& p:mesh.primitives){size_t n=p.positions.size()/3;bool hasUv=p.uv.size()==n*2,hasN=p.normals.size()==p.positions.size();std::vector<float> v;v.reserve(n*8);
     for(size_t k=0;k<n;++k){float x=hasN?p.normals[k*3]:0,y=hasN?p.normals[k*3+1]:0,z=hasN?p.normals[k*3+2]:1,len=std::sqrt(x*x+y*y+z*z);float light=len>0?float(.5+.5*std::min(1.0,std::abs((x*.4-y*.6+z*.7)/(len*std::sqrt(1.01))))):.8f;
      v.insert(v.end(),{p.positions[k*3],p.positions[k*3+1],p.positions[k*3+2],light,light,light,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f});}
     GLuint vb=0;glGenBuffers(1,&vb);glBindBuffer(GL_ARRAY_BUFFER,vb);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(v.size()*4),v.data(),GL_DYNAMIC_DRAW);bool used=false;heroPrimVbo.push_back(vb);
     {GLuint sv=0;if(gpuSkinOk&&p.joints.size()==n*4&&p.weights.size()==n*4&&int(mesh.bones.size())<=skinMaxBones){std::vector<float> g;g.reserve(n*16);for(size_t k=0;k<n;++k){g.insert(g.end(),{p.positions[k*3],p.positions[k*3+1],p.positions[k*3+2],hasN?p.normals[k*3]:0.f,hasN?p.normals[k*3+1]:0.f,hasN?p.normals[k*3+2]:1.f,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f,float(p.joints[k*4]),float(p.joints[k*4+1]),float(p.joints[k*4+2]),float(p.joints[k*4+3]),p.weights[k*4],p.weights[k*4+1],p.weights[k*4+2],p.weights[k*4+3]});}
      glGenBuffers(1,&sv);glBindBuffer(GL_ARRAY_BUFFER,sv);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(g.size()*4),g.data(),GL_STATIC_DRAW);}heroSkinVbo.push_back(sv);}
     for(const auto& group:slopport::materialGroups(mesh,p)){if(group.indices.empty())continue;const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);GLuint ib=0;glGenBuffers(1,&ib);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ib);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(group.indices.size()*2),group.indices.data(),GL_STATIC_DRAW);
      heroGpu.push_back({vb,ib,GLsizei(group.indices.size()),v.size()*4+group.indices.size()*2,0,found==batchTextureNames.end()?batchFallback:found->second,mat.transparent});used=true;}
     if(!used){glDeleteBuffers(1,&vb);heroPrimVbo.back()=0;}}}
   for(long sa:shieldAssets){std::vector<ChunkGpu> kind;const auto& mesh=batch->assets.at(size_t(sa));
    for(const auto& p:mesh.primitives){size_t n=p.positions.size()/3;bool hasUv=p.uv.size()==n*2;std::vector<float> v;v.reserve(n*8);for(size_t k=0;k<n;++k)v.insert(v.end(),{p.positions[k*3]*0.01f,p.positions[k*3+1]*0.01f,p.positions[k*3+2]*0.01f,1.f,1.f,1.f,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f});
     GLuint vb=0;glGenBuffers(1,&vb);glBindBuffer(GL_ARRAY_BUFFER,vb);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(v.size()*4),v.data(),GL_STATIC_DRAW);bool used=false;
     for(const auto& group:slopport::materialGroups(mesh,p)){const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);GLuint ib=0;glGenBuffers(1,&ib);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ib);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(group.indices.size()*2),group.indices.data(),GL_STATIC_DRAW);
      kind.push_back({vb,ib,GLsizei(group.indices.size()),v.size()*4+group.indices.size()*2,0,found==batchTextureNames.end()?batchFallback:found->second,mat.transparent});used=true;}
     if(!used)glDeleteBuffers(1,&vb);}
    shieldGpu.push_back(std::move(kind));}
   for(long da:debrisAssets){if(da<0||size_t(da)>=batch->assets.size())continue;const auto& mesh=batch->assets[size_t(da)];std::vector<ChunkGpu> kind;
    for(const auto& p:mesh.primitives){size_t n=p.positions.size()/3;bool hasUv=p.uv.size()==n*2,hasN=p.normals.size()==p.positions.size();std::vector<float> v;v.reserve(n*8);
     /* centre the first copy and scale its longest side to 0.45 m (units of kind-4 meshes not established) */
     size_t pc=p.repeat>1?n/p.repeat:n;float lo[3]={INFINITY,INFINITY,INFINITY},hi[3]={-INFINITY,-INFINITY,-INFINITY};for(size_t k=0;k<pc;++k)for(int a=0;a<3;++a){lo[a]=std::min(lo[a],p.positions[k*3+a]);hi[a]=std::max(hi[a],p.positions[k*3+a]);}
     float ext=std::max({hi[0]-lo[0],hi[1]-lo[1],hi[2]-lo[2],1e-6f}),fit=0.45f/ext,cen[3]={(lo[0]+hi[0])*.5f,(lo[1]+hi[1])*.5f,(lo[2]+hi[2])*.5f};
     for(size_t k=0;k<n;++k){float x=hasN?p.normals[k*3]:0,y=hasN?p.normals[k*3+1]:0,z=hasN?p.normals[k*3+2]:1,len=std::sqrt(x*x+y*y+z*z);float light=len>0?float(.5+.5*std::min(1.0,std::abs((x*.4-y*.6+z*.7)/(len*std::sqrt(1.01))))):.8f;
      float px=(p.positions[k*3]-cen[0])*fit,py=(p.positions[k*3+1]-cen[1])*fit,pz=(p.positions[k*3+2]-cen[2])*fit;
      if(sceneLit){float il=len>0?1.f/len:0.f;v.insert(v.end(),{px,py,pz,x*il,y*il,len>0?z*il:1.f,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f});}
      else v.insert(v.end(),{px,py,pz,light,light,light,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f});}
     GLuint vb=0;glGenBuffers(1,&vb);glBindBuffer(GL_ARRAY_BUFFER,vb);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(v.size()*4),v.data(),GL_STATIC_DRAW);bool used=false;
     size_t perCopy=p.repeat>1?n/p.repeat:n; /* first copy only: a kind-4 mesh holds `repeat` pieces */
     for(const auto& group0:slopport::materialGroups(mesh,p)){std::vector<uint16_t> idx;for(size_t t=0;t+2<group0.indices.size();t+=3){if(group0.indices[t]<perCopy&&group0.indices[t+1]<perCopy&&group0.indices[t+2]<perCopy)idx.insert(idx.end(),{group0.indices[t],group0.indices[t+1],group0.indices[t+2]});}
      const auto& group=group0;if(idx.empty())continue;const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);GLuint ib=0;glGenBuffers(1,&ib);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ib);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(idx.size()*2),idx.data(),GL_STATIC_DRAW);
      kind.push_back({vb,ib,GLsizei(idx.size()),v.size()*4+idx.size()*2,0,found==batchTextureNames.end()?batchFallback:found->second,mat.transparent});used=true;}
     if(!used)glDeleteBuffers(1,&vb);}
    if(!kind.empty())debrisGpu.push_back(std::move(kind));}
   if(gpuSkinOk)for(auto& K:actorKinds){if(K.asset>=batch->assets.size())continue;const auto& mesh=batch->assets[K.asset];
    for(const auto& p:mesh.primitives){size_t n=p.positions.size()/3;if(!n||p.joints.size()!=n*4||p.weights.size()!=n*4)continue;bool hasUv=p.uv.size()==n*2,hasN=p.normals.size()==p.positions.size();std::vector<float> g;g.reserve(n*16);
     for(size_t k=0;k<n;++k)g.insert(g.end(),{p.positions[k*3],p.positions[k*3+1],p.positions[k*3+2],hasN?p.normals[k*3]:0.f,hasN?p.normals[k*3+1]:0.f,hasN?p.normals[k*3+2]:1.f,hasUv?p.uv[k*2]:0.f,hasUv?p.uv[k*2+1]:0.f,float(p.joints[k*4]),float(p.joints[k*4+1]),float(p.joints[k*4+2]),float(p.joints[k*4+3]),p.weights[k*4],p.weights[k*4+1],p.weights[k*4+2],p.weights[k*4+3]});
     if(mesh.bones.size()>80){ /* step 322: the shader holds 80 bones; larger bodies (nymphs) are cut into pieces that use at most 80 bones each, every piece with its own bone list */
      for(const auto& group:slopport::materialGroups(mesh,p)){const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);std::vector<uint16_t> palette,idx;std::vector<float> v;std::map<size_t,int> slot;std::map<uint16_t,uint16_t> vert;
       auto flush=[&]{if(idx.empty())return;GLuint b[2]{};glGenBuffers(2,b);glBindBuffer(GL_ARRAY_BUFFER,b[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(v.size()*4),v.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,b[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(idx.size()*2),idx.data(),GL_STATIC_DRAW);K.buffers.push_back(b[0]);K.buffers.push_back(b[1]);
        if(!K.anim&&K.rigidBone.empty()&&K.name.rfind("CREATURE_",0)==0&&lookSeen.insert(K.name+"#anim").second)__android_log_print(ANDROID_LOG_WARN,"SlopPortLook","%s NO_ANIM (static pose)",K.name.c_str());lookPart(K.name,mat.maps[1],found==batchTextureNames.end(),cutOf(mat));K.parts.push_back({b[0],b[1],GLsizei(idx.size()),found==batchTextureNames.end()?batchFallback:found->second,cutOf(mat),palette,blendOf(mat)});palette.clear();idx.clear();v.clear();slot.clear();vert.clear();};
       for(size_t t=0;t+2<group.indices.size();t+=3){std::set<size_t> need;for(int c=0;c<3;++c){size_t k=group.indices[t+size_t(c)];for(size_t j=0;j<4;++j)if(p.weights[k*4+j]>0&&!slot.count(size_t(p.joints[k*4+j])))need.insert(size_t(p.joints[k*4+j]));}
        if(palette.size()+need.size()>80){flush();for(int c=0;c<3;++c){size_t k=group.indices[t+size_t(c)];for(size_t j=0;j<4;++j)if(p.weights[k*4+j]>0)need.insert(size_t(p.joints[k*4+j]));}}
        for(size_t n:need){slot[n]=int(palette.size());palette.push_back(uint16_t(n));}
        for(int c=0;c<3;++c){uint16_t k=uint16_t(group.indices[t+size_t(c)]);auto f=vert.find(k);if(f==vert.end()){f=vert.emplace(k,uint16_t(vert.size())).first;size_t at=v.size();v.insert(v.end(),g.begin()+long(k)*16,g.begin()+long(k)*16+16);for(size_t j=0;j<4;++j)v[at+8+j]=p.weights[size_t(k)*4+j]>0?float(slot[size_t(p.joints[size_t(k)*4+j])]):0.f;}idx.push_back(f->second);}}
       flush();}
      continue;}
     GLuint vb=0;glGenBuffers(1,&vb);glBindBuffer(GL_ARRAY_BUFFER,vb);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(g.size()*4),g.data(),GL_STATIC_DRAW);K.buffers.push_back(vb);
     for(const auto& group:slopport::materialGroups(mesh,p)){if(group.indices.empty())continue;const auto& mat=mesh.materials[group.slot];auto found=batchTextureNames.find(mat.maps[1]);GLuint ib=0;glGenBuffers(1,&ib);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ib);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(group.indices.size()*2),group.indices.data(),GL_STATIC_DRAW);K.buffers.push_back(ib);
      if(!K.anim&&K.rigidBone.empty()&&K.name.rfind("CREATURE_",0)==0&&lookSeen.insert(K.name+"#anim").second)__android_log_print(ANDROID_LOG_WARN,"SlopPortLook","%s NO_ANIM (static pose)",K.name.c_str());lookPart(K.name,mat.maps[1],found==batchTextureNames.end(),cutOf(mat));K.parts.push_back({vb,ib,GLsizei(group.indices.size()),found==batchTextureNames.end()?batchFallback:found->second,cutOf(mat),{},blendOf(mat)});}}std::stable_partition(K.parts.begin(),K.parts.end(),[](const ActorPart& q){return !q.blend;});}
   buildBatchGroups(nullptr);
   if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Textured batch GPU upload failed");batchDirty=false;return;
  }
  if(batch)for(const auto& mesh:batch->assets){std::vector<ChunkGpu> buffers;for(const auto& p:mesh.primitives){std::vector<float> vertices;for(size_t i=0;i<p.positions.size();i+=3){float t=(p.positions[i+2]-mesh.minimum[2])/std::max(.001f,mesh.maximum[2]-mesh.minimum[2]);double x=p.normals[i],y=p.normals[i+1],z=p.normals[i+2],n=std::sqrt(x*x+y*y+z*z);float light=n>0?float(.3+.7*std::min(1.0,std::abs((x*.4-y*.6+z*.7)/(n*std::sqrt(1.01))))):.7f;vertices.insert(vertices.end(),{p.positions[i],p.positions[i+1],p.positions[i+2],(.42f+.35f*t)*light,(.3f+.32f*t)*light,(.18f+.25f*t)*light});}GLuint ids[2]{};glGenBuffers(2,ids);glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(float),vertices.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,p.indices.size()*sizeof(uint16_t),p.indices.data(),GL_STATIC_DRAW);buffers.push_back({ids[0],ids[1],GLsizei(p.indices.size()),vertices.size()*sizeof(float)+p.indices.size()*sizeof(uint16_t)});}batchBuffers.push_back(std::move(buffers));}
  if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Batch GPU upload failed");batchDirty=false;
 }
 void uploadTerrainTextured(){
  {const uint8_t water[4]={38,74,92,255};glGenTextures(1,&waterTexture);glBindTexture(GL_TEXTURE_2D,waterTexture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,water);}
  uploadTerrainRegion(*terrain,*terrainThemes,Vec3{0,0,0});
  for(const auto& e:extraGrounds)if(e.themes->dominant.size()==size_t(e.terrain->width+1)*(e.terrain->height+1)){Vec3 off{e.origin[0]-terrainOrigin[0],e.origin[1]-terrainOrigin[1],e.origin[2]-terrainOrigin[2]};
   if(e.scenery)continue;uploadTerrainRegion(*e.terrain,*e.themes,off);}
  uploadScenery();
  std::stable_sort(terrainGroups.begin(),terrainGroups.end(),[](const StaticGroup& a,const StaticGroup& b){return std::tie(a.gpu.texture,a.gpu.material)<std::tie(b.gpu.texture,b.gpu.material);});
 }
 // Claude 2026-11-27: scenery LEVs (filler/sea seen from the playable region) merged across levels into one
 // buffer per texture (non-indexed-style triangles, flushed at 65k vertices): every 2nd height sample (2 m cells),
 // one theme per cell (dominant), cliff texture when the 2 m triangle spans > 2.4. Coarse culling (whole bucket).
 void uploadScenery(){
  const float uvScale=.25f;const int step=2;auto tex=[&](uint32_t id){auto f=batchTextureNames.find(id);return f==batchTextureNames.end()?batchFallback:f->second;};
  struct Bucket{std::vector<float> v;float lo[3]{INFINITY,INFINITY,INFINITY},hi[3]{-INFINITY,-INFINITY,-INFINITY};};std::map<std::array<int64_t,3>,Bucket> buckets; // key (texture, 128 m tile x, y) so the fog far plane can cull distant scenery
  auto flush=[&](const std::array<int64_t,3>& key,Bucket& b){GLuint t=GLuint(key[0]);if(b.v.empty())return;size_t n=b.v.size()/8;std::vector<uint16_t> idx(n);for(size_t k=0;k<n;++k)idx[k]=uint16_t(k);GLuint ids[2]{};glGenBuffers(2,ids);
   glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(b.v.size()*4),b.v.data(),GL_STATIC_DRAW);terrainVertexBuffers.push_back(ids[0]);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(n*2),idx.data(),GL_STATIC_DRAW);
   float c[3],r2=0;for(int k=0;k<3;++k){c[k]=(b.lo[k]+b.hi[k])*.5f;r2+=(b.hi[k]-b.lo[k])*(b.hi[k]-b.lo[k])*.25f;}
   terrainGroups.push_back({{ids[0],ids[1],GLsizei(n),b.v.size()*4+n*2,t,t,false},{c[0]+terrainOrigin[0],c[1]+terrainOrigin[1],c[2]+terrainOrigin[2],std::sqrt(r2)*1.01f+.01f}});b=Bucket{};};
  for(const auto& e:extraGrounds){if(!e.scenery||e.themes->dominant.size()!=size_t(e.terrain->width+1)*(e.terrain->height+1))continue;const auto& t=*e.terrain;const auto& th=*e.themes;
   float ox=e.origin[0]-terrainOrigin[0],oy=e.origin[1]-terrainOrigin[1],oz=e.origin[2]-terrainOrigin[2];float lowest=INFINITY;
   auto vert=[&](uint32_t gx,uint32_t gy,float* out){gx=std::min(gx,t.width);gy=std::min(gy,t.height);float z=t.at(gx,gy);float dx=(t.at(std::min(gx+step,t.width),gy)-t.at(gx>=uint32_t(step)?gx-step:0,gy))/(2.f*step),dy=(t.at(gx,std::min(gy+step,t.height))-t.at(gx,gy>=uint32_t(step)?gy-step:0))/(2.f*step);
    float nx=-dx,ny=-dy,len=std::sqrt(nx*nx+ny*ny+1),light=.55f+.45f*std::max(0.f,(nx*.4f-ny*.6f+.7f)/(len*1.005f));float p[8]={gx+ox,gy+oy,z+oz,sceneLit?nx/len:light,sceneLit?ny/len:light,0,gx*uvScale,gy*uvScale};std::copy(p,p+8,out);};
   for(uint32_t y=0;y<t.height;y+=step)for(uint32_t x=0;x<t.width;x+=step){float q[4][8];vert(x,y,q[0]);vert(x+step,y,q[1]);vert(x,y+step,q[2]);vert(x+step,y+step,q[3]);uint8_t dom=th.dominant[size_t(y)*(t.width+1)+x];
    for(int k=0;k<4;++k)lowest=std::min(lowest,q[k][2]);
    for(auto tri:{std::array<int,3>{0,1,3},std::array<int,3>{0,3,2}}){float a=q[tri[0]][2],b=q[tri[1]][2],c=q[tri[2]][2];bool cliff=std::max({a,b,c})-std::min({a,b,c})>2.4f&&th.cliff[dom];GLuint tx=tex(cliff?th.cliff[dom]:th.flat[dom]);
     std::array<int64_t,3> key{int64_t(tx),int64_t(std::floor((x+ox)/128.f)),int64_t(std::floor((y+oy)/128.f))};auto& B=buckets[key];if(B.v.size()/8+3>65535)flush(key,B);for(int k:tri){B.v.insert(B.v.end(),q[k],q[k]+8);for(int m=0;m<3;++m){B.lo[m]=std::min(B.lo[m],q[k][m]);B.hi[m]=std::max(B.hi[m],q[k][m]);}}}}
   if(lowest<seaHeight+oz){float x0=ox,y0=oy,x1=ox+t.width,y1=oy+t.height,z=seaHeight+oz;std::vector<float> w{x0,y0,z,1,1,1,0,0, x1,y0,z,1,1,1,0,0, x1,y1,z,1,1,1,0,0, x0,y1,z,1,1,1,0,0};const uint16_t wi[6]={0,1,2,0,2,3};GLuint ids[2]{};glGenBuffers(2,ids);
    glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(w.size()*4),w.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,12,wi,GL_STATIC_DRAW);
    waterGroups.push_back({{ids[0],ids[1],6,w.size()*4+12,0,waterTexture,false},{ox+t.width*.5f+terrainOrigin[0],oy+t.height*.5f+terrainOrigin[1],z+terrainOrigin[2],std::sqrt(float(t.width)*t.width*.25f+float(t.height)*t.height*.25f)+.01f}});}}
  for(auto& b:buckets)flush(b.first,b.second);
 }
 void uploadTerrainRegion(const slopport::Terrain& t,const slopport::TerrainThemes& th,Vec3 off,float cell=1.f){
  const float uvScale=.25f;const uint32_t R=256; // 256 cells: few draws; 16-bit indices hold per pair (<=65536 verts per region)
  auto tex=[&](uint32_t id){auto f=batchTextureNames.find(id);return f==batchTextureNames.end()?batchFallback:f->second;};
  for(uint32_t ry=0;ry<t.height;ry+=R)for(uint32_t rx=0;rx<t.width;rx+=R){uint32_t w=std::min(R,t.width-rx),h=std::min(R,t.height-ry);
   std::vector<float> v;v.reserve(size_t(w+1)*(h+1)*8);float lo=INFINITY,hi=-INFINITY;
   for(uint32_t y=0;y<=h;++y)for(uint32_t x=0;x<=w;++x){uint32_t gx=rx+x,gy=ry+y;float z=t.at(gx,gy);lo=std::min(lo,z);hi=std::max(hi,z);
    float dx=t.at(std::min(gx+1,t.width),gy)-t.at(gx?gx-1:0,gy),dy=t.at(gx,std::min(gy+1,t.height))-t.at(gx,gy?gy-1:0);float nx=-dx*.5f/cell,ny=-dy*.5f/cell,len=std::sqrt(nx*nx+ny*ny+1);
    float light=.55f+.45f*std::max(0.f,(nx*.4f-ny*.6f+.7f)/(len*1.005f));
    if(sceneLit){light=nx/len;}float lightY=sceneLit?ny/len:light;
    v.insert(v.end(),{float(gx)*cell+off[0],float(gy)*cell+off[1],z+off[2],light,lightY,light,gx*cell*uvScale,gy*cell*uvScale});}
   if(lo<seaHeight){float x0=float(rx)*cell+off[0],y0=float(ry)*cell+off[1],x1=float(rx+w)*cell+off[0],y1=float(ry+h)*cell+off[1],z=seaHeight+off[2];std::vector<float> q{x0,y0,z,1,1,1,0,0, x1,y0,z,1,1,1,0,0, x1,y1,z,1,1,1,0,0, x0,y1,z,1,1,1,0,0};const uint16_t qi[6]={0,1,2,0,2,3};
    GLuint ids[2]{};glGenBuffers(2,ids);glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(q.size()*4),q.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,12,qi,GL_STATIC_DRAW);
    waterGroups.push_back({{ids[0],ids[1],6,q.size()*4+12,0,waterTexture,false},{(rx+w*.5f)*cell+off[0]+terrainOrigin[0],(ry+h*.5f)*cell+off[1]+terrainOrigin[1],z+terrainOrigin[2],std::sqrt(w*w*.25f+h*h*.25f)*cell+.01f}});}
   // Blended terrain: key = (theme A, theme B, cliff). Vertex layout stays 8 floats: p3, (light, light, wB), uv2.
   struct Pair{std::vector<float> v;std::vector<uint16_t> i;std::vector<int32_t> remap;};std::map<std::array<int,3>,Pair> pairs;
   auto sampleStrength=[&](uint32_t gx,uint32_t gy,int theme){const auto& L=th.layers[size_t(gy)*(t.width+1)+gx];int s=0;for(int k=0;k<3;++k)if(L[k]==theme)s+=L[3+k];return s;};
   for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){uint16_t a=uint16_t(y*(w+1)+x),b=uint16_t(a+1),d=uint16_t(a+w+1),e=uint16_t(d+1);
    int sum[256]={0};const uint32_t cx4[4]={rx+x,rx+x+1,rx+x,rx+x+1},cy4[4]={ry+y,ry+y,ry+y+1,ry+y+1};for(int q=0;q<4;++q){const auto& L=th.layers[size_t(cy4[q])*(t.width+1)+cx4[q]];for(int k=0;k<3;++k)sum[L[k]]+=L[3+k];}
    int A=th.dominant[size_t(ry+y)*(t.width+1)+rx+x],B=A,ba=-1,bb=-1;for(int k=0;k<256;++k){if(sum[k]>ba){bb=ba;B=A;ba=sum[k];A=k;}else if(sum[k]>bb){bb=sum[k];B=k;}}if(bb*50<ba||!th.flat[B])B=A;
    for(auto tri:{std::array<uint16_t,3>{a,b,e},std::array<uint16_t,3>{a,e,d}}){float z0=v[tri[0]*8+2],z1=v[tri[1]*8+2],z2=v[tri[2]*8+2];bool cliff=std::max({z0,z1,z2})-std::min({z0,z1,z2})>1.2f*cell&&th.cliff[A];
     int lo2=std::min(A,B),hi2=std::max(A,B);std::array<int,3> key=cliff?std::array<int,3>{A,A,1}:std::array<int,3>{lo2,hi2,0};auto& P=pairs[key];if(P.remap.empty())P.remap.assign(v.size()/8,-1);
     for(auto idx:tri){if(P.remap[idx]<0){P.remap[idx]=int32_t(P.v.size()/8);uint32_t gx=rx+idx%(w+1),gy=ry+idx/(w+1);float wb=0;if(!cliff&&key[1]!=key[0]){int sa=sampleStrength(gx,gy,key[0]),sb=sampleStrength(gx,gy,key[1]);wb=sa+sb>0?float(sb)/(sa+sb):0.f;}
       const float* src=&v[size_t(idx)*8];P.v.insert(P.v.end(),{src[0],src[1],src[2],src[3],src[4],wb,src[6],src[7]});}P.i.push_back(uint16_t(P.remap[idx]));}}}
   float cx=(rx+w*.5f)*cell,cy=(ry+h*.5f)*cell,cz=(lo+hi)*.5f;std::array<float,4> sp{cx+off[0]+terrainOrigin[0],cy+off[1]+terrainOrigin[1],cz+off[2]+terrainOrigin[2],std::sqrt((w*w*.25f+h*h*.25f)*cell*cell+(hi-lo)*(hi-lo)*.25f)*1.01f+.01f};
   for(auto& item:pairs){auto& P=item.second;if(P.i.empty())continue;int A=item.first[0],Bt=item.first[1];bool cliff=item.first[2];GLuint ta=tex(cliff?th.cliff[A]:th.flat[A]),tb=tex(cliff?th.cliff[A]:th.flat[Bt]);
    GLuint ids[2]{};glGenBuffers(2,ids);glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(P.v.size()*4),P.v.data(),GL_STATIC_DRAW);terrainVertexBuffers.push_back(ids[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(P.i.size()*2),P.i.data(),GL_STATIC_DRAW);
    terrainGroups.push_back({{ids[0],ids[1],GLsizei(P.i.size()),P.v.size()*4+P.i.size()*2,tb,ta,false},sp});}}
 }
 void uploadTerrain() {
  for(auto b:terrainBuffers){glDeleteBuffers(1,&b.vertex);glDeleteBuffers(1,&b.index);}terrainBuffers.clear();
  for(auto& g:terrainGroups)glDeleteBuffers(1,&g.gpu.index);terrainGroups.clear();for(auto vb:terrainVertexBuffers)glDeleteBuffers(1,&vb);terrainVertexBuffers.clear();
  for(auto& g:waterGroups){glDeleteBuffers(1,&g.gpu.vertex);glDeleteBuffers(1,&g.gpu.index);}waterGroups.clear();if(waterTexture){glDeleteTextures(1,&waterTexture);waterTexture=0;}
  if(terrain&&terrainThemes&&batchTextured&&batch&&terrainThemes->dominant.size()==size_t(terrain->width+1)*(terrain->height+1)){if(buffer){glDeleteBuffers(1,&buffer);buffer=0;}uploadTerrainTextured();if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Textured terrain GPU upload failed");terrainDirty=false;return;}
  if(terrain&&buffer){glDeleteBuffers(1,&buffer);buffer=0;}
  if(terrain)for(const auto& chunk:terrain->chunks){auto mesh=slopport::terrainMesh(*terrain,chunk);GLuint ids[2]{};glGenBuffers(2,ids);
   glBindBuffer(GL_ARRAY_BUFFER,ids[0]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(mesh.vertices.size()*sizeof(float)),mesh.vertices.data(),GL_STATIC_DRAW);
   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ids[1]);glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(mesh.indices.size()*sizeof(uint16_t)),mesh.indices.data(),GL_STATIC_DRAW);
   terrainBuffers.push_back({ids[0],ids[1],GLsizei(mesh.indices.size()),mesh.vertices.size()*sizeof(float)+mesh.indices.size()*sizeof(uint16_t)});
  }
  if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Terrain GPU upload failed");terrainDirty=false;
 }
 int a2cSamples=-1; int width=640,height=360; // step 229: real size of the EGL draw surface, read every frame (render_cfg / MSAA)
 static GLuint shader(GLenum type,const char* source) {std::string grey;if(type==GL_FRAGMENT_SHADER){grey=source;size_t m=grey.find("void main()");if(m!=std::string::npos){grey.replace(m,11,"uniform float satD;void picture()");grey+="\nvoid main(){picture();gl_FragColor.rgb=mix(gl_FragColor.rgb,vec3(dot(gl_FragColor.rgb,vec3(0.299,0.587,0.114))),satD);}";source=grey.c_str();}}
  GLuint result=glCreateShader(type);glShaderSource(result,1,&source,nullptr);glCompileShader(result);
  GLint ok=0;glGetShaderiv(result,GL_COMPILE_STATUS,&ok);
  if(!ok){glDeleteShader(result);throw std::runtime_error("Scene shader compilation failed");}return result;
 }
 void surface() {
  // Previous names belong to the destroyed EGL context; never delete them here.
  skyProgram=0;heroGpu.clear();heroPrimVbo.clear();heroSkinVbo.clear();for(auto& k:actorKinds){k.buffers.clear();k.parts.clear();}shieldGpu.clear();debrisGpu.clear(); /* step 438: these names also died with the context; the batch upload used to glDelete them and so deleted the NEW context objects that reused the numbers -> every frame "Batch GL draw failed" after HOME/resume */
  program=0;buffer=0;materialProgram=0;boltProgram=0;saturationSet=1.f;boltTexture=0;terrainProgram=0;environmentProgram=0;textureNames.clear();terrainBuffers.clear();batchBuffers.clear();batchGroups.clear();terrainGroups.clear();terrainVertexBuffers.clear();waterGroups.clear();waterTexture=0;batchTextureNames.clear();batchFallback=0;batchDirty=bool(batch);meshBuffers.clear();transparentBuffers.clear();meshDraws.clear();orderReady=false;terrainDirty=bool(terrain);meshDirty=bool(staticMesh);simulation.resetClock();
  GLuint vs=shader(GL_VERTEX_SHADER,"attribute vec3 p;attribute vec3 c;uniform mat4 m;varying vec3 color;void main(){color=c;gl_Position=m*vec4(p,1.0);}");
  GLuint fs=shader(GL_FRAGMENT_SHADER,"precision mediump float;varying vec3 color;void main(){gl_FragColor=vec4(color,1.0);}");
  program=glCreateProgram();glAttachShader(program,vs);glAttachShader(program,fs);glBindAttribLocation(program,0,"p");glBindAttribLocation(program,1,"c");glLinkProgram(program);glDeleteShader(vs);glDeleteShader(fs);
  GLint ok=0;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok)throw std::runtime_error("Scene program link failed");matrix=glGetUniformLocation(program,"m");
  GLuint tvs=shader(GL_VERTEX_SHADER,"attribute vec3 p;attribute vec3 c;attribute vec2 u;uniform mat4 m;uniform vec2 fogr;varying vec3 light;varying vec2 uv;varying float fog;uniform float lit;uniform vec3 sunL;uniform vec3 ldif;uniform vec3 lamb;uniform vec3 lback;vec3 shade(vec3 n){float d=dot(n,sunL);return (lamb+ldif*max(d,0.0)+lback*max(-d,0.0))*2.0;}void main(){light=lit>0.5?shade(normalize(c+vec3(0.0,0.0,1e-4))):c;uv=u;gl_Position=m*vec4(p,1.0);fog=clamp((gl_Position.w-fogr.x)*fogr.y,0.0,1.0);}");
  GLuint tfs=shader(GL_FRAGMENT_SHADER,"precision highp float;varying vec3 light;varying vec2 uv;varying float fog;uniform highp sampler2D tex;uniform float cutout;uniform float opacity;uniform vec3 fogc;uniform float keep;void main(){if(keep<1.0){vec2 q=floor(gl_FragCoord.xy);if(fract(sin(dot(q,vec2(12.9898,78.233)))*43758.5453)>=keep)discard;}vec4 rgba=texture2D(tex,uv);rgba.a*=opacity;rgba.a=floor(rgba.a*4096.0)/4096.0;float oa=rgba.a;if(cutout>=1000.0){float r=cutout-1000.0;float a8=rgba.a*255.0;if(a8<=r-24.0)discard;oa=clamp((a8-r)/48.0+0.5,0.0,1.0);}else if(cutout>=0.0&&floor(rgba.a*255.0+0.5)<=cutout)discard;gl_FragColor=vec4(mix(rgba.rgb*light,fogc,fog),oa);}");
  materialProgram=glCreateProgram();glAttachShader(materialProgram,tvs);glAttachShader(materialProgram,tfs);glBindAttribLocation(materialProgram,0,"p");glBindAttribLocation(materialProgram,1,"c");glBindAttribLocation(materialProgram,2,"u");glLinkProgram(materialProgram);glDeleteShader(tvs);glDeleteShader(tfs);glGetProgramiv(materialProgram,GL_LINK_STATUS,&ok);if(!ok)throw std::runtime_error("Material shader link failed");materialMatrix=glGetUniformLocation(materialProgram,"m");alphaTest=glGetUniformLocation(materialProgram,"cutout");drawOpacity=glGetUniformLocation(materialProgram,"opacity");materialKeep=glGetUniformLocation(materialProgram,"keep");glUseProgram(materialProgram);glUniform1f(materialKeep,1.f);materialFog=glGetUniformLocation(materialProgram,"fogr");{GLint maxv=0;glGetIntegerv(GL_MAX_VERTEX_UNIFORM_VECTORS,&maxv);skinProgram=0;gpuSkinOk=false;if(maxv>=256){skinMaxBones=std::max(80,std::min(255,(maxv-48)/3)); /* step 219: bone palette sized by the GPU (WOOD_NYMPH > 80 bones) */GLuint a=shader(GL_VERTEX_SHADER,(std::string("attribute vec3 p;attribute vec3 c;attribute vec2 u;attribute vec4 j;attribute vec4 w;uniform mat4 m;uniform mat4 mdl;uniform vec2 fogr;uniform vec4 bones["+std::to_string(skinMaxBones*3)+"];varying vec3 light;varying vec2 uv;varying float fog;uniform float lit;uniform vec3 sunL;uniform vec3 ldif;uniform vec3 lamb;uniform vec3 lback;vec3 shade(vec3 n){float d=dot(n,sunL);return (lamb+ldif*max(d,0.0)+lback*max(-d,0.0))*2.0;}void main(){vec4 q=vec4(p,1.0);vec3 sp=vec3(0.0);vec3 sn=vec3(0.0);for(int k=0;k<4;++k){float wk=w[k];if(wk>0.0){int b=int(j[k]+0.5)*3;vec4 r0=bones[b];vec4 r1=bones[b+1];vec4 r2=bones[b+2];sp+=wk*vec3(dot(r0,q),dot(r1,q),dot(r2,q));sn+=wk*vec3(dot(r0.xyz,c),dot(r1.xyz,c),dot(r2.xyz,c));}}vec3 n=normalize(mat3(mdl)*sn+vec3(0.0,0.0,1e-5));light=lit>0.5?shade(n):vec3(0.5+0.5*abs(dot(n,vec3(0.4,-0.6,0.7))/1.005));uv=u;gl_Position=m*vec4(sp,1.0);fog=clamp((gl_Position.w-fogr.x)*fogr.y,0.0,1.0);}")).c_str()),b=shader(GL_FRAGMENT_SHADER,/* step 439: the old nested cutout test (copied from the material shader) never discarded anything on the Redmi's Adreno although the uniform was 127 */"precision highp float;varying vec3 light;varying vec2 uv;varying float fog;uniform highp sampler2D tex;uniform float cutout;uniform float opacity;uniform vec3 fogc;void main(){vec4 rgba=texture2D(tex,uv);if(rgba.a*255.0<cutout)discard;gl_FragColor=vec4(mix(rgba.rgb*light,fogc,fog),rgba.a*opacity);}");
   skinProgram=glCreateProgram();glAttachShader(skinProgram,a);glAttachShader(skinProgram,b);const char* at[5]={"p","c","u","j","w"};for(int k=0;k<5;++k)glBindAttribLocation(skinProgram,GLuint(k),at[k]);glLinkProgram(skinProgram);glDeleteShader(a);glDeleteShader(b);GLint lk=0;glGetProgramiv(skinProgram,GL_LINK_STATUS,&lk);
   if(lk){gpuSkinOk=true;skinM=glGetUniformLocation(skinProgram,"m");skinMdl=glGetUniformLocation(skinProgram,"mdl");skinBones=glGetUniformLocation(skinProgram,"bones");skinFog=glGetUniformLocation(skinProgram,"fogr");skinSky=glGetUniformLocation(skinProgram,"fogc");skinCut=glGetUniformLocation(skinProgram,"cutout");skinOpacity=glGetUniformLocation(skinProgram,"opacity");for(int k=0;k<5;++k)skinL[k]=glGetUniformLocation(skinProgram,litNames[k]);glUseProgram(skinProgram);glUniform1i(glGetUniformLocation(skinProgram,"tex"),0);}else{glDeleteProgram(skinProgram);skinProgram=0;}}__android_log_print(ANDROID_LOG_INFO,"SlopPort","GPU skinning: maxVertexUniforms=%d program=%s",maxv,gpuSkinOk?"ok":"fallback CPU");}materialSky=glGetUniformLocation(materialProgram,"fogc");for(int k=0;k<5;++k)matL[k]=glGetUniformLocation(materialProgram,litNames[k]);glUseProgram(materialProgram);glUniform1i(glGetUniformLocation(materialProgram,"tex"),0);
  {GLuint a=shader(GL_VERTEX_SHADER,"attribute vec3 p;attribute vec3 c;attribute vec2 u;uniform mat4 m;uniform vec2 fogr;varying vec3 lt;varying float bw;varying vec2 uv;varying float fog;uniform float lit;uniform vec3 sunL;uniform vec3 ldif;uniform vec3 lamb;uniform vec3 lback;vec3 shade(vec3 n){float d=dot(n,sunL);return (lamb+ldif*max(d,0.0)+lback*max(-d,0.0))*2.0;}void main(){bw=c.z;lt=lit>0.5?shade(vec3(c.x,c.y,sqrt(max(0.0,1.0-dot(c.xy,c.xy))))):vec3(c.x);uv=u;gl_Position=m*vec4(p,1.0);fog=clamp((gl_Position.w-fogr.x)*fogr.y,0.0,1.0);}");
   GLuint b=shader(GL_FRAGMENT_SHADER,"precision mediump float;varying vec3 lt;varying float bw;varying vec2 uv;varying float fog;uniform sampler2D t0;uniform sampler2D t1;uniform float blend;uniform vec3 fogc;void main(){vec3 c=texture2D(t0,uv).rgb;if(blend>0.5)c=mix(c,texture2D(t1,uv).rgb,bw);gl_FragColor=vec4(mix(c*lt,fogc,fog),1.0);}");
   terrainProgram=glCreateProgram();glAttachShader(terrainProgram,a);glAttachShader(terrainProgram,b);glBindAttribLocation(terrainProgram,0,"p");glBindAttribLocation(terrainProgram,1,"c");glBindAttribLocation(terrainProgram,2,"u");glLinkProgram(terrainProgram);glDeleteShader(a);glDeleteShader(b);glGetProgramiv(terrainProgram,GL_LINK_STATUS,&ok);if(!ok)throw std::runtime_error("Terrain shader link failed");
   terrainMatrix=glGetUniformLocation(terrainProgram,"m");terrainBlend=glGetUniformLocation(terrainProgram,"blend");terrainFog=glGetUniformLocation(terrainProgram,"fogr");terrainSky=glGetUniformLocation(terrainProgram,"fogc");for(int k=0;k<5;++k)terL[k]=glGetUniformLocation(terrainProgram,litNames[k]);glUseProgram(terrainProgram);glUniform1i(glGetUniformLocation(terrainProgram,"t0"),0);glUniform1i(glGetUniformLocation(terrainProgram,"t1"),1);}
  environmentProgram=slopport::createEnvironmentProgram();environmentMatrix=glGetUniformLocation(environmentProgram,"m");glUseProgram(environmentProgram);glUniform1i(glGetUniformLocation(environmentProgram,"tex"),0);glUniform1i(glGetUniformLocation(environmentProgram,"reflection"),1);
  std::vector<float> vertices;
  auto vertex=[&](Vec3 p,Vec3 color){for(float v:p)vertices.push_back(v);for(float v:color)vertices.push_back(v);};
  auto face=[&](Vec3 a,Vec3 b,Vec3 c,Vec3 d,Vec3 color){vertex(a,color);vertex(b,color);vertex(c,color);vertex(a,color);vertex(c,color);vertex(d,color);};
  face({-350,-350,-1},{350,-350,-1},{350,350,-1},{-350,350,-1},{0.16f,0.27f,0.32f});
  face({-50,-50,0},{50,-50,0},{50,-50,100},{-50,-50,100},{0.95f,0.35f,0.12f});
  face({50,-50,0},{50,50,0},{50,50,100},{50,-50,100},{0.2f,0.75f,0.4f});
  face({50,50,0},{-50,50,0},{-50,50,100},{50,50,100},{0.2f,0.45f,0.95f});
  face({-50,50,0},{-50,-50,0},{-50,-50,100},{-50,50,100},{0.75f,0.2f,0.65f});
  face({-50,-50,100},{50,-50,100},{50,50,100},{-50,50,100},{1,0.8f,0.25f});
  face({-50,50,0},{50,50,0},{50,-50,0},{-50,-50,0},{0.4f,0.4f,0.4f});
  glGenBuffers(1,&buffer);glBindBuffer(GL_ARRAY_BUFFER,buffer);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(vertices.size()*sizeof(float)),vertices.data(),GL_STATIC_DRAW);
  if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Scene VBO creation failed");++contexts;
 }
 std::array<double,11> draw(uint64_t now,bool animated) {
  if(!program||(!buffer&&!terrain&&!staticMesh&&!batch))throw std::runtime_error("Scene context is not ready");
  if(animated)simulation.frame(now);else simulation.resetClock();
  auto point=simulation.interpolated();
  if(!batchDirty)for(auto id:morphDirty){auto t=batchTextureNames.find(id);if(t==batchTextureNames.end())continue;const auto& im=batchMaterials.images.at(id);glBindTexture(GL_TEXTURE_2D,t->second);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,im.width,im.height,0,GL_RGBA,GL_UNSIGNED_BYTE,im.rgba.data());glGenerateMipmap(GL_TEXTURE_2D);}morphDirty.clear();
  updateShells();if(batchDirty){uploadBatch();if(batchTextured&&terrainThemes)terrainDirty=true;}else if(!batchCellsDirty.empty())rebuildBatchCells();
  if(terrainDirty)uploadTerrain();
  if(meshDirty)uploadMesh();
  Mat4 vp=multiply(perspective(1.0471975512f,float(width)/height,0.1f,50),lookAt({7,-10,7},{0,0,0.5f},{0,0,1}));
  {EGLDisplay ed=eglGetCurrentDisplay();EGLSurface es=eglGetCurrentSurface(EGL_DRAW);EGLint ew=0,eh=0;if(ed!=EGL_NO_DISPLAY&&es!=EGL_NO_SURFACE&&eglQuerySurface(ed,es,EGL_WIDTH,&ew)&&eglQuerySurface(ed,es,EGL_HEIGHT,&eh)&&ew>0&&eh>0){width=ew;height=eh;}}
  if(a2cSamples<0){GLint sm=0;glGetIntegerv(GL_SAMPLES,&sm);a2cSamples=sm;} // step 230: alpha-to-coverage for cutout materials when MSAA is on
  glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);  glViewport(0,0,width,height);glDepthMask(GL_TRUE);glDisableVertexAttribArray(2);glDisableVertexAttribArray(3);glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LESS);glDisable(GL_BLEND);glDisable(GL_CULL_FACE);
  slopport::WorldLighting::Sample ws{};bool wl=world&&sceneLit;if(wl){ws=world->at(worldHour);sky=ws.fog;}
  // Claude 2026-11-29: sky behind the scene: theme SkyTexture0/1 (blended by hour + SkyTexture1Blend; u = azimuth, v = elevation), overlaid by the SkyGradient
  // Bottom->Top colours with their alpha rows (day: top alpha 0, bottom ~0.1); horizon blends into the fog colour. Composition approximated.
  bool skyDrawn=false;if(wl&&batchCamera&&batch&&world->themeName.find("INTERNALS")==std::string::npos){ /* step 228: ENVIRONMENT_INTERNALS has a magenta placeholder sky (indoor theme, no sky) */glClearColor(sky[0],sky[1],sky[2],1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);skyDrawn=true;if(!skyProgram){GLuint a=shader(GL_VERTEX_SHADER,"attribute vec2 p;varying vec2 q;void main(){q=p;gl_Position=vec4(p,0.999,1.0);}"),b=shader(GL_FRAGMENT_SHADER,
    "precision mediump float;varying vec2 q;uniform vec3 f;uniform vec3 r;uniform vec3 u;uniform vec2 t;uniform vec3 fogc;uniform vec3 bot;uniform vec3 top;uniform vec2 al;uniform vec4 sw;uniform sampler2D s0;uniform sampler2D s1;uniform sampler2D s2;uniform sampler2D s3;"
    "void main(){vec3 d=normalize(f+q.x*t.x*r+q.y*t.y*u);float z=d.z;vec2 st=vec2(abs(atan(d.y,d.x)*0.31830989),1.0-asin(clamp(z,0.0,1.0))*0.63661977);vec3 c=texture2D(s0,st).rgb*sw.x+texture2D(s1,st).rgb*sw.y+texture2D(s2,st).rgb*sw.z+texture2D(s3,st).rgb*sw.w;float k=smoothstep(0.0,0.8,z);c=mix(c,mix(bot,top,k),mix(al.y,al.x,k));c=mix(fogc,c,smoothstep(0.0,0.15,z));gl_FragColor=vec4(c,1.0);}");
    skyProgram=glCreateProgram();glAttachShader(skyProgram,a);glAttachShader(skyProgram,b);glBindAttribLocation(skyProgram,0,"p");glLinkProgram(skyProgram);glDeleteShader(a);glDeleteShader(b);}
   float fx=cameraTarget[0]-cameraEye[0],fy=cameraTarget[1]-cameraEye[1],fz=cameraTarget[2]-cameraEye[2],fl=std::sqrt(fx*fx+fy*fy+fz*fz);if(fl>1e-6f){fx/=fl;fy/=fl;fz/=fl;
    float rx=fy,ry=-fx,rl=std::sqrt(rx*rx+ry*ry);if(rl<1e-6f){rx=1;ry=0;rl=1;}rx/=rl;ry/=rl;float ux=ry*fz,uy=-rx*fz,uz=rx*fy-ry*fx;
    float th=std::tan(1.0471975512f*.5f);static const float tri[6]={-1,-1,3,-1,-1,3};glUseProgram(skyProgram);
    glUniform3f(glGetUniformLocation(skyProgram,"f"),fx,fy,fz);glUniform3f(glGetUniformLocation(skyProgram,"r"),rx,ry,0);glUniform3f(glGetUniformLocation(skyProgram,"u"),ux,uy,uz);glUniform2f(glGetUniformLocation(skyProgram,"t"),th*float(width)/height,th);
    glUniform3f(glGetUniformLocation(skyProgram,"fogc"),sky[0],sky[1],sky[2]);glUniform3f(glGetUniformLocation(skyProgram,"bot"),ws.sky[0],ws.sky[1],ws.sky[2]);glUniform3f(glGetUniformLocation(skyProgram,"top"),ws.skyTop[0],ws.skyTop[1],ws.skyTop[2]);{float wsum=0;for(int i=0;i<4;++i){GLuint tx=0;auto fnd=batchTextureNames.find(ws.skyTex[i]);if(ws.skyTex[i]&&fnd!=batchTextureNames.end())tx=fnd->second;float wgt=tx?ws.skyWeight[i]:0.f;wsum+=wgt;glActiveTexture(GL_TEXTURE0+i);glBindTexture(GL_TEXTURE_2D,tx?tx:batchFallback);const char* nm[4]={"s0","s1","s2","s3"};glUniform1i(glGetUniformLocation(skyProgram,nm[i]),i);}glActiveTexture(GL_TEXTURE0);float sc=wsum>0.01f?1.f/wsum:0.f;glUniform4f(glGetUniformLocation(skyProgram,"sw"),ws.skyWeight[0]*sc,ws.skyWeight[1]*sc,ws.skyWeight[2]*sc,ws.skyWeight[3]*sc);}glUniform2f(glGetUniformLocation(skyProgram,"al"),ws.skyTopAlpha,ws.skyBottomAlpha);
    glBindBuffer(GL_ARRAY_BUFFER,0);glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);glDisableVertexAttribArray(1);glDisableVertexAttribArray(2);glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,tri);glDrawArrays(GL_TRIANGLES,0,3);
    glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);glEnableVertexAttribArray(1);}}
  glClearColor(sky[0],sky[1],sky[2],1)/*Claude 2026-11-28: sky = fog colour (setSky); default dark keeps device tests valid*/;if(!skyDrawn)glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  glUseProgram(program);glBindBuffer(GL_ARRAY_BUFFER,buffer);glEnableVertexAttribArray(0);glEnableVertexAttribArray(1);
  if(batch){
   if(boundsFor!=batch.get()){batchSpheres.clear();batchSpheres.reserve(batch->instances.size());Vec3 low{INFINITY,INFINITY,INFINITY},high{-INFINITY,-INFINITY,-INFINITY};
    for(const auto& instance:batch->instances){const auto& m=batch->assets.at(instance.asset);std::array<std::array<float,4>,8> corners;Vec3 a{INFINITY,INFINITY,INFINITY},b{-INFINITY,-INFINITY,-INFINITY};
     for(unsigned mask=0;mask<8;++mask){auto v=apply(instance.model,{mask&1?m.maximum[0]:m.minimum[0],mask&2?m.maximum[1]:m.minimum[1],mask&4?m.maximum[2]:m.minimum[2]});corners[mask]=v;for(size_t i=0;i<3;++i){low[i]=std::min(low[i],v[i]);high[i]=std::max(high[i],v[i]);a[i]=std::min(a[i],v[i]);b[i]=std::max(b[i],v[i]);}}
     std::array<float,4> sphere{(a[0]+b[0])*.5f,(a[1]+b[1])*.5f,(a[2]+b[2])*.5f,0};for(const auto& c:corners){float dx=c[0]-sphere[0],dy=c[1]-sphere[1],dz=c[2]-sphere[2];sphere[3]=std::max(sphere[3],std::sqrt(dx*dx+dy*dy+dz*dz));}sphere[3]=sphere[3]*1.001f+1e-4f;batchSpheres.push_back(sphere);}
    batchLow=low;batchHigh=high;boundsFor=batch.get();}
   const Vec3& low=batchLow;const Vec3& high=batchHigh;
   float extent=std::max({high[0]-low[0],high[1]-low[1],high[2]-low[2]});if(extent<.001f)throw std::runtime_error("Degenerate batch bounds");Vec3 center{};for(size_t i=0;i<3;++i)center[i]=(low[i]+high[i])*.5f;float side=reverseView?-1.f:1.f;
   auto view=batchCamera?lookAt(cameraEye,cameraTarget,{0,0,1}):lookAt({center[0]+side*extent*.95f,center[1]-side*extent*1.2f,center[2]+extent*.65f},center,{0,0,1});auto vp=multiply(perspective(1.0471975512f,float(width)/height,.01f,batchCamera&&fogEnd>0?fogEnd:batchCamera&&cameraFar>0?cameraFar:extent*20),view);
   applySaturation();{bool on=batchCamera&&fogEnd>fogStart;float fx=on?fogStart:1e30f,fy=on?1.f/(fogEnd-fogStart):0.f;glUseProgram(materialProgram);glUniform2f(materialFog,fx,fy);glUniform3f(materialSky,sky[0],sky[1],sky[2]);glUseProgram(terrainProgram);glUniform2f(terrainFog,fx,fy);glUniform3f(terrainSky,sky[0],sky[1],sky[2]);for(GLint* L:{terL,matL}){glUseProgram(L==terL?terrainProgram:materialProgram);glUniform1f(L[0],wl?1.f:0.f);if(wl){glUniform3f(L[1],ws.sunDir[0],ws.sunDir[1],ws.sunDir[2]);glUniform3f(L[2],ws.diffuse[0],ws.diffuse[1],ws.diffuse[2]);glUniform3f(L[3],ws.ambient[0],ws.ambient[1],ws.ambient[2]);glUniform3f(L[4],ws.backlight[0],ws.backlight[1],ws.backlight[2]);}}glUseProgram(program);}uint64_t triangles=0,bytes=0,calls=0,culled=0;
   std::array<std::array<float,4>,6> planes;for(int k=0;k<6;++k){int r=k/2;float sign=(k&1)?-1.f:1.f;std::array<float,4> q;for(int c=0;c<4;++c)q[c]=vp[c*4+3]+sign*vp[c*4+r];float n=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]);if(n>0)for(auto& v:q)v/=n;planes[k]=q;}
   auto visible=[&](const std::array<float,4>& sp){for(const auto& q:planes)if(q[0]*sp[0]+q[1]*sp[1]+q[2]*sp[2]+q[3]<-sp[3])return false;return true;};
   Mat4 ground{};ground[0]=ground[5]=ground[10]=ground[15]=1;for(size_t i=0;i<3;++i)ground[12+i]=terrainOrigin[i];auto groundMvp=multiply(vp,ground);
   if(!terrainGroups.empty()&&!hideTerrain){glUseProgram(terrainProgram);glUniformMatrix4fv(terrainMatrix,1,GL_FALSE,groundMvp.data());GLuint b0=0,b1=0;float bl=-1;
    for(const auto& g:terrainGroups){const auto& b=g.gpu;bytes+=b.bytes;if(batchCulling&&!visible(g.sphere)){++culled;continue;}if(b.texture!=b0){glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,b.texture);b0=b.texture;}float want=b.material!=b.texture?1.f:0.f;if(want!=bl){glUniform1f(terrainBlend,want);bl=want;}if(want>0&&b.material!=b1){glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,b.material);b1=b.material;}slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}
    glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,0);glActiveTexture(GL_TEXTURE0);
    glDisableVertexAttribArray(2);glUseProgram(program);}
   glUniformMatrix4fv(matrix,1,GL_FALSE,groundMvp.data());for(const auto& b:terrainBuffers){slopport::drawMaterialRange(b.vertex,b.index,0,b.count,false);triangles+=b.count/3;bytes+=b.bytes;++calls;}
   for(const auto& asset:batchBuffers)for(const auto& b:asset)bytes+=b.bytes;
   if(placedObjectVisible&&batchTextured){glUseProgram(materialProgram);glUniform1f(drawOpacity,1);glActiveTexture(GL_TEXTURE0);GLuint bound=0;float cut=-2;
    glUniformMatrix4fv(materialMatrix,1,GL_FALSE,vp.data());
    uint32_t cullMode=0;float keepSet=1.f;glUniform1f(materialKeep,1.f);for(const auto& g:batchGroups){const auto& b=g.gpu;bytes+=b.bytes;if(batchCulling&&!visible(g.sphere)){++culled;continue;}float keepNow=1.f;if(batchCulling&&fadeCulling&&g.fade>0&&batchCamera){float dx=g.sphere[0]-cameraEye[0],dy=g.sphere[1]-cameraEye[1],dz=g.sphere[2]-cameraEye[2];float d=std::sqrt(dx*dx+dy*dy+dz*dz)-g.sphere[3];if(d>g.fade){++culled;continue;}float band=std::max(3.f,g.fade*0.15f);keepNow=std::min(1.f,(g.fade-d)/band);} /* step 138: dithered fade over the last 15% (>=3 m) */
    if(keepNow!=keepSet){glUniform1f(materialKeep,keepNow);keepSet=keepNow;}if(b.material!=cullMode){if(!b.material||noCull)glDisable(GL_CULL_FACE);else{glEnable(GL_CULL_FACE);glCullFace(GL_BACK);glFrontFace(b.material==1?CULL_FRONT_A:CULL_FRONT_B);}cullMode=b.material;}if(b.texture!=bound){glBindTexture(GL_TEXTURE_2D,b.texture);bound=b.texture;}float want=b.cutout?(a2cSamples>0?1127.f:127.f):-1.f;if(want!=cut){glUniform1f(alphaTest,want);cut=want;if(a2cSamples>0){if(want>=1000.f)glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);else glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);}}slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}
    if(keepSet!=1.f)glUniform1f(materialKeep,1.f);glDisable(GL_CULL_FACE);glFrontFace(GL_CCW);
    if(heroVisible&&!heroGpu.empty()&&heroClip>=0&&size_t(heroClip)<heroAnims.size()){const auto& mesh=batch->assets[size_t(heroAsset)];
     if(heroBindLocal.size()!=mesh.bones.size())heroBindLocal=slopport::bindLocals(mesh);
     auto hm=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);
     bool fade=heroFrom>=0&&size_t(heroFrom)<heroAnims.size()&&heroFade>0;slopport::skinMatrices(mesh,heroBindLocal,&heroAnims[size_t(heroClip)],&heroBindings[size_t(heroClip)],heroTime,heroSkin,fade?&heroAnims[size_t(heroFrom)]:nullptr,fade?&heroBindings[size_t(heroFrom)]:nullptr,heroFromTime,heroFade,nullptr,heroBase>=0&&size_t(heroBase)<heroAnims.size()?&heroAnims[size_t(heroBase)]:nullptr,heroBase>=0&&size_t(heroBase)<heroAnims.size()?&heroBindings[size_t(heroBase)]:nullptr,heroBaseTime);
     if(heroLegs>=0&&size_t(heroLegs)<heroAnims.size()&&heroLegsWeight>0){ /* step 298: pelvis and legs from a strafe clip, the rest of the body moved by the pelvis shift (in mesh space) */
      slopport::skinMatrices(mesh,heroBindLocal,&heroAnims[size_t(heroLegs)],&heroBindings[size_t(heroLegs)],heroLegsTime,heroLegSkin);float shift[3]{};for(size_t i=0;i<mesh.bones.size();++i)if(mesh.bones[i].name=="Bip01 Pelvis"){auto inv=slopport::affineInverse(mesh.bones[i].ibm),a=slopport::affineMul(heroSkin[i],inv),b=slopport::affineMul(heroLegSkin[i],inv);for(int r=0;r<3;++r)shift[r]=b[r*4+3]-a[r*4+3];}
      float w=std::min(1.f,heroLegsWeight);for(size_t i=0;i<mesh.bones.size();++i){const auto& nm=mesh.bones[i].name;bool leg=false;for(const char* q:{"Pelvis","Thigh","Calf","Foot","Toe"})leg|=nm.find(q)!=std::string::npos;if(leg)for(int k=0;k<12;++k)heroSkin[i][k]+=(heroLegSkin[i][k]-heroSkin[i][k])*w;else for(int r=0;r<3;++r)heroSkin[i][r*4+3]+=shift[r]*w;}}
     shapeHero(mesh);
     for(size_t pi=0;pi<mesh.primitives.size()&&pi<heroPrimVbo.size();++pi){if(!heroPrimVbo[pi]||(pi<heroSkinVbo.size()&&heroSkinVbo[pi]))continue;const auto& p=mesh.primitives[pi];size_t n=p.positions.size()/3;if(p.joints.size()!=n*4||p.weights.size()!=n*4)continue;bool hasUv=p.uv.size()==n*2,hasN=p.normals.size()==p.positions.size();
      heroScratch.resize(n*8);float* o=heroScratch.data();
      for(size_t k=0;k<n;++k,o+=8){float px=p.positions[k*3],py=p.positions[k*3+1],pz=p.positions[k*3+2],nx0=hasN?p.normals[k*3]:0,ny0=hasN?p.normals[k*3+1]:0,nz0=hasN?p.normals[k*3+2]:1;float x=0,y=0,z=0,nx=0,ny=0,nz=0;
       for(int j=0;j<4;++j){float w=p.weights[k*4+j];if(w<=0)continue;const auto& m=heroDraw[p.joints[k*4+j]];x+=w*(m[0]*px+m[1]*py+m[2]*pz+m[3]);y+=w*(m[4]*px+m[5]*py+m[6]*pz+m[7]);z+=w*(m[8]*px+m[9]*py+m[10]*pz+m[11]);nx+=w*(m[0]*nx0+m[1]*ny0+m[2]*nz0);ny+=w*(m[4]*nx0+m[5]*ny0+m[6]*nz0);nz+=w*(m[8]*nx0+m[9]*ny0+m[10]*nz0);}
       float len=std::sqrt(nx*nx+ny*ny+nz*nz);float light=len>0?float(.5+.5*std::min(1.0,std::abs((nx*.4-ny*.6+nz*.7)/(len*std::sqrt(1.01))))):.8f;
       o[0]=x;o[1]=y;o[2]=z;o[3]=o[4]=o[5]=light;if(sceneLit){float wx=hm[0]*nx+hm[4]*ny+hm[8]*nz,wy=hm[1]*nx+hm[5]*ny+hm[9]*nz,wz=hm[2]*nx+hm[6]*ny+hm[10]*nz,wl=std::sqrt(wx*wx+wy*wy+wz*wz);if(wl>0){o[3]=wx/wl;o[4]=wy/wl;o[5]=wz/wl;}else{o[3]=o[4]=0;o[5]=1;}}o[6]=hasUv?p.uv[k*2]:0;o[7]=hasUv?p.uv[k*2+1]:0;}
      glBindBuffer(GL_ARRAY_BUFFER,heroPrimVbo[pi]);glBufferSubData(GL_ARRAY_BUFFER,0,GLsizeiptr(heroScratch.size()*4),heroScratch.data());}}
    bool gpuHero=heroVisible&&skinProgram&&heroClip>=0&&!heroSkin.empty()&&int(heroSkin.size())<=skinMaxBones&&!heroSkinVbo.empty()&&std::any_of(heroSkinVbo.begin(),heroSkinVbo.end(),[](GLuint v){return v!=0;});
    if(gpuHero){auto model=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);auto mvp=multiply(vp,model);glUseProgram(skinProgram);glUniformMatrix4fv(skinM,1,GL_FALSE,mvp.data());glUniformMatrix4fv(skinMdl,1,GL_FALSE,model.data());
     heroBoneRows.assign(heroDraw.begin()->data(),heroDraw.begin()->data()+heroDraw.size()*12);glUniform4fv(skinBones,GLsizei(heroSkin.size()*3),heroBoneRows.data());
     {bool on=batchCamera&&fogEnd>fogStart;glUniform2f(skinFog,on?fogStart:1e30f,on?1.f/(fogEnd-fogStart):0.f);glUniform3f(skinSky,sky[0],sky[1],sky[2]);glUniform1f(skinOpacity,1);glUniform1f(skinL[0],wl?1.f:0.f);if(wl){glUniform3f(skinL[1],ws.sunDir[0],ws.sunDir[1],ws.sunDir[2]);const float ht=heroTint; /* step 306 */glUniform3f(skinL[2],ws.diffuse[0],ws.diffuse[1]*ht,ws.diffuse[2]*ht);glUniform3f(skinL[3],ws.ambient[0],ws.ambient[1]*ht,ws.ambient[2]*ht);glUniform3f(skinL[4],ws.backlight[0],ws.backlight[1]*ht,ws.backlight[2]*ht);}}
     for(GLuint k=0;k<5;++k)glEnableVertexAttribArray(k);float scut=-2;
     for(const auto& b:heroGpu){size_t pi=size_t(std::find(heroPrimVbo.begin(),heroPrimVbo.end(),b.vertex)-heroPrimVbo.begin());if(pi>=heroSkinVbo.size()||!heroSkinVbo[pi])continue;
      glBindBuffer(GL_ARRAY_BUFFER,heroSkinVbo[pi]);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,b.index);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
      if(b.texture!=bound){glBindTexture(GL_TEXTURE_2D,b.texture);bound=b.texture;}float want=b.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}glDrawElements(GL_TRIANGLES,b.count,GL_UNSIGNED_SHORT,nullptr);triangles+=b.count/3;++calls;}
     if(const long hwk=heroBowOut?heroBowKind:heroWeaponKind;heroWeaponShown&&hwk>=0&&size_t(hwk)<actorKinds.size()){const auto& W=actorKinds[size_t(hwk)];const auto& hmesh=batch->assets[size_t(heroAsset)];
      for(size_t bi=0;bi<hmesh.bones.size()&&bi<heroSkin.size();++bi)if(hmesh.bones[bi].name==W.rigidBone){auto hand=slopport::affineMul(slopport::affineMul(heroSkin[bi],slopport::affineInverse(hmesh.bones[bi].ibm)),W.rigidOffset);glUniform4fv(skinBones,3,hand.data());
       if(hwk==heroBowKind){ /* step 298: limbs and string follow the bow bones that the hero clips carry (top_elbow, central_03 ...) */const auto& bm=batch->assets[W.asset];auto& K=actorKinds[size_t(hwk)];if(K.bindLocal.size()!=bm.bones.size())K.bindLocal=slopport::bindLocals(bm);if(heroBowBind.size()!=heroAnims.size()){heroBowBind.clear();for(const auto& a:heroAnims)heroBowBind.push_back(slopport::bindAnimation(bm,a));}
        size_t grip=bm.bones.size(),nock=grip,elbow=grip;for(size_t i=0;i<bm.bones.size();++i){if(bm.bones[i].name=="central_01")grip=i;if(bm.bones[i].name=="central_03")nock=i;if(bm.bones[i].name=="top_elbow")elbow=i;}
        if(grip<bm.bones.size()&&nock<bm.bones.size()&&elbow<bm.bones.size()&&int(bm.bones.size())<=skinMaxBones){auto has=[&](int c){return c>=0&&size_t(c)<heroAnims.size()&&heroBowBind[size_t(c)].trackOf[elbow]>=0;};bool a=has(heroClip),f=heroFade>0&&has(heroFrom),b=has(heroBase);
         slopport::skinMatrices(bm,K.bindLocal,a?&heroAnims[size_t(heroClip)]:nullptr,a?&heroBowBind[size_t(heroClip)]:nullptr,heroTime,heroBowSkin,f?&heroAnims[size_t(heroFrom)]:nullptr,f?&heroBowBind[size_t(heroFrom)]:nullptr,heroFromTime,f?heroFade:0.f,nullptr,b?&heroAnims[size_t(heroBase)]:nullptr,b?&heroBowBind[size_t(heroBase)]:nullptr,heroBaseTime);
         auto bindG=slopport::affineInverse(bm.bones[grip].ibm),nowG=slopport::affineMul(heroBowSkin[grip],bindG),fix=slopport::affineMul(hand,slopport::affineMul(bindG,slopport::affineInverse(nowG)));for(auto& q:heroBowSkin)q=slopport::affineMul(fix,q);
         auto gG=slopport::affineMul(heroBowSkin[grip],bindG),gN=slopport::affineMul(heroBowSkin[nock],slopport::affineInverse(bm.bones[nock].ibm));
         if(heroArrow&&projectileKind>=0&&size_t(projectileKind)<actorKinds.size()){float d[3]={gG[3]-gN[3],gG[7]-gN[7],gG[11]-gN[11]};float L=std::sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);if(L>1.f){for(float& c:d)c/=L;float ux=0,uy=0,uz=1;if(std::abs(d[2])>0.9f){ux=1;uz=0;}float s[3]={d[1]*uz-d[2]*uy,d[2]*ux-d[0]*uz,d[0]*uy-d[1]*ux};float sl=std::sqrt(s[0]*s[0]+s[1]*s[1]+s[2]*s[2]);for(float& c:s)c/=sl;float u[3]={s[1]*d[2]-s[2]*d[1],s[2]*d[0]-s[0]*d[2],s[0]*d[1]-s[1]*d[0]};const float t=66.f; /* nock of MESH_ARROW_SINGLE (tail at +68.7 on Y, head at -60.7) */
           slopport::Affine m{-s[0],-d[0],u[0],gN[3]+d[0]*t,-s[1],-d[1],u[1],gN[7]+d[1]*t,-s[2],-d[2],u[2],gN[11]+d[2]*t};glUniform4fv(skinBones,3,m.data());
           for(const auto& part:actorKinds[size_t(projectileKind)].parts){glBindBuffer(GL_ARRAY_BUFFER,part.vb);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,part.ib);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
            if(part.texture!=bound){glBindTexture(GL_TEXTURE_2D,part.texture);bound=part.texture;}float want=part.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}glDrawElements(GL_TRIANGLES,part.count,GL_UNSIGNED_SHORT,nullptr);triangles+=part.count/3;++calls;}}}
         glUniform4fv(skinBones,GLsizei(heroBowSkin.size()*3),heroBowSkin.front().data());}
        else heroBowSkin.assign(bm.bones.size(),hand),glUniform4fv(skinBones,GLsizei(std::min(heroBowSkin.size(),size_t(skinMaxBones))*3),heroBowSkin.front().data());}
       for(const auto& part:W.parts){glBindBuffer(GL_ARRAY_BUFFER,part.vb);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,part.ib);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
        if(part.texture!=bound){glBindTexture(GL_TEXTURE_2D,part.texture);bound=part.texture;}float want=part.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}glDrawElements(GL_TRIANGLES,part.count,GL_UNSIGNED_SHORT,nullptr);triangles+=part.count/3;++calls;}break;}} /* step 272: hero weapon in the right hand */
     if(wl&&heroTint<1.f){glUniform3f(skinL[2],ws.diffuse[0],ws.diffuse[1],ws.diffuse[2]);glUniform3f(skinL[3],ws.ambient[0],ws.ambient[1],ws.ambient[2]);glUniform3f(skinL[4],ws.backlight[0],ws.backlight[1],ws.backlight[2]);} /* step 316: heads and arrows do not take the red of berserk */
     if(headKind>=0&&size_t(headKind)<actorKinds.size()&&!flyingHeads.empty()){const auto& W=actorKinds[size_t(headKind)];const auto& hb=batch->assets[W.asset];std::array<float,16> ident{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};glUniformMatrix4fv(skinM,1,GL_FALSE,vp.data());glUniformMatrix4fv(skinMdl,1,GL_FALSE,ident.data());
      for(const auto& f:flyingHeads){slopport::Affine m{};for(size_t k=0;k<12;++k)m[k]=f[k]*(k%4==3?1.f:0.01f);for(size_t k=0;k<3;++k)for(size_t c=0;c<3;++c)m[k*4+3]-=m[k*4+c]*(hb.minimum[c]+hb.maximum[c])*0.5f;glUniform4fv(skinBones,3,m.data());
       for(const auto& part:W.parts){glBindBuffer(GL_ARRAY_BUFFER,part.vb);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,part.ib);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
        if(part.texture!=bound){glBindTexture(GL_TEXTURE_2D,part.texture);bound=part.texture;}float want=part.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}glDrawElements(GL_TRIANGLES,part.count,GL_UNSIGNED_SHORT,nullptr);triangles+=part.count/3;++calls;}}} /* step 316 */
     if(projectileKind>=0&&size_t(projectileKind)<actorKinds.size()&&!projectiles.empty()){const auto& W=actorKinds[size_t(projectileKind)];float tnow=Scene::clock();std::array<float,16> ident{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};glUniformMatrix4fv(skinM,1,GL_FALSE,vp.data());glUniformMatrix4fv(skinMdl,1,GL_FALSE,ident.data());
      for(const auto& pr:projectiles){float u=(tnow-pr.start)/pr.dur;if(u<0||u>1)continue;float d[3]={pr.to[0]-pr.from[0],pr.to[1]-pr.from[1],pr.to[2]-pr.from[2]};float L=std::sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);if(L<1e-3f)continue;for(float& c:d)c/=L;float sx=-d[1],sy=d[0];float sl=std::sqrt(sx*sx+sy*sy);if(sl<1e-3f){sx=1;sy=0;sl=1;}sx/=sl;sy/=sl;float up[3]={d[1]*0-0*sy,0*sx-d[0]*0,d[0]*sy-d[1]*sx};
       const float k=0.01f;/* step 295: the arrow head is at -Y of MESH_ARROW_SINGLE, so X and Y are negated (it flew feathers first) */slopport::Affine m{-sx*k,-d[0]*k,up[0]*k,pr.from[0]+(pr.to[0]-pr.from[0])*u, -sy*k,-d[1]*k,up[1]*k,pr.from[1]+(pr.to[1]-pr.from[1])*u, 0,-d[2]*k,up[2]*k,pr.from[2]+(pr.to[2]-pr.from[2])*u};glUniform4fv(skinBones,3,m.data());
       for(const auto& part:W.parts){glBindBuffer(GL_ARRAY_BUFFER,part.vb);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,part.ib);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
        if(part.texture!=bound){glBindTexture(GL_TEXTURE_2D,part.texture);bound=part.texture;}float want=part.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}glDrawElements(GL_TRIANGLES,part.count,GL_UNSIGNED_SHORT,nullptr);triangles+=part.count/3;++calls;}}
      projectiles.erase(std::remove_if(projectiles.begin(),projectiles.end(),[&](const Projectile& q){return tnow-q.start>q.dur;}),projectiles.end());} /* step 278: projectiles fly from->to, mesh Y axis along the flight, scale 0.01 (mesh units cm) */
     glDisableVertexAttribArray(3);glDisableVertexAttribArray(4);glUseProgram(materialProgram);glUniform1f(alphaTest,cut);}
    if(heroVisible&&!heroGpu.empty()){auto model=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);auto mvp=multiply(vp,model);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,mvp.data());
     for(const auto& b:heroGpu){if(gpuHero){size_t pi=size_t(std::find(heroPrimVbo.begin(),heroPrimVbo.end(),b.vertex)-heroPrimVbo.begin());if(pi<heroSkinVbo.size()&&heroSkinVbo[pi])continue;}if(b.texture!=bound){glBindTexture(GL_TEXTURE_2D,b.texture);bound=b.texture;}float want=b.cutout?(a2cSamples>0?1127.f:127.f):-1.f;if(want!=cut){glUniform1f(alphaTest,want);cut=want;if(a2cSamples>0){if(want>=1000.f)glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);else glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);}}slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}
     glUniformMatrix4fv(materialMatrix,1,GL_FALSE,vp.data());}
    if(!debris.empty()&&!debrisGpu.empty()){float now=clock();glDisable(GL_CULL_FACE);
     debris.erase(std::remove_if(debris.begin(),debris.end(),[&](const Debris& d){return now-d.start>d.life;}),debris.end());
     for(const auto& d:debris){if(d.kind>=debrisGpu.size())continue;float t=now-d.start,dz=d.p[2]-d.ground,land=(d.v[2]+std::sqrt(d.v[2]*d.v[2]+19.6f*std::max(0.f,dz)))/9.8f,tm=std::min(t,land);
      float px=d.p[0]+d.v[0]*tm,py=d.p[1]+d.v[1]*tm,pz=std::max(d.ground,d.p[2]+d.v[2]*tm-4.9f*tm*tm);float sc=d.scale*std::min(1.f,(d.life-t)/0.5f);if(sc<=0.01f)continue;
      float ang=d.spin*tm,c=std::cos(ang),sn=std::sin(ang),C=1-c,x=d.ax[0],y=d.ax[1],z=d.ax[2];
      Mat4 m{};m[0]=(c+x*x*C)*sc;m[1]=(y*x*C+z*sn)*sc;m[2]=(z*x*C-y*sn)*sc;m[4]=(x*y*C-z*sn)*sc;m[5]=(c+y*y*C)*sc;m[6]=(z*y*C+x*sn)*sc;m[8]=(x*z*C+y*sn)*sc;m[9]=(y*z*C-x*sn)*sc;m[10]=(c+z*z*C)*sc;m[12]=px;m[13]=py;m[14]=pz+0.03f;m[15]=1;
      auto mvp=multiply(vp,m);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,mvp.data());
      for(const auto& b:debrisGpu[d.kind]){if(b.texture!=bound){glBindTexture(GL_TEXTURE_2D,b.texture);bound=b.texture;}float want=b.cutout?(a2cSamples>0?1127.f:127.f):-1.f;if(want!=cut){glUniform1f(alphaTest,want);cut=want;if(a2cSamples>0){if(want>=1000.f)glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);else glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);}}slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}}
     glUniformMatrix4fv(materialMatrix,1,GL_FALSE,vp.data());}
    if(skinProgram&&!actorSpawns.empty()){float now=clock();
     glUseProgram(skinProgram);{bool on=batchCamera&&fogEnd>fogStart;glUniform2f(skinFog,on?fogStart:1e30f,on?1.f/(fogEnd-fogStart):0.f);glUniform3f(skinSky,sky[0],sky[1],sky[2]);glUniform1f(skinOpacity,1);glUniform1f(skinL[0],wl?1.f:0.f);if(wl){glUniform3f(skinL[1],ws.sunDir[0],ws.sunDir[1],ws.sunDir[2]);glUniform3f(skinL[2],ws.diffuse[0],ws.diffuse[1],ws.diffuse[2]);glUniform3f(skinL[3],ws.ambient[0],ws.ambient[1],ws.ambient[2]);glUniform3f(skinL[4],ws.backlight[0],ws.backlight[1],ws.backlight[2]);}}
     for(GLuint k=0;k<5;++k)glEnableVertexAttribArray(k);float scut=-2;float tintSet=1.f;float far2=batchCamera&&fogEnd>0?std::min(fogEnd,45.f)*std::min(fogEnd,45.f):1e12f; /* NPCs beyond 45 m not drawn */
     bool ghost=false;for(const auto& sp:actorSpawns){if(sp.kind>=actorKinds.size()||sp.hidden||!sp.drawable||sp.limbo||!sp.sectionActive)continue;float dx=sp.model[12]-cameraEye[0],dy=sp.model[13]-cameraEye[1];if(batchCamera&&dx*dx+dy*dy>far2)continue;
      {const auto& ck=actorKinds[sp.kind];const bool high=ck.asset<batch->assets.size()&&batch->assets[ck.asset].bones.size()>80; /* step 322: nymphs hover 3 m up */float px=sp.model[12],py=sp.model[13],pz=sp.model[14]+(high?2.f:0.9f);float cx=vp[0]*px+vp[4]*py+vp[8]*pz+vp[12],cy=vp[1]*px+vp[5]*py+vp[9]*pz+vp[13],cw=vp[3]*px+vp[7]*py+vp[11]*pz+vp[15];const float rad=high?2.9f:1.2f;float m=cw+rad; /* Claude 2026-11-29: frustum test, ~1.2 m radius */
       if(cw<-rad||cx>m||cx<-m||cy>m||cy<-m){++culled;continue;}}
      /* Claude 2026-11-30: base body (LOD1 beyond 12 m) unless hidden by clothing, then clothing parts (LOD0) with the same pose */
      if(wl){float tint=1.f;if(!actorTint.empty()){auto t=actorTint.find(size_t(&sp-actorSpawns.data()));if(t!=actorTint.end())tint=t->second;}if(tint!=tintSet){tintSet=tint;glUniform3f(skinL[2],ws.diffuse[0]*tint,ws.diffuse[1]*tint,ws.diffuse[2]*tint);glUniform3f(skinL[3],ws.ambient[0]*tint,ws.ambient[1]*tint,ws.ambient[2]*tint);glUniform3f(skinL[4],ws.backlight[0]*tint,ws.backlight[1]*tint,ws.backlight[2]*tint);}} /* step 300 */
      {float al=1.f;if(!actorAlpha.empty()){auto t=actorAlpha.find(size_t(&sp-actorSpawns.data()));if(t!=actorAlpha.end())al=t->second;}if(al<1.f){glUniform1f(skinOpacity,al);if(!ghost){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);ghost=true;}}else if(ghost){glUniform1f(skinOpacity,1);glDisable(GL_BLEND);ghost=false;}} /* step 310: see-through creatures; runtime ones are drawn last */
      size_t todo[16];size_t nk=0;size_t computeOnly=size_t(-1);if(sp.hideBase){bool rig=false;for(size_t e:sp.extraKinds)if(e<actorKinds.size()&&!actorKinds[e].rigidBone.empty())rig=true;if(rig){computeOnly=sp.kind;todo[nk++]=sp.kind;}} /* step 290: hidden base still poses the weapon bone */if(!sp.hideBase){size_t b=sp.kind;const auto& B=actorKinds[b];if(B.farKind>=0&&size_t(B.farKind)<actorKinds.size()&&dx*dx+dy*dy>144.f)b=size_t(B.farKind);todo[nk++]=b;}
      for(size_t e:sp.extraKinds)if(e<actorKinds.size()&&nk<16)todo[nk++]=e;
      std::stable_partition(todo,todo+nk,[&](size_t k){return actorKinds[k].rigidBone.empty();}); /* step 290: bodies before rigid weapons so the hand bone exists */std::string wantBone;for(size_t ti=0;ti<nk;++ti)if(!actorKinds[todo[ti]].rigidBone.empty())wantBone=actorKinds[todo[ti]].rigidBone;bool haveHand=false;slopport::Affine hand{};
      /* step 439: a see-through creature first fills only the depth, then draws its front surface; without it every inner and back polygon showed through as coloured blocks */
      float ghostAl=1.f;if(ghost){auto t=actorAlpha.find(size_t(&sp-actorSpawns.data()));if(t!=actorAlpha.end())ghostAl=t->second;}
      for(int zp=ghost&&ghostAl>0.01f?0:1;zp<2;++zp){if(ghost){glColorMask(zp>0,zp>0,zp>0,zp>0);glDepthFunc(zp?GL_LEQUAL:GL_LESS);}
      for(size_t ti=0;ti<nk;++ti){auto& K=actorKinds[todo[ti]];if(K.parts.empty())continue;
      const auto& mesh=batch->assets[K.asset];if(K.bindLocal.size()!=mesh.bones.size())K.bindLocal=slopport::bindLocals(mesh);float at=now+sp.phase;const slopport::Animation* useAnim=K.anim?&*K.anim:nullptr;const slopport::AnimBinding* useBind=K.anim?&K.binding:nullptr;
      if(sp.react>=0&&size_t(sp.react)<reacts.size()&&(sp.reactLoop||sp.reactHold||now-sp.reactStart<reacts[size_t(sp.react)].anim.duration)){auto& R=reacts[size_t(sp.react)];auto b=R.bind.find(K.asset);if(b==R.bind.end())b=R.bind.emplace(K.asset,slopport::bindAnimation(mesh,R.anim)).first;useAnim=&R.anim;useBind=&b->second;at=now-sp.reactStart;if(sp.reactHold&&at>R.anim.duration-0.001f)at=std::max(0.f,R.anim.duration-0.001f);}
      if(sp.door>=0)at=slopport::doorAnimationTime(sp,now); /* door: OPEN clip forward, backward to close */
      slopport::PoseMix mix;const slopport::PoseMix* mixp=nullptr; /* step 34: lipsync face poses for the speaking NPC */
      if(speech.spawn==long(&sp-actorSpawns.data())&&K.visemeSet>=0&&size_t(K.visemeSet)<visemeSets.size()){float e=now-speech.start;size_t f=size_t(std::max(0.f,e)*speech.lip.fps);
       if(f<speech.lip.frames.size()){const auto& set=visemeSets[size_t(K.visemeSet)];for(size_t v=0;v<speech.lip.visemes.size();++v){auto pa=set.find(speech.lip.visemes[v]);auto pb=K.visemeBind.find(speech.lip.visemes[v]);if(pa==set.end()||pb==K.visemeBind.end())continue;mix.anim.push_back(&pa->second);mix.binding.push_back(&pb->second);mix.weight.push_back(speech.lip.weight(e,v));}mix.mask=&K.faceMask;mixp=&mix;}}
      if(K.rigidBone.empty()){slopport::skinMatrices(mesh,K.bindLocal,useAnim,useBind,at,actorSkin,nullptr,nullptr,0,0,mixp);if(!wantBone.empty()&&!haveHand)for(size_t bi=0;bi<mesh.bones.size()&&bi<actorSkin.size();++bi)if(mesh.bones[bi].name==wantBone){hand=slopport::affineMul(actorSkin[bi],slopport::affineInverse(mesh.bones[bi].ibm));haveHand=true;break;}}
      else{if(!haveHand)continue;actorSkin.assign(1,slopport::affineMul(hand,K.rigidOffset));if(K.hasShot){const auto& A=actorSkin[0];float l[3];for(int r=0;r<3;++r)l[r]=A[r*4]*K.shotPos[0]+A[r*4+1]*K.shotPos[1]+A[r*4+2]*K.shotPos[2]+A[r*4+3];const auto& M=sp.model;std::array<float,3> w;for(int r=0;r<3;++r)w[r]=M[r]*l[0]+M[4+r]*l[1]+M[8+r]*l[2]+M[12+r];shotPoints[size_t(&sp-actorSpawns.data())]=w;}} /* step 269/270 */if(todo[ti]==computeOnly&&ti==0)continue;
      if(!headless.empty()&&K.rigidBone.empty()&&headless.count(size_t(&sp-actorSpawns.data()))){size_t hb=mesh.bones.size();for(size_t i=0;i<mesh.bones.size();++i)if(mesh.bones[i].name=="Bip01 Head")hb=i;if(hb<actorSkin.size()){auto g=slopport::affineMul(actorSkin[hb],slopport::affineInverse(mesh.bones[hb].ibm));for(size_t i=0;i<mesh.bones.size()&&i<actorSkin.size();++i){int p=int(i);while(p>=0&&size_t(p)!=hb)p=mesh.bones[size_t(p)].parent;if(p<0)continue;actorSkin[i]=slopport::Affine{0,0,0,g[3],0,0,0,g[7],0,0,0,g[11]};}}} /* step 316: everything that hangs on the head shrinks into the neck */
      actorRows.assign(actorSkin.front().data(),actorSkin.front().data()+actorSkin.size()*12);glUniform4fv(skinBones,GLsizei(std::min<size_t>(80,actorSkin.size())*3),actorRows.data());auto mvp=multiply(vp,sp.model);glUniformMatrix4fv(skinM,1,GL_FALSE,mvp.data());glUniformMatrix4fv(skinMdl,1,GL_FALSE,sp.model.data());
      for(const auto& part:K.parts){if(part.blend&&!zp)continue;if(!part.palette.empty()){actorRows.clear();for(uint16_t b:part.palette)if(b<actorSkin.size())actorRows.insert(actorRows.end(),actorSkin[b].data(),actorSkin[b].data()+12);else actorRows.insert(actorRows.end(),{1.f,0.f,0.f,0.f,0.f,1.f,0.f,0.f,0.f,0.f,1.f,0.f});glUniform4fv(skinBones,GLsizei(actorRows.size()/4),actorRows.data());} /* step 322 */glBindBuffer(GL_ARRAY_BUFFER,part.vb);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,part.ib);const GLsizei st=16*4;glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,st,nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,st,(void*)(3*4));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,st,(void*)(6*4));glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,st,(void*)(8*4));glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,st,(void*)(12*4));
       if(part.texture!=bound){glBindTexture(GL_TEXTURE_2D,part.texture);bound=part.texture;}float want=part.blend?-1.f:part.cutout?127.f:-1.f;if(want!=scut){glUniform1f(skinCut,want);scut=want;}
       if(part.blend){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);}
       glDrawElements(GL_TRIANGLES,part.count,GL_UNSIGNED_SHORT,nullptr);triangles+=part.count/3;++calls;if(part.blend){glDepthMask(GL_TRUE);if(!ghost)glDisable(GL_BLEND);}}}}if(ghost)glDepthFunc(GL_LESS);}
     if(ghost){glUniform1f(skinOpacity,1);glDisable(GL_BLEND);}glDisableVertexAttribArray(3);glDisableVertexAttribArray(4);glUseProgram(materialProgram);glUniform1f(alphaTest,cut);}
    if(!waterGroups.empty()){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);glUniform1f(alphaTest,-1);glUniform1f(drawOpacity,.7f);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,groundMvp.data());glBindTexture(GL_TEXTURE_2D,waterTexture);
     for(const auto& g:waterGroups){if(batchCulling&&!visible(g.sphere)){++culled;continue;}slopport::drawMaterialRange(g.gpu.vertex,g.gpu.index,0,6,true);triangles+=2;++calls;}
     glDepthMask(GL_TRUE);glDisable(GL_BLEND);glUniform1f(drawOpacity,1);}
    if(shieldKind>=0&&size_t(shieldKind)<shieldGpu.size()&&shieldOpacity>0&&heroVisible){ /* step 301: four shields round the hero; CHOSEN: scale, speed, additive energy planes */
     const float sc=0.24f;float c=std::cos(shieldTurn)*sc,sn=std::sin(shieldTurn)*sc;Mat4 m{};m[0]=c;m[1]=sn;m[4]=-sn;m[5]=c;m[10]=sc;m[12]=heroPos[0];m[13]=heroPos[1];m[14]=heroPos[2]+0.95f;m[15]=1;auto mvp=multiply(vp,m);
     glEnable(GL_BLEND);glDisable(GL_CULL_FACE);glDepthMask(GL_FALSE);glUniform1f(alphaTest,-1);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,mvp.data());
     for(int pass=0;pass<2;++pass){glBlendFunc(GL_SRC_ALPHA,pass?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);glUniform1f(drawOpacity,pass?shieldOpacity:shieldOpacity*0.75f);
      for(const auto& b:shieldGpu[size_t(shieldKind)]){if(b.cutout!=(pass==1))continue;glBindTexture(GL_TEXTURE_2D,b.texture);slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}}
     glDepthMask(GL_TRUE);glDisable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glUniform1f(drawOpacity,1);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,vp.data());}
    if(haloOpacity>0&&heroVisible&&shieldGpu.size()>4&&heroAsset>=0){ /* step 313: effect HALO_WEAK/HALO_STRONG = MESH_SWORD_BLAST_01; CHOSEN: size, height over the head, additive */
     const auto& mesh=batch->assets[size_t(heroAsset)];Vec3 at{heroPos[0],heroPos[1],heroPos[2]+1.75f};for(size_t i=0;i<mesh.bones.size()&&i<heroSkin.size();++i)if(mesh.bones[i].name=="Bip01 Head"){auto g=slopport::affineMul(heroSkin[i],slopport::affineInverse(mesh.bones[i].ibm));auto w=modelPlacement(heroPos,{0,0,1},{std::cos(heroYaw),std::sin(heroYaw),0},1,1);for(size_t q=0;q<3;++q)at[q]=w[q]*g[3]+w[4+q]*g[7]+w[8+q]*g[11]+w[12+q];break;}
     const auto& hm=batch->assets[size_t(shieldAssets[4])];float wide=std::max(hm.maximum[1]-hm.minimum[1],hm.maximum[2]-hm.minimum[2]),sc=0.36f/std::max(0.001f,wide),turn=clock()*0.8f,c=std::cos(turn)*sc,sn=std::sin(turn)*sc,ox=-(hm.maximum[1]+hm.minimum[1])/2,oy=-(hm.maximum[2]+hm.minimum[2])/2,oz=-(hm.maximum[0]+hm.minimum[0])/2; /* the mesh is flat in its YZ plane: lay it down */
     Mat4 m{};m[4]=c*100;m[5]=sn*100;m[8]=-sn*100;m[9]=c*100;m[2]=sc*100; /* shieldGpu keeps positions * 0.01 */m[12]=at[0]+c*ox-sn*oy;m[13]=at[1]+sn*ox+c*oy;m[14]=at[2]+0.34f+sc*oz;m[15]=1;auto mvp=multiply(vp,m);
     glEnable(GL_BLEND);glDisable(GL_CULL_FACE);glDepthMask(GL_FALSE);glUniform1f(alphaTest,-1);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,mvp.data());glBlendFunc(GL_SRC_ALPHA,GL_ONE);glUniform1f(drawOpacity,haloOpacity);
     for(const auto& b:shieldGpu[4]){glBindTexture(GL_TEXTURE_2D,b.texture);slopport::drawMaterialRange(b.vertex,b.index,0,b.count,true);triangles+=b.count/3;++calls;}
     glDepthMask(GL_TRUE);glDisable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glUniform1f(drawOpacity,1);glUniformMatrix4fv(materialMatrix,1,GL_FALSE,vp.data());}
    drawBolts(vp);glDisableVertexAttribArray(2);glUseProgram(program);bytes+=batchTextureBytes;}
   else if(placedObjectVisible)for(size_t ii=0;ii<batch->instances.size();++ii){const auto& instance=batch->instances[ii];if(batchCulling&&!visible(batchSpheres[ii])){++culled;continue;}auto mvp=multiply(vp,instance.model);glUniformMatrix4fv(matrix,1,GL_FALSE,mvp.data());for(const auto& b:batchBuffers.at(instance.asset)){slopport::drawMaterialRange(b.vertex,b.index,0,b.count,false);triangles+=b.count/3;++calls;}}
   if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Batch GL draw failed");++draws;auto state=simulation.snapshot();return {state[0],double(point[0]),double(contexts),double(draws),double(calls),double(triangles),double(bytes),state[6],9,double(culled),0};
  }
  if(staticMesh){
   auto& m=*staticMesh;float extent=std::max({m.maximum[0]-m.minimum[0],m.maximum[1]-m.minimum[1],m.maximum[2]-m.minimum[2]})*0.01f;if(extent<0.001f)throw std::runtime_error("Degenerate model bounds");
   Vec3 center{-(m.minimum[0]+m.maximum[0])*0.005f,-(m.minimum[1]+m.maximum[1])*0.005f,(m.minimum[2]+m.maximum[2])*0.005f};auto model=modelPlacement({0,0,0},{0,0,1},{0,1,0},1,1);
   if(placed){model=placedModel;Vec3 low{INFINITY,INFINITY,INFINITY},high{-INFINITY,-INFINITY,-INFINITY};for(unsigned mask=0;mask<8;++mask){auto point=apply(model,{mask&1?m.maximum[0]:m.minimum[0],mask&2?m.maximum[1]:m.minimum[1],mask&4?m.maximum[2]:m.minimum[2]});for(size_t i=0;i<3;++i){low[i]=std::min(low[i],point[i]);high[i]=std::max(high[i],point[i]);}}for(size_t i=0;i<3;++i)center[i]=(low[i]+high[i])*.5f;extent=std::max({high[0]-low[0],high[1]-low[1],high[2]-low[2]});if(extent<.001f)throw std::runtime_error("Degenerate placed bounds");}
   float side=reverseView?-1.0f:1.0f;auto view=lookAt({center[0]+side*extent*0.95f,center[1]-side*extent*1.2f,center[2]+extent*0.65f},center,{0,0,1});auto modelView=multiply(view,model);
   if(!orderReady||lastOrderView!=modelView){
    std::vector<slopport::TransparentSource> sources;for(const auto& pending:transparentBuffers)sources.push_back({&m.primitives[pending.primitive].positions,&pending.original,modelView});
    auto queue=slopport::transparentQueue(sources);meshDraws.clear();
    for(size_t i=0;i<meshBuffers.size();++i)if(!textured||!slopport::normalMaterialBlendRequired(m.materials[meshBuffers[i].material].transparent,m.materials[meshBuffers[i].material].alpha,drawAlpha))meshDraws.push_back({i,0,size_t(meshBuffers[i].count)});
    std::vector<size_t> mapped;for(size_t source=0;source<transparentBuffers.size();++source){const auto& pending=transparentBuffers[source];auto found=std::find_if(meshBuffers.begin(),meshBuffers.end(),[&](const ChunkGpu& gpu){return gpu.index==pending.index;});if(found==meshBuffers.end())throw std::runtime_error("Transparent buffer mapping missing");mapped.push_back(size_t(found-meshBuffers.begin()));glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,pending.index);const auto& ordered=queue.indices[source];glBufferSubData(GL_ELEMENT_ARRAY_BUFFER,0,GLsizeiptr(ordered.size()*sizeof(uint16_t)),ordered.data());}
    for(const auto& run:queue.runs)meshDraws.push_back({mapped[run.source],run.first,run.count});lastOrderView=modelView;orderReady=true;
   }
   auto projection=perspective(1.0471975512f,float(width)/height,0.01f,extent*20);uint64_t composedTriangles=0,composedBytes=0;
   if(placed&&terrain){Mat4 terrainModel{};terrainModel[0]=terrainModel[5]=terrainModel[10]=terrainModel[15]=1;for(size_t i=0;i<3;++i)terrainModel[12+i]=terrainOrigin[i];auto terrainMvp=multiply(projection,multiply(view,terrainModel));glUseProgram(program);glUniformMatrix4fv(matrix,1,GL_FALSE,terrainMvp.data());for(const auto& b:terrainBuffers){slopport::drawMaterialRange(b.vertex,b.index,0,b.count,false,false);composedTriangles+=uint64_t(b.count)/3;composedBytes+=b.bytes;}}
   auto mvp=multiply(projection,modelView);glUseProgram(textured?materialProgram:program);glUniformMatrix4fv(textured?materialMatrix:matrix,1,GL_FALSE,mvp.data());uint64_t triangles=composedTriangles,bytes=composedBytes;
   for(const auto& gpu:meshBuffers)bytes+=gpu.bytes;
   for(const auto& draw:meshDraws){if(!drawAlpha||(placed&&!placedObjectVisible))break;auto b=meshBuffers[draw.buffer];
    bool reflection=textured&&m.materials[b.material].maps[3];if(textured){glUseProgram(reflection?environmentProgram:materialProgram);glUniformMatrix4fv(reflection?environmentMatrix:materialMatrix,1,GL_FALSE,mvp.data());}
    if(textured){const auto& material=m.materials[b.material];slopport::normalMaterialBlend(slopport::normalMaterialBlendRequired(material.transparent,material.alpha,drawAlpha));auto texture=textureNames.find(material.maps[1]);if(texture==textureNames.end())throw std::runtime_error("GPU material texture missing");glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,texture->second);if(reflection){if(!lighting||lightingColumn>=lighting->image.width)throw std::runtime_error("Reflection lighting unavailable");auto reflect=textureNames.find(material.maps[3]);if(reflect==textureNames.end())throw std::runtime_error("Reflection texture missing");glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,reflect->second);glActiveTexture(GL_TEXTURE0);auto axes=slopport::sphereCoordinatesFromColumnMajor(model,view);glUniform4fv(glGetUniformLocation(environmentProgram,"sphereX"),1,axes.data());glUniform4fv(glGetUniformLocation(environmentProgram,"sphereY"),1,axes.data()+4);size_t offset=(size_t(lighting->policy.rows[3])*lighting->image.width+lightingColumn)*4;float factor[4];for(size_t i=0;i<4;++i)factor[i]=float((double(lighting->image.rgba[offset+i])+0.5)/255.0);glUniform4fv(glGetUniformLocation(environmentProgram,"inputFactor"),1,factor);glUniform4f(glGetUniformLocation(environmentProgram,"outputFactor"),.5,.5,.5,float(drawAlpha)/255);glUniform1f(glGetUniformLocation(environmentProgram,"cutout"),material.alpha?float(slopport::materialAlphaReference(enginePolicy.primitiveAlphaRef,drawAlpha)):-1);}else{glUniform1f(drawOpacity,float(drawAlpha)/255.0f);glUniform1f(alphaTest,material.alpha?float(slopport::materialAlphaReference(enginePolicy.primitiveAlphaRef,drawAlpha)):-1.0f);}if(material.twoSided)glDisable(GL_CULL_FACE);else {glEnable(GL_CULL_FACE);glCullFace(GL_BACK);}}
    slopport::drawMaterialRange(b.vertex,b.index,draw.first,GLsizei(draw.count),textured,reflectionMesh());triangles+=draw.count/3;}
   glDisableVertexAttribArray(2);glDisableVertexAttribArray(3);glDisable(GL_CULL_FACE);slopport::normalMaterialBlend(false);
   if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Static mesh GL draw failed");++draws;auto s=simulation.snapshot();return {s[0],double(point[0]),double(contexts),double(draws),double(((drawAlpha&&(!placed||placedObjectVisible))?meshDraws.size():0)+(placed&&terrain?terrainBuffers.size():0)),double(triangles),double(bytes),s[6],placed?(terrain?8.0:7.0):textured?(reflectionMesh()?6.0:std::any_of(m.materials.begin(),m.materials.end(),[](const auto& material){return material.transparent&&material.alpha&&!material.degenerate;})?5.0:std::any_of(m.materials.begin(),m.materials.end(),[](const auto& material){return material.transparent&&!material.degenerate;})?4.0:3.0):2.0,double(materialImages.size()),double(materialBytes())};
  }
  if(terrain){
   float extent=float(std::max(terrain->width,terrain->height));if(extent<1)throw std::runtime_error("Empty terrain cannot be rendered");
   Vec3 center{terrain->width*0.5f,terrain->height*0.5f,(terrain->minZ+terrain->maxZ)*0.5f};
   auto terrainVp=multiply(perspective(1.0471975512f,float(width)/height,0.5f,extent*10),lookAt({center[0]+extent*0.8f,center[1]-extent*0.95f,center[2]+extent*0.85f},center,{0,0,1}));
   glUniformMatrix4fv(matrix,1,GL_FALSE,terrainVp.data());uint64_t triangles=0,bytes=0;
   for(auto b:terrainBuffers){glBindBuffer(GL_ARRAY_BUFFER,b.vertex);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,b.index);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),reinterpret_cast<void*>(3*sizeof(float)));glDrawElements(GL_TRIANGLES,b.count,GL_UNSIGNED_SHORT,nullptr);triangles+=uint64_t(b.count)/3;bytes+=b.bytes;}
   if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Terrain GL draw failed");++draws;auto s=simulation.snapshot();return {s[0],double(point[0]),double(contexts),double(draws),double(terrainBuffers.size()),double(triangles),double(bytes),s[6],1,0,0};
  }
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),reinterpret_cast<void*>(3*sizeof(float)));
  auto ground=multiply(vp,modelPlacement({0,0,0},{0,0,1},{0,1,0},1,1));
  glUniformMatrix4fv(matrix,1,GL_FALSE,ground.data());glDrawArrays(GL_TRIANGLES,0,6);
  auto cube=multiply(vp,modelPlacement({std::fmod(point[0]*0.2f,4.0f)-2,0,0},{0,0,1},{0,1,0},1,1));
  glUniformMatrix4fv(matrix,1,GL_FALSE,cube.data());glDrawArrays(GL_TRIANGLES,6,36);
  if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Scene GL draw failed");++draws;
  auto s=simulation.snapshot();return {s[0],double(point[0]),double(contexts),double(draws),2,14,1008,s[6],0,0,0};
 }
};
Scene& scene(jlong handle){if(!handle)throw std::runtime_error("Scene closed");return *reinterpret_cast<Scene*>(static_cast<intptr_t>(handle));}
void fail(JNIEnv* env,const std::exception& e){auto type=env->FindClass("java/lang/IllegalStateException");if(type){env->ThrowNew(type,e.what());env->DeleteLocalRef(type);}}
}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeScene_create(JNIEnv* env,jclass){try{return reinterpret_cast<intptr_t>(new Scene());}catch(const std::exception& e){fail(env,e);return 0;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_surface(JNIEnv* env,jclass,jlong handle){try{scene(handle).surface();}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_reset(JNIEnv* env,jclass,jlong handle){try{scene(handle).simulation.resetClock();}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jdoubleArray JNICALL Java_org_slopport_fable_NativeScene_draw(JNIEnv* env,jclass,jlong handle,jlong time,jboolean animated){
 try{if(time<0)throw std::runtime_error("Negative scene time");auto s=scene(handle).draw(uint64_t(time),animated);auto out=env->NewDoubleArray(s.size());if(out)env->SetDoubleArrayRegion(out,0,s.size(),s.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_destroy(JNIEnv*,jclass,jlong handle){delete reinterpret_cast<Scene*>(static_cast<intptr_t>(handle));}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_loadTerrain(JNIEnv* env,jclass,jlong handle,jbyteArray source){
 try{if(!source)throw std::runtime_error("Missing terrain source");jsize size=env->GetArrayLength(source);if(size<47||size>8*1024*1024)throw std::runtime_error("Terrain source exceeds limit");std::vector<uint8_t> bytes(size);env->GetByteArrayRegion(source,0,size,reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return;
  auto loaded=std::make_unique<slopport::Terrain>(slopport::readTerrain(bytes));auto& s=scene(handle);s.brokenBarrelUids.clear();s.batch.reset();s.batchDirty=true;s.placed=false;s.terrain=std::move(loaded);s.terrainDirty=true;s.staticMesh.reset();s.meshDirty=true;s.materialImages.clear();s.textured=false;
 }catch(const std::exception& e){fail(env,e);}
}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_loadMesh(JNIEnv* env,jclass,jlong handle,jint fd,jstring name){
 try{if(!name||env->GetStringUTFLength(name)>4096)throw std::runtime_error("Invalid scene mesh name");const char* raw=env->GetStringUTFChars(name,nullptr);if(!raw)return;std::string query(raw);env->ReleaseStringUTFChars(name,raw);int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid mesh descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open mesh descriptor");}std::unique_ptr<FILE,decltype(&fclose)> owned(file,fclose);slopport::Input input(file);auto loaded=std::make_unique<slopport::StaticMesh>(slopport::loadStaticMesh(input,query));auto& s=scene(handle);s.brokenBarrelUids.clear();s.batch.reset();s.batchDirty=true;s.placed=false;s.staticMesh=std::move(loaded);s.meshDirty=true;s.terrain.reset();s.terrainDirty=true;s.materialImages.clear();s.textured=false;
 }catch(const std::exception& e){fail(env,e);}
}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_loadMaterials(JNIEnv* env,jclass,jlong handle,jint fd){
 try{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid texture descriptor");FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open texture descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(raw,fclose);auto& s=scene(handle);if(!s.staticMesh)throw std::runtime_error("Load mesh before its materials");if(!s.policyReady)throw std::runtime_error("Load ENGINE policy before materials");slopport::Input input(raw);auto images=slopport::loadMaterialImages(input,*s.staticMesh);if(!s.lighting&&std::any_of(s.staticMesh->materials.begin(),s.staticMesh->materials.end(),[](const auto& m){return !m.degenerate&&m.maps[3];}))throw std::runtime_error("Load scene lighting before reflective materials");s.materialImages=std::move(images);s.textured=true;s.meshDirty=true;
 }catch(const std::exception& e){fail(env,e);}
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeScene_materialPixels(JNIEnv* env,jclass,jlong handle,jint id){
 try{auto& s=scene(handle);auto item=s.materialImages.find(uint32_t(id));if(item==s.materialImages.end())throw std::runtime_error("Material image not loaded");const auto& bytes=item->second.rgba;auto out=env->NewByteArray(bytes.size());if(out)env->SetByteArrayRegion(out,0,bytes.size(),reinterpret_cast<const jbyte*>(bytes.data()));return out;}catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_probeMaterialShader(JNIEnv* env,jclass,jlong handle){
 try{auto& s=scene(handle);auto pixels=slopport::probeMaterialShader(s.materialProgram,s.materialMatrix,s.alphaTest,s.drawOpacity);auto out=env->NewIntArray(pixels.size());if(out)env->SetIntArrayRegion(out,0,pixels.size(),pixels.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}
}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_reverseCamera(JNIEnv* env,jclass,jlong handle,jboolean reverse){try{scene(handle).reverseView=reverse;}catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_loadEnginePolicy(JNIEnv* env,jclass,jlong handle,jint namesFd,jint gameFd){
 try{auto open=[](jint fd){int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid definition descriptor");FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open definition descriptor");}return std::unique_ptr<FILE,decltype(&fclose)>(raw,fclose);};auto names=open(namesFd),game=open(gameFd);slopport::Input namesInput(names.get()),gameInput(game.get());auto loaded=slopport::readEnginePolicy(namesInput,gameInput);auto& s=scene(handle);s.enginePolicy=loaded;s.policyReady=true;jint values[]={loaded.primitiveAlphaRef,loaded.localDetailAlphaRef};auto out=env->NewIntArray(2);if(out)env->SetIntArrayRegion(out,0,2,values);return out;}catch(const std::exception& e){fail(env,e);return nullptr;}
}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_enginePolicy(JNIEnv* env,jclass,jlong handle){try{auto& s=scene(handle);if(!s.policyReady)throw std::runtime_error("ENGINE policy not loaded");jint values[]={s.enginePolicy.primitiveAlphaRef,s.enginePolicy.localDetailAlphaRef};auto out=env->NewIntArray(2);if(out)env->SetIntArrayRegion(out,0,2,values);return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setDrawAlpha(JNIEnv* env,jclass,jlong handle,jint alpha){try{if(alpha<0||alpha>255)throw std::runtime_error("Draw alpha outside byte range");auto& s=scene(handle);if(!s.textured)throw std::runtime_error("Draw alpha requires textured mesh");if((s.drawAlpha==255)!=(alpha==255))s.meshDirty=true;s.drawAlpha=uint8_t(alpha);}catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeScene_probeMaterialGrid(JNIEnv* env,jclass,jlong handle){try{auto& s=scene(handle);auto pixels=slopport::probeMaterialGrid(s.materialProgram,s.materialMatrix,s.alphaTest,s.drawOpacity);auto out=env->NewByteArray(jsize(pixels.size()));if(out)env->SetByteArrayRegion(out,0,jsize(pixels.size()),reinterpret_cast<const jbyte*>(pixels.data()));return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_sphereCoordinates(JNIEnv* env,jclass,jfloatArray input){try{
 if(!input||env->GetArrayLength(input)!=32)throw std::runtime_error("Expected two sphere matrices");
 float matrices[32];env->GetFloatArrayRegion(input,0,32,matrices);if(env->ExceptionCheck())return nullptr;
 auto values=slopport::sphereCoordinates(matrices);auto out=env->NewFloatArray(8);if(out)env->SetFloatArrayRegion(out,0,8,values.data());return out;
}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_materialModes(JNIEnv* env,jclass,jintArray input){try{
 if(!input)throw std::runtime_error("Expected material feature/runtime pairs");
 jsize count=env->GetArrayLength(input);if(count<2||count>16384||count%2)throw std::runtime_error("Material pair count outside bounds");
 std::vector<jint> pairs(count),modes(count/2);env->GetIntArrayRegion(input,0,count,pairs.data());if(env->ExceptionCheck())return nullptr;
 for(jsize i=0;i<count/2;++i)modes[i]=jint(slopport::materialMode(uint32_t(pairs[i*2]),uint32_t(pairs[i*2+1])));
 auto out=env->NewIntArray(count/2);if(out)env->SetIntArrayRegion(out,0,count/2,modes.data());return out;
}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_loadLighting(JNIEnv* env,jclass,jlong handle,jint namesFd,jint gameFd,jstring filename,jbyteArray source){try{
 auto& s=scene(handle);if(!source||!filename)throw std::runtime_error("Missing scene lighting input");auto length=env->GetArrayLength(source);if(length<18||length>4*1024*1024)throw std::runtime_error("Scene lighting input size limit");
 const char* text=env->GetStringUTFChars(filename,nullptr);if(!text)return;std::string name(text);env->ReleaseStringUTFChars(filename,text);
 std::vector<uint8_t> tga(size_t(length),0);env->GetByteArrayRegion(source,0,length,reinterpret_cast<jbyte*>(tga.data()));if(env->ExceptionCheck())return;
 auto open=[](jint fd){int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid lighting definition descriptor");FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open lighting definition descriptor");}return std::unique_ptr<FILE,decltype(&fclose)>(raw,fclose);};auto names=open(namesFd),game=open(gameFd);slopport::Input n(names.get()),g(game.get());auto loaded=std::make_unique<slopport::SceneLighting>(slopport::loadSceneLighting(n,g,name,tga));if(s.lightingColumn>=loaded->image.width)throw std::runtime_error("Lighting column outside new table");s.lighting=std::move(loaded);
}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_lightingState(JNIEnv* env,jclass,jlong handle){try{auto& s=scene(handle);if(!s.lighting)throw std::runtime_error("Scene lighting not loaded");auto& l=*s.lighting;jint values[]={jint(l.image.width),jint(l.image.height),jint(l.policy.rows[0]),jint(l.policy.rows[1]),jint(l.policy.rows[2]),jint(l.policy.rows[3])};auto out=env->NewIntArray(6);if(out)env->SetIntArrayRegion(out,0,6,values);return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_lightingRow(JNIEnv* env,jclass,jlong handle,jint kind){try{auto& s=scene(handle);if(!s.lighting||kind<0)throw std::runtime_error("Scene lighting unavailable or invalid kind");auto values=s.lighting->row(uint32_t(kind));auto out=env->NewFloatArray(values.size());if(out)env->SetFloatArrayRegion(out,0,values.size(),values.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_probeEnvironmentShader(JNIEnv* env,jclass,jlong handle){try{scene(handle);auto values=slopport::probeEnvironmentShader();auto out=env->NewIntArray(values.size());if(out)env->SetIntArrayRegion(out,0,values.size(),values.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_probeBumpShader(JNIEnv* env,jclass,jlong handle){try{scene(handle);auto values=slopport::probeBumpShader();auto out=env->NewIntArray(values.size());if(out)env->SetIntArrayRegion(out,0,values.size(),values.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setLightingColumn(JNIEnv* env,jclass,jlong handle,jint column){try{auto& s=scene(handle);if(!s.lighting||column<0||uint32_t(column)>=s.lighting->image.width)throw std::runtime_error("Lighting column outside table");s.lightingColumn=uint32_t(column);}catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_sphereCoordinatesColumnMajor(JNIEnv* env,jclass,jfloatArray input){try{if(!input||env->GetArrayLength(input)!=32)throw std::runtime_error("Expected two column-major matrices");std::array<float,16> world{},view{};env->GetFloatArrayRegion(input,0,16,world.data());env->GetFloatArrayRegion(input,16,16,view.data());if(env->ExceptionCheck())return nullptr;auto values=slopport::sphereCoordinatesFromColumnMajor(world,view);auto out=env->NewFloatArray(8);if(out)env->SetFloatArrayRegion(out,0,8,values.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

static jstring loadPlacedScene(JNIEnv* env,jlong handle,jint wadFd,jint namesFd,jint gameFd,jint graphicsFd,jbyteArray world,jstring level,jstring uid,jstring bank,jfloat appearance,bool withTerrain){try{
 if(!world||env->GetArrayLength(world)>4*1024*1024)throw std::runtime_error("Invalid placed world layout");std::vector<uint8_t> bytes(env->GetArrayLength(world));if(!bytes.empty())env->GetByteArrayRegion(world,0,bytes.size(),reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return nullptr;
 auto text=[&](jstring value){if(!value||env->GetStringUTFLength(value)>4096)throw std::runtime_error("Invalid placed query");const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read placed query");std::string out(raw);env->ReleaseStringUTFChars(value,raw);return out;};auto wantedLevel=text(level),wantedUid=text(uid),wantedBank=text(bank);
 using File=std::unique_ptr<FILE,decltype(&fclose)>;auto open=[](int fd)->File{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid placed file descriptor");auto file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open placed file");}return File(file,fclose);};
 auto w=open(wadFd),n=open(namesFd),g=open(gameFd),b=open(graphicsFd);slopport::Input wad(w.get()),names(n.get()),game(g.get()),graphics(b.get());auto layout=slopport::parseWorldLayout(bytes);auto loaded=slopport::loadPlacedStaticObject(wad,names,game,graphics,layout,wantedLevel,wantedUid,wantedBank,appearance);auto report=slopport::placedStaticObjectReport(loaded);std::unique_ptr<slopport::Terrain> ground;if(withTerrain){auto path="Data/Levels/"+slopport::layoutLevelKey(loaded.map.level);ground=std::make_unique<slopport::Terrain>(slopport::readTerrain(slopport::readWadEntry(wad,path)));report.pop_back();report+=",\"terrain_path\":"+slopport::placementJsonString(path)+",\"terrain\":"+slopport::terrainReport(*ground)+",\"terrain_origin\":["+std::to_string(loaded.map.origin[0])+","+std::to_string(loaded.map.origin[1])+","+std::to_string(loaded.map.origin[2])+"]}";}auto result=env->NewStringUTF(report.c_str());if(!result)return nullptr;
 auto mesh=std::make_unique<slopport::StaticMesh>(std::move(loaded.mesh));auto& s=scene(handle);s.brokenBarrelUids.clear();s.batch.reset();s.batchDirty=true;s.staticMesh=std::move(mesh);s.placedModel=loaded.model;s.placed=true;s.placedObjectVisible=true;s.meshDirty=true;s.terrain=std::move(ground);s.terrainOrigin=loaded.map.origin;s.terrainDirty=true;s.materialImages.clear();s.textured=false;return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadPlacedObject(JNIEnv* env,jclass,jlong h,jint w,jint n,jint g,jint b,jbyteArray world,jstring level,jstring uid,jstring bank,jfloat appearance){return loadPlacedScene(env,h,w,n,g,b,world,level,uid,bank,appearance,false);}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadPlacedMap(JNIEnv* env,jclass,jlong h,jint w,jint n,jint g,jint b,jbyteArray world,jstring level,jstring uid,jstring bank,jfloat appearance){return loadPlacedScene(env,h,w,n,g,b,world,level,uid,bank,appearance,true);}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setPlacedObjectVisible(JNIEnv* env,jclass,jlong h,jboolean visible){try{auto& s=scene(h);if(!s.placed&&!s.batch)throw std::runtime_error("No selected placed object");s.placedObjectVisible=visible;}catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadPlacedBatch(JNIEnv* env,jclass,jlong h,jint wf,jint nf,jint gf,jint bf,jbyteArray world,jstring level,jobjectArray selections,jstring bank,jfloat appearance){try{
 if(!world||env->GetArrayLength(world)>4*1024*1024||!selections||env->GetArrayLength(selections)<1||env->GetArrayLength(selections)>1024)throw std::runtime_error("Invalid placed batch input");std::vector<uint8_t> bytes(env->GetArrayLength(world));if(!bytes.empty())env->GetByteArrayRegion(world,0,bytes.size(),reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return nullptr;
 auto text=[&](jstring v){if(!v||env->GetStringUTFLength(v)>4096)throw std::runtime_error("Invalid batch query");auto raw=env->GetStringUTFChars(v,nullptr);if(!raw)throw std::runtime_error("Cannot read batch query");std::string s(raw);env->ReleaseStringUTFChars(v,raw);return s;};auto wanted=text(level),wantedBank=text(bank);std::vector<std::string> uids;for(jsize i=0;i<env->GetArrayLength(selections);++i){auto v=static_cast<jstring>(env->GetObjectArrayElement(selections,i));uids.push_back(text(v));env->DeleteLocalRef(v);}
 using File=std::unique_ptr<FILE,decltype(&fclose)>;auto open=[](int fd)->File{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid batch descriptor");auto file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open batch descriptor");}return File(file,fclose);};auto w=open(wf),n=open(nf),g=open(gf),b=open(bf);slopport::Input wad(w.get()),names(n.get()),game(g.get()),graphics(b.get());auto layout=slopport::parseWorldLayout(bytes);auto loaded=std::make_unique<slopport::PlacedStaticBatch>(slopport::loadPlacedStaticBatch(wad,names,game,graphics,layout,wanted,uids,wantedBank,appearance));auto path="Data/Levels/"+slopport::layoutLevelKey(loaded->map.level);auto terrain=std::make_unique<slopport::Terrain>(slopport::readTerrain(slopport::readWadEntry(wad,path)));auto report=slopport::placedStaticBatchReport(*loaded);report.pop_back();report+=",\"terrain\":"+slopport::terrainReport(*terrain)+"}";auto result=env->NewStringUTF(report.c_str());if(!result)return nullptr;
 auto& s=scene(h);s.terrainOrigin=loaded->map.origin;s.brokenBarrelUids.clear();s.batch=std::move(loaded);s.batchDirty=true;s.batchTextured=false;s.batchMaterials={};s.terrain=std::move(terrain);s.terrainThemes.reset();s.extraGrounds.clear();s.terrainDirty=true;s.staticMesh.reset();s.meshDirty=true;s.placed=false;s.placedObjectVisible=true;s.materialImages.clear();s.textured=false;return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Full-map population (Claude, 2026-11-27). Same commit semantics as loadPlacedBatch:
// all CPU work finishes before the scene is mutated, so failures keep the prior image.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadPlacedPopulation(JNIEnv* env,jclass,jlong h,jint wf,jint nf,jint gf,jint bf,jbyteArray world,jstring level,jstring bank,jfloat appearance){try{
 if(!world||env->GetArrayLength(world)>4*1024*1024)throw std::runtime_error("Invalid population input");std::vector<uint8_t> bytes(env->GetArrayLength(world));if(!bytes.empty())env->GetByteArrayRegion(world,0,bytes.size(),reinterpret_cast<jbyte*>(bytes.data()));if(env->ExceptionCheck())return nullptr;
 auto text=[&](jstring v){if(!v||env->GetStringUTFLength(v)>4096)throw std::runtime_error("Invalid population query");auto raw=env->GetStringUTFChars(v,nullptr);if(!raw)throw std::runtime_error("Cannot read population query");std::string s(raw);env->ReleaseStringUTFChars(v,raw);return s;};auto wanted=text(level),wantedBank=text(bank);
 using File=std::unique_ptr<FILE,decltype(&fclose)>;auto open=[](int fd)->File{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid population descriptor");auto file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open population descriptor");}return File(file,fclose);};auto w=open(wf),n=open(nf),g=open(gf),b=open(bf);slopport::Input wad(w.get()),names(n.get()),game(g.get()),graphics(b.get());auto layout=slopport::parseWorldLayout(bytes);
 // Claude 2026-11-27: several levels separated by ';' (first one = terrain origin). Instances/assets are merged.
 std::vector<std::string> levels;{size_t a=0;while(true){size_t e=wanted.find(';',a);levels.push_back(wanted.substr(a,e==std::string::npos?std::string::npos:e-a));if(e==std::string::npos)break;a=e+1;}}if(levels.size()>64)throw std::runtime_error("Too many population levels"); /* step 226: Darkwood has 59 maps with fillers */
 auto population=slopport::loadPlacedStaticPopulation(wad,names,game,graphics,layout,levels[0],wantedBank,appearance,levels.size()>1); /* step 226: first map may be empty (Darkwood2, DarkwoodChapel ...) */std::vector<Scene::ExtraGround> extras;std::unique_ptr<slopport::DefinitionIndex> sharedDefs;std::unique_ptr<slopport::MeshBankIndex> sharedBank;if(levels.size()>1){sharedDefs=std::make_unique<slopport::DefinitionIndex>(names,game);sharedBank=std::make_unique<slopport::MeshBankIndex>(graphics,wantedBank);}
 for(size_t li=1;li<levels.size();++li){bool scenery=!levels[li].empty()&&levels[li][0]=='~';if(scenery)levels[li].erase(0,1);auto more=slopport::loadPlacedStaticPopulation(wad,names,game,graphics,layout,levels[li],wantedBank,appearance,true,sharedDefs.get(),sharedBank.get());size_t base=population.batch.assets.size();
  if(more.batch.geometryBytes>64*1024*1024-population.batch.geometryBytes||population.batch.instances.size()+more.batch.instances.size()>4096){if(scenery){__android_log_print(ANDROID_LOG_INFO,"SlopPort","background level over budget, skipped: %s",levels[li].c_str());continue;}throw std::runtime_error("Multi-level population budget");} /* step 226 */
  if(!scenery)for(auto& marker:more.batch.markers)population.batch.markers.push_back(std::move(marker));
  if(!scenery)for(auto& record:more.batch.sourceRecords)population.batch.sourceRecords.push_back(std::move(record));
  for(auto& a:more.batch.assets)population.batch.assets.push_back(std::move(a));for(auto& i:more.batch.instances){i.asset+=base;population.batch.instances.push_back(std::move(i));}
  population.batch.geometryBytes+=more.batch.geometryBytes;population.considered+=more.considered;population.indexMs+=more.indexMs;population.resolveMs+=more.resolveMs;population.decodeMs+=more.decodeMs;for(auto& k:more.skipped)population.skipped.push_back(std::move(k));
  auto lev=slopport::readWadEntry(wad,"Data/Levels/"+slopport::layoutLevelKey(more.batch.map.level));Scene::ExtraGround g;g.terrain=std::make_unique<slopport::Terrain>(slopport::readTerrain(lev));g.themes=std::make_unique<slopport::TerrainThemes>(slopport::readTerrainThemes(lev,*sharedDefs));g.origin=more.batch.map.origin;g.scenery=scenery;extras.push_back(std::move(g));}auto loaded=std::make_unique<slopport::PlacedStaticBatch>(std::move(population.batch));population.batch=slopport::PlacedStaticBatch{};population.batch.map=loaded->map;
 auto path="Data/Levels/"+slopport::layoutLevelKey(loaded->map.level);auto levBytes=slopport::readWadEntry(wad,path);auto terrain=std::make_unique<slopport::Terrain>(slopport::readTerrain(levBytes));
 std::unique_ptr<slopport::TerrainThemes> themes;{slopport::DefinitionIndex defs(names,game);themes=std::make_unique<slopport::TerrainThemes>(slopport::readTerrainThemes(levBytes,defs));}
 std::swap(population.batch,*loaded);auto report=slopport::placedPopulationReport(population);std::swap(population.batch,*loaded);report.pop_back();report+=",\"terrain\":"+slopport::terrainReport(*terrain)+"}";auto result=env->NewStringUTF(report.c_str());if(!result)return nullptr;
 auto& s=scene(h);s.terrainOrigin=loaded->map.origin;s.brokenBarrelUids.clear();s.batch=std::move(loaded);s.batchDirty=true;s.batchTextured=false;s.batchMaterials={};s.terrain=std::move(terrain);s.terrainThemes=std::move(themes);s.extraGrounds=std::move(extras);s.heroAsset=-1;s.heroVisible=false;s.heroAnims.clear();s.heroBindings.clear();s.heroBindLocal.clear();s.heroClip=-1;s.terrainDirty=true;s.staticMesh.reset();s.meshDirty=true;s.placed=false;s.placedObjectVisible=true;s.materialImages.clear();s.textured=false;return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-27: batch view controls. eye/target in world units; far<=0 keeps automatic far plane.
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setBatchCamera(JNIEnv* env,jclass,jlong h,jboolean enabled,jfloat ex,jfloat ey,jfloat ez,jfloat tx,jfloat ty,jfloat tz,jfloat farPlane){try{auto& s=scene(h);if(enabled){for(float v:{ex,ey,ez,tx,ty,tz,farPlane})if(!std::isfinite(v))throw std::runtime_error("Invalid batch camera");if(ex==tx&&ey==ty&&ez==tz)throw std::runtime_error("Degenerate batch camera");}s.batchCamera=enabled;s.cameraEye={ex,ey,ez};s.cameraTarget={tx,ty,tz};s.cameraFar=farPlane;}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-12-12 (step 269): "DEF=MESH@BONE;..." rigid weapons attached to creatures loaded afterwards by loadCreatures.
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_fireProjectile(JNIEnv* env,jclass,jlong h,jfloat x0,jfloat y0,jfloat z0,jfloat x1,jfloat y1,jfloat z1,jfloat sec){try{auto& s=scene(h);if(s.projectiles.size()<32&&sec>0)s.projectiles.push_back({{x0,y0,z0},{x1,y1,z1},Scene::clock()+0.35f,sec}); /* leaves 0.35 s after the fire clip starts */}catch(const std::exception& e){fail(env,e);}} /* step 278 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroBase(JNIEnv* env,jclass,jlong h,jint clip,jfloat time){try{auto& s=scene(h);if(clip>=int(s.heroAnims.size())||!std::isfinite(time))throw std::runtime_error("Invalid hero base clip");s.heroBase=clip;s.heroBaseTime=time;}catch(const std::exception& e){fail(env,e);}} /* step 295 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroBow(JNIEnv* env,jclass,jlong h,jboolean on){try{auto& s=scene(h);s.heroBowOut=on;if(on&&s.heroAsset>=0&&s.batch){std::string bl;for(const auto& hb:s.batch->assets[size_t(s.heroAsset)].bones)if(hb.name.find("WEAPON")!=std::string::npos||hb.name.find("Hand")!=std::string::npos)bl+=hb.name+", ";__android_log_print(ANDROID_LOG_INFO,"SlopPort","hero bow kind %ld; weapon bones: %s",s.heroBowKind,bl.c_str());}}catch(const std::exception& e){fail(env,e);}} /* step 295 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_fireArrow(JNIEnv* env,jclass,jlong h,jfloat x0,jfloat y0,jfloat z0,jfloat x1,jfloat y1,jfloat z1,jfloat sec){try{auto& s=scene(h);if(s.projectiles.size()<32&&sec>0)s.projectiles.push_back({{x0,y0,z0},{x1,y1,z1},Scene::clock(),sec});}catch(const std::exception& e){fail(env,e);}} /* step 295: no start delay */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setBoltTexture(JNIEnv* env,jclass,jlong h,jintArray argb,jint w,jint ht){try{auto& s=scene(h);if(!argb||w<1||ht<1||w>1024||ht>1024||env->GetArrayLength(argb)!=w*ht)throw std::runtime_error("Invalid bolt texture");std::vector<jint> p(size_t(w)*size_t(ht));env->GetIntArrayRegion(argb,0,jsize(p.size()),p.data());s.boltPixels.resize(p.size()*4);for(size_t i=0;i<p.size();++i){uint32_t v=uint32_t(p[i]);s.boltPixels[i*4]=uint8_t(v>>16);s.boltPixels[i*4+1]=uint8_t(v>>8);s.boltPixels[i*4+2]=uint8_t(v);s.boltPixels[i*4+3]=uint8_t(v>>24);}s.boltW=w;s.boltH=ht;}catch(const std::exception& e){fail(env,e);}} /* step 296 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroLegs(JNIEnv* env,jclass,jlong h,jint clip,jfloat time,jfloat weight,jboolean arrow){try{auto& s=scene(h);if(clip>=int(s.heroAnims.size())||!std::isfinite(time)||!std::isfinite(weight))throw std::runtime_error("Invalid hero legs clip");s.heroLegs=clip;s.heroLegsTime=time;s.heroLegsWeight=weight;s.heroArrow=arrow;}catch(const std::exception& e){fail(env,e);}} /* step 298 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setGlows(JNIEnv* env,jclass,jlong h,jfloatArray list,jboolean left){try{auto& s=scene(h);if(!list){s.glows.clear();return;}jsize n=env->GetArrayLength(list);if(n%7||n>7*96)throw std::runtime_error("Invalid glows");std::vector<float> v(static_cast<size_t>(n));env->GetFloatArrayRegion(list,0,n,v.data());for(size_t i=0;i<v.size();++i)if(!std::isfinite(v[i])||(i%7==4&&!((v[i]>=0&&v[i]<22)||(v[i]>=100&&v[i]<120)||(v[i]>=200&&v[i]<220))))throw std::runtime_error("Invalid glows");s.boltLeft=left;s.glows=std::move(v);}catch(const std::exception& e){fail(env,e);}} /* step 297 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setBolts(JNIEnv* env,jclass,jlong h,jfloatArray seg,jboolean left){try{auto& s=scene(h);s.boltLeft=left;if(!seg){s.bolts.clear();return;}jsize n=env->GetArrayLength(seg);if(n%6||n>96)throw std::runtime_error("Invalid bolts");std::vector<float> v(static_cast<size_t>(n));env->GetFloatArrayRegion(seg,0,n,v.data());for(float q:v)if(!std::isfinite(q))throw std::runtime_error("Invalid bolts");s.bolts=std::move(v);}catch(const std::exception& e){fail(env,e);}} /* step 296 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroWeaponShown(JNIEnv* env,jclass,jlong h,jboolean on){try{scene(h).heroWeaponShown=on;}catch(const std::exception& e){fail(env,e);}} /* step 274 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setCreatureWeapons(JNIEnv* env,jclass,jlong h,jstring list){try{auto& s=scene(h);s.weaponRules.clear();if(!list)return;
 auto raw=env->GetStringUTFChars(list,nullptr);if(!raw)throw std::runtime_error("Cannot read weapons");std::string all(raw);env->ReleaseStringUTFChars(list,raw);
 size_t a=0;while(a<=all.size()&&s.weaponRules.size()<32){size_t e=all.find(';',a);auto one=all.substr(a,e==std::string::npos?std::string::npos:e-a);size_t q=one.find('='),at=one.find('@');
  if(q!=std::string::npos&&at!=std::string::npos&&at>q+1&&q>0)s.weaponRules.push_back({one.substr(0,q),one.substr(q+1,at-q-1),one.substr(at+1)});if(e==std::string::npos)break;a=e+1;}
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setCreatureTemplates(JNIEnv* env,jclass,jlong h,jstring list){try{auto& s=scene(h);s.creatureTemplates.clear();if(!list)return;
 auto raw=env->GetStringUTFChars(list,nullptr);if(!raw)throw std::runtime_error("Cannot read templates");std::string all(raw);env->ReleaseStringUTFChars(list,raw);
 size_t a=0;while(a<=all.size()){size_t e=all.find(';',a);auto one=all.substr(a,e==std::string::npos?std::string::npos:e-a);if(!one.empty()&&one.size()<=256&&s.creatureTemplates.size()<64)s.creatureTemplates.push_back(one);if(e==std::string::npos)break;a=e+1;}
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setFadeCulling(JNIEnv* env,jclass,jlong h,jboolean enabled){try{auto& s=scene(h);if(s.fadeCulling!=bool(enabled)){s.fadeCulling=enabled;s.batchDirty=true;}}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setBatchCulling(JNIEnv* env,jclass,jlong h,jboolean enabled){try{scene(h).batchCulling=enabled;}catch(const std::exception& e){fail(env,e);}}
// Original alternating-triangle height at world (x,y); NaN outside loaded grids.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_groundHeight(JNIEnv* env,jclass,jlong h,jfloat wx,jfloat wy){try{auto& s=scene(h);if(!s.terrain)throw std::runtime_error("No terrain loaded");const slopport::Terrain* tp=s.terrain.get();Vec3 o=s.terrainOrigin;
 auto inside=[&](const slopport::Terrain& t,const Vec3& org){float x=wx-org[0],y=wy-org[1];return x>=0&&y>=0&&x<=float(t.width)&&y<=float(t.height);};
 if(!inside(*tp,o)){tp=nullptr;for(const auto& e:s.extraGrounds)if(inside(*e.terrain,e.origin)){tp=e.terrain.get();o=e.origin;break;}if(!tp)return NAN;}
 const auto& t=*tp;float x=wx-o[0],y=wy-o[1];return o[2]+slopport::terrainHeight(t,x,y);}catch(const std::exception& e){fail(env,e);return NAN;}}

// Valid-cell normal only. Original map-lookup fallback belongs to its adapter.
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_groundNormal(JNIEnv* env,jclass,jlong h,jfloat wx,jfloat wy){try{auto& s=scene(h);if(!s.terrain)throw std::runtime_error("No terrain loaded");const slopport::Terrain* tp=s.terrain.get();Vec3 o=s.terrainOrigin;
 auto inside=[&](const slopport::Terrain& t,const Vec3& org){float x=wx-org[0],y=wy-org[1];return x>=0&&y>=0&&x<float(t.width)&&y<float(t.height);};
 if(!inside(*tp,o)){tp=nullptr;for(const auto& e:s.extraGrounds)if(inside(*e.terrain,e.origin)){tp=e.terrain.get();o=e.origin;break;}}
 std::array<float,3> normal={NAN,NAN,NAN};if(tp)normal=slopport::terrainNormal(*tp,wx-o[0],wy-o[1]);auto result=env->NewFloatArray(3);if(result)env->SetFloatArrayRegion(result,0,3,normal.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_groundCellFlags(JNIEnv* env,jclass,jlong h,jfloat wx,jfloat wy){try{auto& s=scene(h);if(!s.terrain)throw std::runtime_error("No terrain loaded");const slopport::Terrain* tp=s.terrain.get();Vec3 o=s.terrainOrigin;
 auto inside=[&](const slopport::Terrain& t,const Vec3& org){float x=wx-org[0],y=wy-org[1];return x>=0&&y>=0&&x<float(t.width)&&y<float(t.height);};
 if(!inside(*tp,o)){tp=nullptr;for(const auto& e:s.extraGrounds)if(inside(*e.terrain,e.origin)){tp=e.terrain.get();o=e.origin;break;}}
 if(!tp)return -1;const uint32_t x=uint32_t(wx-o[0]),y=uint32_t(wy-o[1]);const size_t index=size_t(y)*(tp->width+1)+x;if(index>=tp->cellFlags.size())return -1;return tp->cellFlags[index];
 }catch(const std::exception& e){fail(env,e);return -1;}}

struct LoadedTerrainSource {
 Scene& world;
 uint32_t mapCount()const{return uint32_t(world.extraGrounds.size()+1);}
 slopport::TerrainLoadedMap map(uint32_t id)const{if(id==1)return {world.terrain.get(),world.terrainThemes.get(),world.terrainOrigin,true};if(id>=2&&id-2<world.extraGrounds.size()){const auto& e=world.extraGrounds[id-2];return {e.terrain.get(),e.themes.get(),e.origin,!e.scenery};}throw slopport::TerrainWaterUnavailable{};}
};
// Public float diagnostic; internal surface queries keep the wider result.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_loadedTerrainWaterHeight(JNIEnv* env,jclass,jlong h,jfloat wx,jfloat wy){try{
 auto& world=scene(h);if(!world.terrain)throw std::runtime_error("No terrain loaded");LoadedTerrainSource source{world};slopport::TerrainLoadedQueries<LoadedTerrainSource> host{source};
 try{return float(host.extraHeight({wx,wy,0}));}catch(const slopport::TerrainWaterUnavailable&){return NAN;}
 }catch(const std::exception& e){fail(env,e);return NAN;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_loadedTerrainSurface(JNIEnv* env,jclass,jlong h,jfloatArray startInput,jfloatArray endInput,jboolean includeWater){try{
 if(!startInput||!endInput||env->GetArrayLength(startInput)!=3||env->GetArrayLength(endInput)!=3)throw std::runtime_error("Surface requires two3D points");
 slopport::TerrainMarchPoint start{},end{};env->GetFloatArrayRegion(startInput,0,3,start.data());env->GetFloatArrayRegion(endInput,0,3,end.data());std::array<float,7> out={-1,NAN,NAN,NAN,NAN,NAN,NAN};auto& world=scene(h);
 bool finite=true;for(float x:start)finite&=std::isfinite(x);for(float x:end)finite&=std::isfinite(x);
 if(finite){LoadedTerrainSource source{world};slopport::TerrainLoadedQueries<LoadedTerrainSource> host{source};try{slopport::TerrainMarchPoint point={NAN,NAN,NAN},normal={NAN,NAN,NAN};const bool hit=slopport::terrainSurface(start,end,point,normal,includeWater?1u:0u,host);out[0]=hit?1.f:0.f;if(hit)for(unsigned i=0;i<3;++i){out[i+1]=point[i];out[i+4]=normal[i];}}catch(const slopport::TerrainWaterUnavailable&){} }
 auto result=env->NewFloatArray(7);if(result)env->SetFloatArrayRegion(result,0,7,out.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_loadedTerrainBoundary(JNIEnv* env,jclass,jlong h,jfloatArray startInput,jfloatArray endInput,jboolean bit3){try{
 if(!startInput||!endInput||env->GetArrayLength(startInput)!=3||env->GetArrayLength(endInput)!=3)throw std::runtime_error("Boundary requires two3D points");
 slopport::TerrainMarchPoint start{},end{};env->GetFloatArrayRegion(startInput,0,3,start.data());env->GetFloatArrayRegion(endInput,0,3,end.data());std::array<float,7> out={-1,NAN,NAN,NAN,NAN,NAN,NAN};auto& world=scene(h);
 bool finite=true;for(float x:start)finite&=std::isfinite(x);for(float x:end)finite&=std::isfinite(x);
 if(finite){struct Unavailable{unsigned reason=0;};struct Host{
  Scene& world;void begin(){if(!world.terrain)throw Unavailable{};}
  const slopport::Terrain& terrain(const slopport::TerrainMarchPoint& point,Vec3& origin){auto inside=[&](const slopport::Terrain& t,const Vec3& o){float x=point[0]-o[0],y=point[1]-o[1];return x>=0&&y>=0&&x<float(t.width)&&y<float(t.height);};if(world.terrain&&inside(*world.terrain,world.terrainOrigin)){origin=world.terrainOrigin;return *world.terrain;}for(const auto& e:world.extraGrounds)if(e.terrain&&inside(*e.terrain,e.origin)){origin=e.origin;return *e.terrain;}throw Unavailable{};}
  bool flag(const slopport::TerrainMarchPoint& point,bool alternate){Vec3 origin{};const auto& t=terrain(point,origin);uint32_t x=uint32_t(point[0]-origin[0]),y=uint32_t(point[1]-origin[1]);size_t index=size_t(y)*(t.width+1)+x;if(index>=t.cellFlags.size()||t.cellFlags[index]<0)throw Unavailable{};return (t.cellFlags[index]&(alternate?8:2))!=0;}
  slopport::TerrainMarchPoint normal(const slopport::TerrainMarchPoint& point){Vec3 origin{};const auto& t=terrain(point,origin);return slopport::terrainNormal(t,point[0]-origin[0],point[1]-origin[1]);}
 } host{world};try{slopport::TerrainMarchPoint point={NAN,NAN,NAN},normal={NAN,NAN,NAN};bool hit=slopport::terrainBoundary(start,end,point,normal,bit3?1u:0u,host);out[0]=hit?1.f:0.f;if(hit)for(unsigned i=0;i<3;++i){out[i+1]=point[i];out[i+4]=normal[i];}}catch(const Unavailable&){} }
 auto result=env->NewFloatArray(7);if(result)env->SetFloatArrayRegion(result,0,7,out.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-27: decode diffuse textures for the current batch (each id once, mip <= maxDimension).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadBatchMaterials(JNIEnv* env,jclass,jlong h,jint fd,jint maxDimension){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load a batch before its materials");int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid texture descriptor");FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open texture descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(raw,fclose);slopport::Input input(raw);
 std::set<uint32_t> extra;if(s.terrainThemes)for(size_t i=0;i<256;++i){extra.insert(s.terrainThemes->flat[i]);extra.insert(s.terrainThemes->cliff[i]);}for(const auto& e:s.extraGrounds)for(size_t i=0;i<256;++i){extra.insert(e.themes->flat[i]);extra.insert(e.themes->cliff[i]);}for(const auto& entry:s.worldThemes)for(const auto& t:entry.second->themes){extra.insert(t.sky0);extra.insert(t.sky1);} /*Claude 2026-11-29: sky textures*/extra.erase(0);
 auto loaded=slopport::loadBatchMaterials(input,*s.batch,maxDimension,extra);auto report=slopport::batchMaterialsReport(loaded);auto result=env->NewStringUTF(report.c_str());if(!result)return nullptr;
 s.morphLayers.clear();s.morphBase.clear();s.morphDirty.clear();s.batchMaterials=std::move(loaded);s.batchTextured=true;s.batchDirty=true;return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-27: object collision for the walk scene. Each placed instance is an oriented box
// (mesh bounds under instance.model). A vertical player capsule (approximated by points at feet+0.5
// and feet+1.5, horizontal radius r) may not enter any box. Blocked moves slide along X or Y.
// Boxes lower than 0.4 world units (rugs, decals) are ignored. Inverse transforms cached per batch.
namespace {
struct Collider{float inv[12];float lo[3],hi[3],scale;};
std::map<const void*,std::vector<Collider>> colliderCache;
const std::vector<Collider>& collidersFor(const slopport::PlacedStaticBatch& b){
 auto found=colliderCache.find(&b);if(found!=colliderCache.end()&&found->second.size()==b.instances.size())return found->second;
 colliderCache.clear();std::vector<Collider> out;out.reserve(b.instances.size());
 for(const auto& in:b.instances){const auto& m=in.model;const auto& mesh=b.assets.at(in.asset);
  float a=m[0],bb=m[4],c=m[8],d=m[1],e=m[5],f=m[9],g=m[2],h=m[6],i=m[10];float det=a*(e*i-f*h)-bb*(d*i-f*g)+c*(d*h-e*g);Collider k{};
  if(std::abs(det)<1e-12f)continue;float r=1/det;float R[9]={(e*i-f*h)*r,(c*h-bb*i)*r,(bb*f-c*e)*r,(f*g-d*i)*r,(a*i-c*g)*r,(c*d-a*f)*r,(d*h-e*g)*r,(bb*g-a*h)*r,(a*e-bb*d)*r};
  for(int row=0;row<3;++row){for(int col=0;col<3;++col)k.inv[row*4+col]=R[row*3+col];k.inv[row*4+3]=-(R[row*3]*m[12]+R[row*3+1]*m[13]+R[row*3+2]*m[14]);}
  for(int j=0;j<3;++j){k.lo[j]=mesh.minimum[j];k.hi[j]=mesh.maximum[j];}k.scale=std::sqrt(a*a+d*d+g*g);
  float hz=(k.hi[2]-k.lo[2])*std::sqrt(c*c+f*f+i*i);if(hz<.4f)continue;out.push_back(k);}
 return colliderCache.emplace(&b,std::move(out)).first->second;}
bool blockedAt(const std::vector<Collider>& cs,float x,float y,float feet,float radius){
 for(const auto& k:cs){float rl=radius/std::max(1e-4f,k.scale);
  for(float z:{feet+.5f,feet+1.5f}){float p[3];for(int r=0;r<3;++r)p[r]=k.inv[r*4]*x+k.inv[r*4+1]*y+k.inv[r*4+2]*z+k.inv[r*4+3];
   if(p[0]>k.lo[0]-rl&&p[0]<k.hi[0]+rl&&p[1]>k.lo[1]-rl&&p[1]<k.hi[1]+rl&&p[2]>k.lo[2]&&p[2]<k.hi[2])return true;}}
 return false;}
}
// step 439: LEV cell byte +15 (runtime bit1) = walkable, the original's limit of the playable ground. 1 yes, 0 no, -1 unknown.
static int cellWalk(const Scene& s,float wx,float wy){const slopport::Terrain* tp=s.terrain.get();if(!tp)return -1;Vec3 o=s.terrainOrigin;
 auto in=[&](const slopport::Terrain& t,const Vec3& g){float x=wx-g[0],y=wy-g[1];return x>=0&&y>=0&&x<float(t.width)&&y<float(t.height);};
 if(!in(*tp,o)){tp=nullptr;for(const auto& e:s.extraGrounds)if(in(*e.terrain,e.origin)){tp=e.terrain.get();o=e.origin;break;}}if(!tp)return -1;
 size_t i=size_t(wy-o[1])*(tp->width+1)+size_t(wx-o[0]);if(i>=tp->cellFlags.size()||tp->cellFlags[i]<0)return -1;return (tp->cellFlags[i]&2)?1:0;}
// may a body stand here? walkable ground, or an object floor (pier, bridge, stairs) more than 0.3 m above forbidden ground
static bool standOk(const Scene& s,float x,float y,float feet){if(cellWalk(s,x,y)!=0)return true;if(!s.walk)return false;
 float g=-INFINITY;auto in=[&](const slopport::Terrain& t,const Vec3& o){float a=x-o[0],b=y-o[1];if(a<0||b<0||a>float(t.width)||b>float(t.height))return false;g=o[2]+slopport::terrainHeight(t,a,b);return true;};
 if(!in(*s.terrain,s.terrainOrigin))for(const auto& e:s.extraGrounds)if(in(*e.terrain,e.origin))break;
 return s.walk->surface(x,y,feet)>std::max(g+0.3f,feet-1.f); /* not down from a pier onto its beams (test455: the hero was trapped under the deck) */}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_standOk(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat feet){try{return standOk(scene(h),x,y,feet);}catch(const std::exception& e){fail(env,e);return JNI_TRUE;}}
// Claude 2026-12-11 (step 207): is a standing body blocked here? collideMove alone cannot tell (a blocked start may move freely).
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_blockedHere(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat feet,jfloat radius){try{auto& s=scene(h);return s.walk&&s.walk->blocked(x,y,feet,radius);}catch(const std::exception& e){fail(env,e);return JNI_TRUE;}}
// step 439: name of the mesh whose wall the path goes through, null = none (wall-pass logger).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_wallCrossed(JNIEnv* env,jclass,jlong h,jfloat ax,jfloat ay,jfloat bx,jfloat by,jfloat feet){try{auto& s=scene(h);if(!s.walk||!s.batch)return nullptr;auto o=s.walk->crossed(ax,ay,bx,by,feet);if(o<0||size_t(o)>=s.batch->instances.size())return nullptr;return env->NewStringUTF(s.batch->assets.at(s.batch->instances[size_t(o)].asset).name.c_str());}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_collideMove(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat feet,jfloat nx,jfloat ny,jfloat radius){try{
 auto& s=scene(h);float out[2]={nx,ny};
 if(s.walk&&radius>0){const auto& W=*s.walk; /* Claude 2026-11-29: triangle collision replaces the OBB boxes when built */
  /* step 439: a start already touching a wall used to allow ANY move, even out the other side, and only the end point was tested. Now no step may cross a wall. */
  const bool onMap=standOk(s,x,y,feet); /* a body already outside may walk back in */auto bad=[&](float px,float py){return !W.stepOk(x,y,px,py,feet,radius)||(onMap&&!standOk(s,px,py,feet));};
  if(bad(nx,ny)){out[0]=x;out[1]=y;float dx=nx-x,dy=ny-y; /* slide: rotate the step +-15..75 deg, shortened by cos */
   for(int k=1;k<=5;++k){float a=float(k)*0.2618f,c=std::cos(a),sn=std::sin(a);bool done=false;for(float sg:{1.f,-1.f}){float rx=(dx*c-dy*sn*sg)*c,ry=(dx*sn*sg+dy*c)*c;if(!bad(x+rx,y+ry)){out[0]=x+rx;out[1]=y+ry;done=true;break;}}if(done)break;}}}
 else if(s.batch&&radius>0){const auto& cs=collidersFor(*s.batch);
  if(!blockedAt(cs,x,y,feet,radius)&&blockedAt(cs,nx,ny,feet,radius)){if(!blockedAt(cs,nx,y,feet,radius)){out[1]=y;}else if(!blockedAt(cs,x,ny,feet,radius)){out[0]=x;}else{out[0]=x;out[1]=y;}}}
 auto arr=env->NewFloatArray(2);if(arr)env->SetFloatArrayRegion(arr,0,2,out);return arr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_surfaceHeight(JNIEnv* env,jclass c,jlong h,jfloat x,jfloat y,jfloat feet);
// step 439 bug hunt: can the hero walk from (x,y,z) to each target {x,y,radius}? Breadth-first search, 0.4 m steps, with the hero's own rules (stepOk + standOk + surfaceHeight).
// Returns per target {reached 0/1, nearest distance, nearest x, y, z}, then {visited nodes}. useFlag=false ignores the LEV walkable flag, to tell its effect apart from walls.
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_reach(JNIEnv* env,jclass c,jlong h,jfloat x,jfloat y,jfloat z,jfloatArray targets,jfloat radius,jboolean useFlag,jboolean doorsOpen){try{
 auto& s=scene(h);if(!s.walk)throw std::runtime_error("No walk collision");
 struct Keep{std::vector<char>& v;std::vector<char> old;~Keep(){v=old;}} keep{s.walk->off,s.walk->off};if(doorsOpen)for(const auto& a:s.actorSpawns)if(a.door>=0&&size_t(a.door)<s.walk->off.size())s.walk->off[size_t(a.door)]=1;jsize n=env->GetArrayLength(targets)/3;std::vector<float> t(size_t(n)*3);env->GetFloatArrayRegion(targets,0,n*3,t.data());
 std::vector<float> out(size_t(n)*5+1,0.f);for(jsize k=0;k<n;++k)out[size_t(k)*5+1]=1e9f;
 const float C=0.4f;struct Node{int i,j;float z;};std::vector<Node> q{{0,0,z}};std::set<std::tuple<int,int,int>> seen;auto key=[&](int i,int j,float zz){return std::make_tuple(i,j,int(std::floor(zz/1.5f)));};seen.insert(key(0,0,z));int left=n;
 for(size_t at=0;at<q.size()&&q.size()<2500000&&left>0;++at){Node a=q[at];float ax=x+a.i*C,ay=y+a.j*C;
  for(jsize k=0;k<n;++k){float* o=&out[size_t(k)*5];float d=std::hypot(ax-t[size_t(k)*3],ay-t[size_t(k)*3+1]);if(d<o[1]){o[1]=d;o[2]=ax;o[3]=ay;o[4]=a.z;if(o[0]==0&&d<=t[size_t(k)*3+2]){o[0]=1;--left;}}}
  const bool on=!useFlag||standOk(s,ax,ay,a.z);static const int D[4][2]={{1,0},{-1,0},{0,1},{0,-1}};
  for(auto& d:D){float bx=ax+d[0]*C,by=ay+d[1]*C;if(!s.walk->stepOk(ax,ay,bx,by,a.z,radius))continue;if(useFlag&&on&&!standOk(s,bx,by,a.z))continue;
   float bz=Java_org_slopport_fable_NativeScene_surfaceHeight(env,c,h,bx,by,a.z);if(env->ExceptionCheck())return nullptr;if(std::isnan(bz))continue;if(seen.insert(key(a.i+d[0],a.j+d[1],bz)).second)q.push_back({a.i+d[0],a.j+d[1],bz});}}
 out.back()=float(q.size());auto arr=env->NewFloatArray(jsize(out.size()));if(arr)env->SetFloatArrayRegion(arr,0,jsize(out.size()),out.data());return arr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-11-27: distance fog for caller-camera views (start/end in world units; end<=0 disables).
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setFog(JNIEnv* env,jclass,jlong h,jfloat start,jfloat end){try{if(!std::isfinite(start)||!std::isfinite(end)||(end>0&&!(end>start&&start>=0)))throw std::runtime_error("Invalid fog range");auto& s=scene(h);s.fogStart=start;s.fogEnd=end;}catch(const std::exception& e){fail(env,e);}}

// Claude 2026-12-06 (step 121): debris mesh for broken barrels (call like loadHero: after the population, before loadBatchMaterials).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadDebris(JNIEnv* env,jclass,jlong h,jint fd,jstring name){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load a population before debris");if(!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid debris mesh name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read debris name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid debris descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open debris descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto mesh=slopport::loadStaticMesh(input,wanted);std::ostringstream o;o<<"{\"mesh\":\""<<mesh.name<<"\",\"primitives\":"<<mesh.primitives.size()<<",\"size\":["<<(mesh.maximum[0]-mesh.minimum[0])<<","<<(mesh.maximum[1]-mesh.minimum[1])<<","<<(mesh.maximum[2]-mesh.minimum[2])<<"]}";
 s.batch->assets.push_back(std::move(mesh));s.debrisAssets.push_back(long(s.batch->assets.size()-1));s.batchDirty=true;return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-12-13 (step 313): skin layers of CHeroMorphDef (game.bin entry 10535), kind 6 = evil, kind 7 = good. Call after loadBatchMaterials.
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorHeadless(JNIEnv* env,jclass,jlong h,jint i,jboolean on){try{auto& s=scene(h);if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor");if(on)s.headless.insert(size_t(i));else s.headless.erase(size_t(i));}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setFlyingHeads(JNIEnv* env,jclass,jlong h,jfloatArray m){try{auto& s=scene(h);jsize n=m?env->GetArrayLength(m):0;if(n%12||n>12*16)throw std::runtime_error("Invalid heads");std::vector<std::array<float,12>> v(static_cast<size_t>(n/12));for(jsize k=0;k<n/12;++k){env->GetFloatArrayRegion(m,k*12,12,v[size_t(k)].data());for(float f:v[size_t(k)])if(!std::isfinite(f))throw std::runtime_error("Invalid heads");}s.flyingHeads=std::move(v);}catch(const std::exception& e){fail(env,e);}} /* step 316 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroShape(JNIEnv* env,jclass,jlong h,jobjectArray names,jfloatArray scales){try{auto& s=scene(h);std::map<std::string,std::array<float,3>> m;jsize n=names?env->GetArrayLength(names):0;if(n&&(!scales||env->GetArrayLength(scales)!=n*3))throw std::runtime_error("Invalid shape");
 for(jsize i=0;i<n;++i){auto o=static_cast<jstring>(env->GetObjectArrayElement(names,i));if(!o)throw std::runtime_error("Invalid shape");const char* c=env->GetStringUTFChars(o,nullptr);std::string k=c?c:"";if(c)env->ReleaseStringUTFChars(o,c);env->DeleteLocalRef(o);std::array<float,3> v{};env->GetFloatArrayRegion(scales,i*3,3,v.data());for(float& f:v)f=std::isfinite(f)?std::clamp(f,0.2f,4.f):1.f;m[k]=v;}s.heroShape=std::move(m);s.heroLift=0;}catch(const std::exception& e){fail(env,e);}} /* step 315 */
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadHeroMorph(JNIEnv* env,jclass,jlong h,jint fd){try{
 auto& s=scene(h);int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid texture descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open texture descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);auto entries=slopport::textureIndex(input);
 auto find=[&](const std::string& n)->const slopport::TextureEntry*{for(const auto& e:entries)if(e.bank=="GBANK_MAIN_PC"&&e.name==n)return &e;return nullptr;};s.morphLayers.clear();s.morphBase.clear();std::ostringstream o;int n=0;
 auto add=[&](const std::string& base,const std::string& layer,int kind,int order){auto b=find(base),l=find(layer);if(!b||!l){o<<" missing "<<(b?layer:base);return;}auto it=s.batchMaterials.images.find(b->id);if(it==s.batchMaterials.images.end())return;const auto& im=it->second;auto t=slopport::loadTexture(input,*l,int(std::max(im.width,im.height)));
  std::vector<uint8_t> px(im.rgba.size());for(size_t y=0;y<im.height;++y)for(size_t x=0;x<im.width;++x){size_t a=(y*im.width+x)*4,c=((y*t.height/im.height)*t.width+x*t.width/im.width)*4;for(size_t k=0;k<4;++k)px[a+k]=t.rgba.at(c+k);}s.morphBase.emplace(b->id,im.rgba);s.morphLayers.push_back({b->id,kind,order,std::move(px)});++n;};
 for(std::string p:{"FACE","TORSO","BACK","ARMS","LEGS"}){std::string b="HERO_SKIN_"+p,c="COMP_HERO_SKIN_"+p;add(b,c+"_ANTITAN",6,0);add(b,c+"_EVIL",6,4);add(b,c+"_TAN",7,0);add(b,p=="FACE"?"COMP_HERO_SKIN_FACE_STUBBLE_BLONDE":"COMP_HERO_HAIR_BLONDE_"+p,7,4);
  add(b,c+"_OLD",5,5);add(b,p=="FACE"?"COMP_HERO_SKIN_FACE_STUBBLE_OLD":"COMP_HERO_HAIR_OLD_"+p,5,8);if(p!="FACE")add(b,"COMP_HERO_MUSCLE_"+p,8,2);add(b,"COMP_HERO_WILL_"+p,10,3);add(b,p=="FACE"?"COMP_HERO_SKIN_FACE_STUBBLE":"COMP_HERO_HAIR_"+p+"_1A",11,7);if(p!="FACE")add(b,"COMP_HERO_HAIR_"+p+"_1B",11,7);}
 add("HERO_SKIN_MOUTH","COMP_HERO_SKIN_MOUTH_EVIL",6,4);add("HERO_EYE_NORMAL","COMP_HERO_EYE_EVIL",6,4);add("HERO_SKIN_MOUTH","COMP_HERO_SKIN_MOUTH_OLD",5,5);add("HERO_EYE_NORMAL","COMP_HERO_EYE_OLD",5,3);add("HERO_EYE_NORMAL","COMP_HERO_EYE_WILL",10,3);for(std::string p:{"BASIN","BUZZ","LONG","MOHAWK","PLATS","PONYTAIL","SHORT","YOUNG"})add("HERO_HAIR"+p,"COMP_HERO_HAIR"+p+"_BLONDE",7,4);std::stable_sort(s.morphLayers.begin(),s.morphLayers.end(),[](const auto& a,const auto& b){return a.order<b.order;});
 auto out="layers "+std::to_string(n)+" textures "+std::to_string(s.morphBase.size())+o.str();return env->NewStringUTF(out.c_str());}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroMorph(JNIEnv* env,jclass,jlong h,jfloatArray weights,jfloat halo){try{if(!std::isfinite(halo))throw std::runtime_error("Invalid morph");auto& s=scene(h);s.haloOpacity=std::clamp(halo,0.f,1.f);if(weights){std::array<float,12> w{};if(env->GetArrayLength(weights)!=12)throw std::runtime_error("Invalid morph weights");env->GetFloatArrayRegion(weights,0,12,w.data());for(auto& v:w)v=std::isfinite(v)?std::clamp(v,0.f,1.f):0.f;s.morphHero(w);}}catch(const std::exception& e){fail(env,e);}}
/* step 301 */extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadShield(JNIEnv* env,jclass,jlong h,jint fd,jstring name){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load a population before debris");if(!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid debris mesh name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read debris name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid debris descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open debris descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto mesh=slopport::loadStaticMesh(input,wanted);std::ostringstream o;o<<"{\"mesh\":\""<<mesh.name<<"\",\"primitives\":"<<mesh.primitives.size()<<",\"size\":["<<(mesh.maximum[0]-mesh.minimum[0])<<","<<(mesh.maximum[1]-mesh.minimum[1])<<","<<(mesh.maximum[2]-mesh.minimum[2])<<"]}";
 s.batch->assets.push_back(std::move(mesh));s.shieldAssets.push_back(long(s.batch->assets.size()-1));s.batchDirty=true;return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setShield(JNIEnv* env,jclass,jlong h,jint kind,jfloat opacity,jfloat turn){try{auto& s=scene(h);if(!std::isfinite(opacity)||!std::isfinite(turn))throw std::runtime_error("Invalid shield");s.shieldKind=kind;s.shieldOpacity=std::clamp(opacity,0.f,1.f);s.shieldTurn=turn;}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-11-28: hero mesh (call after loadPlacedPopulation, before loadBatchMaterials). Returns JSON with bounds.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadHero(JNIEnv* env,jclass,jlong h,jint fd,jstring name){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load a population before the hero");if(!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid hero mesh name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read hero name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid hero descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open hero descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto mesh=slopport::loadStaticMesh(input,wanted);std::ostringstream o;o<<"{\"mesh\":\""<<mesh.name<<"\",\"primitives\":"<<mesh.primitives.size()<<",\"materials\":"<<mesh.materials.size()<<",\"min\":["<<mesh.minimum[0]<<","<<mesh.minimum[1]<<","<<mesh.minimum[2]<<"],\"max\":["<<mesh.maximum[0]<<","<<mesh.maximum[1]<<","<<mesh.maximum[2]<<"]}";
 s.batch->assets.push_back(std::move(mesh));s.heroAsset=long(s.batch->assets.size()-1);s.batchDirty=true;return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHero(JNIEnv* env,jclass,jlong h,jboolean visible,jfloat x,jfloat y,jfloat z,jfloat yaw){try{auto& s=scene(h);if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(yaw))throw std::runtime_error("Nonfinite hero pose");s.heroVisible=visible&&s.heroAsset>=0;s.heroPos={x,y,z};s.heroYaw=yaw;}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setSky(JNIEnv* env,jclass,jlong h,jfloat r,jfloat g,jfloat b){try{for(float v:{r,g,b})if(!(v>=0&&v<=1))throw std::runtime_error("Sky colour outside 0..1");scene(h).sky={r,g,b};}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-12-09 (step 187): append a clothing part (e.g. MESH_HERO_APPRENTICE_SHIRT_01) to the hero asset. Materials are appended
// (primitive material indices shifted) and per-vertex joint slots are remapped from the part's skeleton to the hero's by bone name.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_addHeroPart(JNIEnv* env,jclass,jlong h,jint fd,jstring name){try{
 auto& s=scene(h);if(!s.batch||s.heroAsset<0)throw std::runtime_error("Load the hero before parts");if(!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid part name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read part name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid part descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open part descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto part=slopport::loadStaticMesh(input,wanted);auto& hero=s.batch->assets[size_t(s.heroAsset)];
 std::vector<uint8_t> remap(part.bones.size(),0);int matched=0;for(size_t i=0;i<part.bones.size();++i)for(size_t j=0;j<hero.bones.size();++j)if(hero.bones[j].name==part.bones[i].name){remap[i]=uint8_t(j);++matched;break;}
 uint32_t base=uint32_t(hero.materials.size());for(auto& m:part.materials)hero.materials.push_back(m);
 for(auto& p:part.primitives){p.material+=base;for(auto& t:p.triangleMaterials)t+=decltype(t)(base); /* step 188: per-triangle slots too */for(auto& j:p.joints)if(j<remap.size())j=remap[j];hero.primitives.push_back(std::move(p));}
 s.batchDirty=true;std::ostringstream o;o<<"{\"part\":\""<<part.name<<"\",\"primitives\":"<<part.primitives.size()<<",\"bones\":"<<part.bones.size()<<",\"matched\":"<<matched<<",\"mats\":[";for(size_t i=0;i<part.materials.size();++i){auto& m=part.materials[i];o<<(i?",":"")<<"[\""<<m.name<<"\","<<m.id<<","<<m.maps[0]<<","<<m.maps[1]<<","<<m.maps[2]<<"]";}o<<"]}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-12-09 (step 194): extra mesh placed with the model matrix of an existing instance of `definition`
// (FrescoDome: the building lists INT_01..06/CAVE/TUNNEL parts, the resolver only picks INT_01). Call before loadBatchMaterials.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_addMeshLike(JNIEnv* env,jclass,jlong h,jint fd,jstring meshName,jstring definition){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("No batch");auto str=[&](jstring j){auto r=env->GetStringUTFChars(j,nullptr);std::string v(r?r:"");if(r)env->ReleaseStringUTFChars(j,r);return v;};std::string mn=str(meshName),def=str(definition);
 const slopport::PlacedStaticBatch::Instance* like=nullptr;for(const auto& i:s.batch->instances)if(i.record.definition==def){like=&i;break;}if(!like)throw std::runtime_error("No instance of "+def);auto copyInst=*like;
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto mesh=slopport::loadStaticMesh(input,mn);std::ostringstream o;o<<"{\"mesh\":\""<<mesh.name<<"\",\"primitives\":"<<mesh.primitives.size()<<",\"min\":["<<mesh.minimum[0]<<","<<mesh.minimum[1]<<","<<mesh.minimum[2]<<"],\"max\":["<<mesh.maximum[0]<<","<<mesh.maximum[1]<<","<<mesh.maximum[2]<<"]}";
 s.batch->assets.push_back(std::move(mesh));copyInst.asset=s.batch->assets.size()-1;s.batch->instances.push_back(copyInst);s.batchDirty=true;return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setNoCull(JNIEnv* env,jclass,jlong h,jboolean v){try{scene(h).noCull=v;scene(h).hideTerrain=v;}catch(const std::exception& e){fail(env,e);}} /* step 194 */
// Claude 2026-11-28: hero animation clips. loadHeroAnimation returns the clip index (JSON report); setHeroAnimation picks clip (-1 = bind pose) and time in seconds.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadHeroAnimation(JNIEnv* env,jclass,jlong h,jint fd,jstring name){try{
 auto& s=scene(h);if(s.heroAsset<0||!s.batch)throw std::runtime_error("Load the hero before its animations");if(!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid animation name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read animation name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid animation descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open animation descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input input(f);
 auto anim=slopport::loadAnimation(input,wanted);const auto& mesh=s.batch->assets[size_t(s.heroAsset)];auto binding=slopport::bindAnimation(mesh,anim);size_t bound=0;for(int t:binding.trackOf)if(t>=0)++bound;
 std::ostringstream o;o<<"{\"clip\":"<<s.heroAnims.size()<<",\"name\":\""<<wanted<<"\",\"duration\":"<<anim.duration<<",\"cyclic\":"<<(anim.cyclic?"true":"false")<<",\"tracks\":"<<anim.tracks.size()<<",\"bones\":"<<mesh.bones.size()<<",\"bound\":"<<bound<<",\"movement\":["<<anim.movement[0]<<","<<anim.movement[1]<<","<<anim.movement[2]<<"],\"events\":[";for(size_t i=0;i<anim.events.size();++i)o<<(i?",":"")<<"[\""<<anim.events[i].first<<"\","<<anim.events[i].second<<"]";o<<"]}";
 s.heroAnims.push_back(std::move(anim));s.heroBindings.push_back(std::move(binding));return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroAnimation(JNIEnv* env,jclass,jlong h,jint clip,jfloat time){try{auto& s=scene(h);if(clip>=int(s.heroAnims.size())||!std::isfinite(time))throw std::runtime_error("Invalid hero clip");s.heroClip=clip;s.heroTime=time;}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-11-28: world lighting (ENVIRONMENT rows + theme set columns + lighting_colours.tga) and hour of day.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadWorldLighting(JNIEnv* env,jclass,jlong h,jint namesFd,jint gameFd,jbyteArray tga,jstring themeSet){try{
 if(!tga||env->GetArrayLength(tga)<18||env->GetArrayLength(tga)>4*1024*1024||!themeSet||env->GetStringUTFLength(themeSet)>256)throw std::runtime_error("Invalid world lighting input");
 std::vector<uint8_t> bytes(env->GetArrayLength(tga));env->GetByteArrayRegion(tga,0,bytes.size(),reinterpret_cast<jbyte*>(bytes.data()));auto raw=env->GetStringUTFChars(themeSet,nullptr);if(!raw)throw std::runtime_error("Cannot read theme set");std::string set(raw);env->ReleaseStringUTFChars(themeSet,raw);
 using File=std::unique_ptr<FILE,decltype(&fclose)>;auto open=[](int fd)->File{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid lighting descriptor");auto file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open lighting descriptor");}return File(file,fclose);};
 auto n=open(namesFd),g=open(gameFd);slopport::Input names(n.get()),game(g.get());auto w=std::make_shared<slopport::WorldLighting>(slopport::loadWorldLighting(names,game,bytes,set));
 std::ostringstream o;o<<"{\"theme\":\""<<w->themeName<<"\",\"column\":"<<w->column<<",\"themes\":[";for(size_t i=0;i<w->themes.size();++i)o<<(i?",":"")<<w->themes[i].hour;o<<"]}";
 auto& s=scene(h);s.worldThemes[w->themeName]=w;s.world=std::move(w);s.sceneLit=true;s.batchDirty=true;s.terrainDirty=true;return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setWorldHour(JNIEnv* env,jclass,jlong h,jfloat hour){try{if(!std::isfinite(hour))throw std::runtime_error("Nonfinite hour");scene(h).worldHour=hour;}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-11-28: crossfade source: previous clip/time drawn with weight fade (1 = only previous) on top of the current clip.
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroBlend(JNIEnv* env,jclass,jlong h,jint from,jfloat time,jfloat fade){try{auto& s=scene(h);if(from>=int(s.heroAnims.size())||!std::isfinite(time)||!std::isfinite(fade))throw std::runtime_error("Invalid hero blend");s.heroFrom=from;s.heroFromTime=time;s.heroFade=std::max(0.f,std::min(1.f,fade));}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-11-28: camera occlusion. Fraction (0..1) of segment a->b before the first hit with an object collider box
// (oriented, mesh bounds, slab test in box space; boxes lower than 0.4 m ignored as in collideMove) or the terrain
// (sampled every ~0.25 m). 1 = clear.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_segmentClear(JNIEnv* env,jclass,jlong h,jfloat ax,jfloat ay,jfloat az,jfloat bx,jfloat by,jfloat bz){try{
 auto& s=scene(h);float best=1;
 if(s.batch){for(const auto& k:collidersFor(*s.batch)){float pa[3],pb[3];for(int r=0;r<3;++r){pa[r]=k.inv[r*4]*ax+k.inv[r*4+1]*ay+k.inv[r*4+2]*az+k.inv[r*4+3];pb[r]=k.inv[r*4]*bx+k.inv[r*4+1]*by+k.inv[r*4+2]*bz+k.inv[r*4+3];}
   float t0=0,t1=best;bool hit=true;for(int r=0;r<3&&hit;++r){float d=pb[r]-pa[r];if(std::abs(d)<1e-9f){if(pa[r]<k.lo[r]||pa[r]>k.hi[r])hit=false;continue;}float u=(k.lo[r]-pa[r])/d,v=(k.hi[r]-pa[r])/d;if(u>v)std::swap(u,v);t0=std::max(t0,u);t1=std::min(t1,v);if(t0>t1)hit=false;}
   if(hit&&t0>0&&t0<best)best=t0;}}
 if(s.terrain){float len=std::sqrt((bx-ax)*(bx-ax)+(by-ay)*(by-ay)+(bz-az)*(bz-az));int n=std::max(2,std::min(64,int(len/0.25f)));
  for(int i=1;i<=n;++i){float t=float(i)/n;if(t>=best)break;float x=ax+(bx-ax)*t,y=ay+(by-ay)*t,z=az+(bz-az)*t;float lx=x-s.terrainOrigin[0],ly=y-s.terrainOrigin[1];
   if(lx>=0&&ly>=0&&lx<s.terrain->width&&ly<s.terrain->height){float g=s.terrain->at(uint32_t(lx),uint32_t(ly))+s.terrainOrigin[2];if(z<g+0.15f){best=t;break;}}}}
 return best;}catch(const std::exception& e){fail(env,e);return 1.f;}}

// Claude 2026-11-29: NPCs. Loads the placed AICreatures of the given levels (';'-separated, '~'-prefixed scenery levels skipped)
// after loadHero and before loadBatchMaterials. Returns a JSON report (kinds, mesh, idle clip, spawn count, skipped).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadCreatures(JNIEnv* env,jclass,jlong h,jint wf,jint nf,jint gf,jint bf,jbyteArray world,jstring level){try{
 auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load the population before creatures");
 if(!world||env->GetArrayLength(world)>4*1024*1024)throw std::runtime_error("Invalid creature input");std::vector<uint8_t> bytes(env->GetArrayLength(world));if(!bytes.empty())env->GetByteArrayRegion(world,0,bytes.size(),reinterpret_cast<jbyte*>(bytes.data()));
 if(!level||env->GetStringUTFLength(level)>4096)throw std::runtime_error("Invalid creature levels");auto raw=env->GetStringUTFChars(level,nullptr);if(!raw)throw std::runtime_error("Cannot read creature levels");std::string wanted(raw);env->ReleaseStringUTFChars(level,raw);
 std::vector<std::string> levels;{size_t a=0;while(true){size_t e=wanted.find(';',a);auto one=wanted.substr(a,e==std::string::npos?std::string::npos:e-a);if(!one.empty()&&one[0]!='~')levels.push_back(one);if(e==std::string::npos)break;a=e+1;}}
 using File=std::unique_ptr<FILE,decltype(&fclose)>;auto open=[](int fd)->File{int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid creature descriptor");auto file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open creature descriptor");}return File(file,fclose);};
 auto w=open(wf),n=open(nf),g=open(gf),b=open(bf);slopport::Input wad(w.get()),names(n.get()),game(g.get()),graphics(b.get());auto layout=slopport::parseWorldLayout(bytes);
 auto loaded=slopport::loadCreatures(wad,names,game,graphics,layout,levels,s.creatureTemplates);size_t base=s.batch->assets.size();for(auto& m:loaded.meshes)s.batch->assets.push_back(std::move(m));
 s.actorKinds.clear();std::ostringstream o;o<<"{\"spawns\":"<<loaded.spawns.size()<<",\"kinds\":[";
 std::vector<Scene::ActorKind> farKinds;for(size_t i=0;i<loaded.kinds.size();++i){auto& k=loaded.kinds[i];Scene::ActorKind K;K.asset=base+k.meshIndex;K.name=k.definition;size_t bound=0;if(k.animation){K.binding=slopport::bindAnimation(s.batch->assets[K.asset],*k.animation);for(int t:K.binding.trackOf)if(t>=0)++bound;if(k.farMeshIndex>=0){Scene::ActorKind F;F.asset=base+size_t(k.farMeshIndex);F.name=k.definition+"/LOD1";F.binding=slopport::bindAnimation(s.batch->assets[F.asset],*k.animation);F.anim=*k.animation;K.farKind=long(loaded.kinds.size()+farKinds.size());farKinds.push_back(std::move(F));}K.anim=k.animation; /* copy: clothing kinds reuse it */}
  o<<(i?",":"")<<"{\"def\":\""<<k.definition<<"\",\"mesh\":\""<<k.mesh<<"\",\"idle\":\""<<k.idle<<"\",\"bound\":"<<bound<<"}";s.actorKinds.push_back(std::move(K));}
 for(auto& F:farKinds)s.actorKinds.push_back(std::move(F));size_t lod1=s.actorKinds.size()-loaded.kinds.size();
 /* Claude 2026-11-30: clothing parts = extra kinds (part mesh + the owner's idle), drawn with the spawn's pose; base body hidden when head+torso+legs exist */
 size_t clothKinds=0;{std::map<std::pair<size_t,size_t>,size_t> partKind;for(auto& sp:loaded.spawns){for(size_t m:sp.clothes){auto key=std::make_pair(m,sp.kind);auto f=partKind.find(key);
   if(f==partKind.end()){Scene::ActorKind P;P.asset=base+m;P.name=loaded.kinds[sp.kind].definition+"/"+s.batch->assets[base+m].name;if(loaded.kinds[sp.kind].animation){P.anim=*loaded.kinds[sp.kind].animation;P.binding=slopport::bindAnimation(s.batch->assets[P.asset],*P.anim);}s.actorKinds.push_back(std::move(P));f=partKind.emplace(key,s.actorKinds.size()-1).first;++clothKinds;}
   sp.extraKinds.push_back(f->second);}sp.hideBase=sp.clothes.size()>=3;}}
 /* step 269: rigid weapons: mesh loaded once, every vertex bound to joint 0 with weight 1; the renderer feeds the owner's bone world matrix */
 s.heroWeaponKind=-1;s.heroBowKind=-1;s.heroBowBind.clear();s.projectileKind=-1;s.headKind=-1;s.headless.clear();s.flyingHeads.clear();s.projectiles.clear();for(const auto& r:s.weaponRules){if(r[0]!="PROJECTILE"&&r[0]!="SEVERED")continue;try{auto mesh=slopport::loadStaticMesh(graphics,r[1]);bool haveFocus=false;slopport::Affine focusInv{1,0,0,0,0,1,0,0,0,0,1,0};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0xf0843d80u)continue;float R[9],P[3];std::memcpy(R,&mesh.dummyBytes[q+4],36);std::memcpy(P,&mesh.dummyBytes[q+40],12);
 /* step 289: weapon mesh dummy WEAPON_FOCUS_01 (name hash 0xf0843d80) = grip frame; offset = its inverse (R^T, -R^T P) */
 for(int rr=0;rr<3;++rr){for(int cc=0;cc<3;++cc)focusInv[rr*4+cc]=R[cc*3+rr];focusInv[rr*4+3]=-(R[0*3+rr]*P[0]+R[1*3+rr]*P[1]+R[2*3+rr]*P[2]);}haveFocus=true;break;}(void)haveFocus;(void)focusInv;bool hasShot=false;std::array<float,3> shotPos{};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0x43681cee)continue;std::memcpy(shotPos.data(),&mesh.dummyBytes[q+40],12);hasShot=true;break;}(void)hasShot;{auto hx=[](const std::vector<uint8_t>& v){static const char* H="0123456789abcdef";std::string o;for(size_t q=0;q<v.size()&&q<600;++q){o+=H[v[q]>>4];o+=H[v[q]&15];}return o;};__android_log_print(ANDROID_LOG_INFO,"SlopPort","grip %s helpers=%s dummies=%s names=%s",r[1].c_str(),hx(mesh.helperBytes).c_str(),hx(mesh.dummyBytes).c_str(),hx(mesh.nameBytes).c_str());} /* step 289 */for(auto& p:mesh.primitives){size_t n=p.positions.size()/3;p.joints.assign(n*4,0);p.weights.assign(n*4,0.f);for(size_t k=0;k<n;++k)p.weights[k*4]=1.f;}
   __android_log_print(ANDROID_LOG_INFO,"SlopPort","projectile %s bounds %.2f,%.2f,%.2f..%.2f,%.2f,%.2f",r[1].c_str(),mesh.minimum[0],mesh.minimum[1],mesh.minimum[2],mesh.maximum[0],mesh.maximum[1],mesh.maximum[2]);s.batch->assets.push_back(std::move(mesh));Scene::ActorKind W;W.asset=s.batch->assets.size()-1;W.name="PROJECTILE/"+r[1];W.rigidBone="-";s.actorKinds.push_back(std::move(W));(r[0]=="SEVERED"?s.headKind:s.projectileKind)=long(s.actorKinds.size()-1);}catch(const std::exception& e){__android_log_print(ANDROID_LOG_WARN,"SlopPort","projectile %s failed: %s",r[1].c_str(),e.what());}} /* step 278 */
 for(const auto& r:s.weaponRules){if(r[0]!="HERO"&&r[0]!="HEROBOW")continue;try{auto mesh=slopport::loadStaticMesh(graphics,r[1]);bool haveFocus=false;slopport::Affine focusInv{1,0,0,0,0,1,0,0,0,0,1,0};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0xf0843d80u)continue;float R[9],P[3];std::memcpy(R,&mesh.dummyBytes[q+4],36);std::memcpy(P,&mesh.dummyBytes[q+40],12);
 /* step 289: weapon mesh dummy WEAPON_FOCUS_01 (name hash 0xf0843d80) = grip frame; offset = its inverse (R^T, -R^T P) */
 for(int rr=0;rr<3;++rr){for(int cc=0;cc<3;++cc)focusInv[rr*4+cc]=R[cc*3+rr];focusInv[rr*4+3]=-(R[0*3+rr]*P[0]+R[1*3+rr]*P[1]+R[2*3+rr]*P[2]);}haveFocus=true;break;}(void)haveFocus;(void)focusInv;bool hasShot=false;std::array<float,3> shotPos{};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0x43681cee)continue;std::memcpy(shotPos.data(),&mesh.dummyBytes[q+40],12);hasShot=true;break;}(void)hasShot;{auto hx=[](const std::vector<uint8_t>& v){static const char* H="0123456789abcdef";std::string o;for(size_t q=0;q<v.size()&&q<600;++q){o+=H[v[q]>>4];o+=H[v[q]&15];}return o;};__android_log_print(ANDROID_LOG_INFO,"SlopPort","grip %s helpers=%s dummies=%s names=%s",r[1].c_str(),hx(mesh.helperBytes).c_str(),hx(mesh.dummyBytes).c_str(),hx(mesh.nameBytes).c_str());} /* step 289 */bool bowRig=false;if(r[0]=="HEROBOW")for(const auto& b:mesh.bones)bowRig|=b.name=="central_03";if(!bowRig)for(auto& p:mesh.primitives){size_t n=p.positions.size()/3;p.joints.assign(n*4,0);p.weights.assign(n*4,0.f);for(size_t k=0;k<n;++k)p.weights[k*4]=1.f;}
   s.batch->assets.push_back(std::move(mesh));Scene::ActorKind W;W.asset=s.batch->assets.size()-1;W.name="HERO/"+r[1];std::string bn=r[2];size_t hs=bn.find('#');if(hs!=std::string::npos&&bn.compare(hs,6,"#focus")==0){bn=bn.substr(0,hs);if(haveFocus){char fl=hs+6<r[2].size()?r[2][hs+6]:0;W.rigidOffset=r[0]=="HEROBOW"?slopport::affineMul(slopport::Affine{-1,0,0,0,0,-1,0,0,0,0,1,0},focusInv):fl=='x'?slopport::affineMul(slopport::Affine{1,0,0,0,0,-1,0,0,0,0,-1,0},focusInv):fl=='z'?slopport::affineMul(slopport::Affine{-1,0,0,0,0,-1,0,0,0,0,1,0},focusInv):focusInv;} /* step 392: "#focusx" / "#focusz" = sword turned 180 deg (test) */ /* step 298: bow turned 180 deg in the left hand, so that the drawn string meets the right hand (it was held back to front) */ __android_log_print(ANDROID_LOG_INFO,"SlopPort","grip %s focus %d",r[1].c_str(),int(haveFocus));}else if(hs!=std::string::npos){float rx=0,ry=0,rz=0;std::sscanf(bn.c_str()+hs+1,"%f,%f,%f",&rx,&ry,&rz);bn=bn.substr(0,hs);const float d=3.14159265f/180.f;float cx=std::cos(rx*d),sx=std::sin(rx*d),cy=std::cos(ry*d),sy=std::sin(ry*d),cz=std::cos(rz*d),sz=std::sin(rz*d);
    slopport::Affine X{1,0,0,0,0,cx,-sx,0,0,sx,cx,0},Y{cy,0,sy,0,0,1,0,0,-sy,0,cy,0},Z{cz,-sz,0,0,sz,cz,0,0,0,0,1,0};W.rigidOffset=slopport::affineMul(Z,slopport::affineMul(Y,X));}W.rigidBone=bn;s.actorKinds.push_back(std::move(W));(r[0]=="HEROBOW"?s.heroBowKind:s.heroWeaponKind)=long(s.actorKinds.size()-1);
   __android_log_print(ANDROID_LOG_INFO,"SlopPort","hero weapon %s bone %s",r[1].c_str(),bn.c_str());}catch(const std::exception& e){__android_log_print(ANDROID_LOG_WARN,"SlopPort","hero weapon %s failed: %s",r[1].c_str(),e.what());}} /* step 272 */
 {std::map<std::string,size_t> weaponKind;for(auto& sp:loaded.spawns){for(const auto& r:s.weaponRules){if(r[0]=="HERO"||r[0]=="HEROBOW"||r[0]=="PROJECTILE"||sp.definition.find(r[0])==std::string::npos)continue;auto f=weaponKind.find(r[1]+"@"+r[2]);
   if(f==weaponKind.end()){try{auto mesh=slopport::loadStaticMesh(graphics,r[1]);bool haveFocus=false;slopport::Affine focusInv{1,0,0,0,0,1,0,0,0,0,1,0};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0xf0843d80u)continue;float R[9],P[3];std::memcpy(R,&mesh.dummyBytes[q+4],36);std::memcpy(P,&mesh.dummyBytes[q+40],12);
 /* step 289: weapon mesh dummy WEAPON_FOCUS_01 (name hash 0xf0843d80) = grip frame; offset = its inverse (R^T, -R^T P) */
 for(int rr=0;rr<3;++rr){for(int cc=0;cc<3;++cc)focusInv[rr*4+cc]=R[cc*3+rr];focusInv[rr*4+3]=-(R[0*3+rr]*P[0]+R[1*3+rr]*P[1]+R[2*3+rr]*P[2]);}haveFocus=true;break;}(void)haveFocus;(void)focusInv;bool hasShot=false;std::array<float,3> shotPos{};for(size_t q=0;q+56<=mesh.dummyBytes.size();q+=56){uint32_t h;std::memcpy(&h,&mesh.dummyBytes[q],4);if(h!=0x43681cee)continue;std::memcpy(shotPos.data(),&mesh.dummyBytes[q+40],12);hasShot=true;break;}(void)hasShot;{auto hx=[](const std::vector<uint8_t>& v){static const char* H="0123456789abcdef";std::string o;for(size_t q=0;q<v.size()&&q<600;++q){o+=H[v[q]>>4];o+=H[v[q]&15];}return o;};__android_log_print(ANDROID_LOG_INFO,"SlopPort","grip %s helpers=%s dummies=%s names=%s",r[1].c_str(),hx(mesh.helperBytes).c_str(),hx(mesh.dummyBytes).c_str(),hx(mesh.nameBytes).c_str());} /* step 289 */for(auto& p:mesh.primitives){size_t n=p.positions.size()/3;p.joints.assign(n*4,0);p.weights.assign(n*4,0.f);for(size_t k=0;k<n;++k)p.weights[k*4]=1.f;}
     std::string bones;if(sp.kind<loaded.kinds.size()){const auto& om=s.batch->assets[base+loaded.kinds[sp.kind].meshIndex];for(const auto& b:om.bones){std::string u=b.name;for(auto& c:u)c=char(std::toupper((unsigned char)c));if(u.find("HAND")!=std::string::npos||u.find("WEAPON")!=std::string::npos||u.find("SWORD")!=std::string::npos)bones+=b.name+"|";}}
     __android_log_print(ANDROID_LOG_INFO,"SlopPort","weapon %s on %s bone %s; owner hand/weapon bones: %s",r[1].c_str(),sp.definition.c_str(),r[2].c_str(),bones.c_str());
     s.batch->assets.push_back(std::move(mesh));Scene::ActorKind W;W.asset=s.batch->assets.size()-1;W.name=sp.definition+"/"+r[1];{std::string bn=r[2];size_t hs=bn.find('#');if(hs!=std::string::npos&&bn.compare(hs,6,"#focus")==0){bn=bn.substr(0,hs);if(haveFocus)W.rigidOffset=focusInv;__android_log_print(ANDROID_LOG_INFO,"SlopPort","grip %s focus %d",r[1].c_str(),int(haveFocus));}else if(hs!=std::string::npos){float rx=0,ry=0,rz=0;std::sscanf(bn.c_str()+hs+1,"%f,%f,%f",&rx,&ry,&rz);bn=bn.substr(0,hs);const float d=3.14159265f/180.f;float cx=std::cos(rx*d),sx=std::sin(rx*d),cy=std::cos(ry*d),sy=std::sin(ry*d),cz=std::cos(rz*d),sz=std::sin(rz*d);
      slopport::Affine X{1,0,0,0,0,cx,-sx,0,0,sx,cx,0},Y{cy,0,sy,0,0,1,0,0,-sy,0,cy,0},Z{cz,-sz,0,0,sz,cz,0,0,0,0,1,0};W.rigidOffset=slopport::affineMul(Z,slopport::affineMul(Y,X));}W.rigidBone=bn;W.hasShot=hasShot;W.shotPos=shotPos;} /* step 270: "BONE#rx,ry,rz" degrees */s.actorKinds.push_back(std::move(W));f=weaponKind.emplace(r[1]+"@"+r[2],s.actorKinds.size()-1).first;}
    catch(const std::exception& e){__android_log_print(ANDROID_LOG_WARN,"SlopPort","weapon %s failed: %s",r[1].c_str(),e.what());weaponKind.emplace(r[1]+"@"+r[2],size_t(-1));continue;}}
   if(f->second!=size_t(-1))sp.extraKinds.push_back(f->second);break;}}}
 o<<"],\"lod1_kinds\":"<<lod1<<",\"cloth_kinds\":"<<clothKinds<<",\"skipped\":"<<loaded.skipped.size()<<",\"skip_reasons\":[";for(size_t i=0;i<loaded.skipped.size()&&i<16;++i){std::string r=loaded.skipped[i].first+": "+loaded.skipped[i].second;for(auto& c:r)if(!(std::isalnum((unsigned char)c)||c==32||c==58||c==95||c==45))c=46;o<<(i?",":"")<<"\""<<r<<"\"";}o<<"]}"; /* step 217 */s.actorSpawns=std::move(loaded.spawns);++s.runtimeRevision;s.applyWorldSections();return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-29 (step 28): minimal NPC interaction. nearestActor = closest placed creature within maxDist (2D, metres);
// faceActor turns that creature's placement toward a point (keeps position and its own scale). Not engine dialogue/AI.
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_nearestActor(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat maxDist){try{
 if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(maxDist)||maxDist<=0)throw std::runtime_error("Invalid actor query");auto& s=scene(h);int best=-1;float bd=maxDist*maxDist;
 for(size_t i=0;i<s.actorSpawns.size();++i){if(s.actorSpawns[i].door>=0||s.actorSpawns[i].hidden||s.actorSpawns[i].limbo||!s.actorSpawns[i].sectionActive||s.actorSpawns[i].script.rfind("GHOSTSW_",0)==0||s.actorSpawns[i].script.rfind("BEAST_",0)==0)continue;float dx=s.actorSpawns[i].model[12]-x,dy=s.actorSpawns[i].model[13]-y,d=dx*dx+dy*dy;if(d<bd){bd=d;best=int(i);}}return best;
 }catch(const std::exception& e){fail(env,e);return -1;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_actorName(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||s.actorSpawns[size_t(i)].kind>=s.actorKinds.size())throw std::runtime_error("Invalid actor index");return env->NewStringUTF(s.actorKinds[s.actorSpawns[size_t(i)].kind].name.c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-11-30 (step 40): the spawn's .tng ScriptName ("" when none).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_actorScript(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");return env->NewStringUTF(s.actorSpawns[size_t(i)].script.c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_actorUid(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");return env->NewStringUTF(s.actorSpawns[size_t(i)].uid.c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_actorIndexByUid(JNIEnv* env,jclass,jlong h,jstring uid){try{auto& s=scene(h);
 if(!uid||env->GetStringUTFLength(uid)==0||env->GetStringUTFLength(uid)>256)throw std::runtime_error("Invalid actor UID");
 auto raw=env->GetStringUTFChars(uid,nullptr);if(!raw)throw std::runtime_error("Cannot read actor UID");std::string wanted(raw);env->ReleaseStringUTFChars(uid,raw);
 jint found=-1;for(size_t i=0;i<s.actorSpawns.size();++i)if(s.actorSpawns[i].uid==wanted){if(found>=0)throw std::runtime_error("Ambiguous actor UID");found=jint(i);}return found;
 }catch(const std::exception& e){fail(env,e);return -1;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_faceActor(JNIEnv* env,jclass,jlong h,jint i,jfloat x,jfloat y){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Invalid actor face");auto& m=s.actorSpawns[size_t(i)].model;
 float dx=x-m[12],dy=y-m[13],d=std::sqrt(dx*dx+dy*dy);if(d<1e-3f)return;float sc=std::sqrt(m[0]*m[0]+m[1]*m[1]+m[2]*m[2]);if(!(sc>0))sc=1;
 auto& actor=s.actorSpawns[size_t(i)];const float scale=actor.placementKnown?actor.placementScale:slopport::coordinates::modelScale(1,sc*100.f);
 slopport::setCreaturePlacement(actor,{m[12],m[13],m[14]},{0,0,1,dx/d,dy/d,0},scale);++s.runtimeRevision;
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_weaponShotPoint(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);auto f=s.shotPoints.find(size_t(i));if(f==s.shotPoints.end())return nullptr;auto out=env->NewFloatArray(3);if(out)env->SetFloatArrayRegion(out,0,3,f->second.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}} /* step 290 */
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_actorPosition(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");const auto& sp=s.actorSpawns[size_t(i)];const auto& m=sp.model;float v[5]={m[12],m[13],m[14],sp.placementKnown?sp.placementRhs[3]:0.f,sp.placementKnown?sp.placementRhs[4]:0.f};auto out=env->NewFloatArray(5);if(out)env->SetFloatArrayRegion(out,0,5,v);return out; /* step 308: 3,4 = where it faces */
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-12-06 (step 114): x,y of every actor spawn (NaN,NaN when hidden) in one call, for NPC local avoidance.
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_actorPositions(JNIEnv* env,jclass,jlong h){try{auto& s=scene(h);
 std::vector<float> v;v.reserve(s.actorSpawns.size()*2);for(const auto& sp:s.actorSpawns){bool hid=sp.hidden||!sp.sectionActive;v.push_back(hid?NAN:sp.model[12]);v.push_back(hid?NAN:sp.model[13]);}
 auto out=env->NewFloatArray(jsize(v.size()));if(out&&!v.empty())env->SetFloatArrayRegion(out,0,jsize(v.size()),v.data());return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

static slopport::CreatureSpawn& loadedCreature(Scene& s,jint i){
 if(i<0||size_t(i)>=s.actorSpawns.size()||s.actorSpawns[size_t(i)].door>=0)throw std::runtime_error("Expected loaded creature");return s.actorSpawns[size_t(i)];
}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_actorDefinition(JNIEnv* env,jclass,jlong h,jint i){try{return env->NewStringUTF(loadedCreature(scene(h),i).definition.c_str());}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_actorPlacement(JNIEnv* env,jclass,jlong h,jint i){try{
 const auto& actor=loadedCreature(scene(h),i);if(!actor.placementKnown)return nullptr;
 float values[10]={actor.model[12],actor.model[13],actor.model[14],0,0,0,0,0,0,actor.placementScale};std::copy(actor.placementRhs.begin(),actor.placementRhs.end(),values+3);
 auto result=env->NewFloatArray(10);if(result)env->SetFloatArrayRegion(result,0,10,values);return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorPlacement(JNIEnv* env,jclass,jlong h,jint i,jfloatArray input){try{
 auto& s=scene(h);auto& actor=loadedCreature(s,i);if(!input||env->GetArrayLength(input)!=10)throw std::runtime_error("Creature placement shape");
 float values[10];env->GetFloatArrayRegion(input,0,10,values);if(env->ExceptionCheck())return;
 slopport::CutsceneRhs rhs;std::copy_n(values+3,6,rhs.begin());auto next=actor;slopport::setCreaturePlacement(next,{values[0],values[1],values[2]},rhs,values[9]);
 if(!actor.placementKnown||std::memcmp(actor.model.data(),next.model.data(),sizeof(float)*16)||std::memcmp(actor.placementRhs.data(),rhs.data(),sizeof(float)*6)||actor.placementScale!=values[9]){actor=std::move(next);++s.runtimeRevision;}
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_relocateActor(JNIEnv* env,jclass,jlong h,jint i,jfloat x,jfloat y,jfloat z,jfloat yaw){try{
 auto& s=scene(h);auto& actor=loadedCreature(s,i);if(!actor.placementKnown||!std::isfinite(yaw))throw std::runtime_error("Known creature placement and finite yaw required");
 auto angles=slopport::cutsceneAngles(actor.placementRhs);auto rhs=actor.placementRhs;if(angles[0]!=yaw){angles[0]=yaw;rhs=slopport::cutsceneFacing(angles);}
 auto next=actor;slopport::setCreaturePlacement(next,{x,y,z},rhs,actor.placementScale);
 if(std::memcmp(actor.model.data(),next.model.data(),sizeof(float)*16)||std::memcmp(actor.placementRhs.data(),next.placementRhs.data(),sizeof(float)*6)){actor=std::move(next);++s.runtimeRevision;}
 }catch(const std::exception& e){fail(env,e);}}
// Detached metadata of the current loaded representation. Visibility is not
// existence. Door proxies share the batch UID and must not create ambiguity.
static std::string cameraQuery(JNIEnv* env,jstring value){if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid camera query");const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Camera query failed");std::string text(raw);env->ReleaseStringUTFChars(value,raw);for(unsigned char c:text)if(c<32||c>126)throw std::runtime_error("Camera query must be ASCII");return text;}
static jobject cameraRecord(JNIEnv* env,const slopport::PlacementRecord& record,const slopport::coordinates::Vec3& origin){
 auto decoded=slopport::decodeScriptedCameraPoint(record,origin);auto stringClass=env->FindClass("java/lang/String");if(!stringClass)return nullptr;auto names=env->NewObjectArray(4,stringClass,nullptr);env->DeleteLocalRef(stringClass);auto values=env->NewFloatArray(38);if(!names||!values)return nullptr;
 const std::string* fields[]={&record.uid,&record.script,&record.definition,&record.section};for(jsize i=0;i<4;++i){auto text=env->NewStringUTF(fields[i]->c_str());if(!text)return nullptr;env->SetObjectArrayElement(names,i,text);env->DeleteLocalRef(text);}env->SetFloatArrayRegion(values,0,38,decoded.values.data());if(env->ExceptionCheck())return nullptr;
 auto cls=env->FindClass("org/slopport/fable/NativeScriptedCameraPoint");if(!cls)return nullptr;auto ctor=env->GetMethodID(cls,"<init>","([Ljava/lang/String;[FI)V");if(!ctor)return nullptr;auto result=env->NewObject(cls,ctor,names,values,jint(decoded.flags));env->DeleteLocalRef(names);env->DeleteLocalRef(values);env->DeleteLocalRef(cls);return result;
}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeScriptedCameraPoint_inspect(JNIEnv* env,jclass,jbyteArray bytes,jfloatArray mapOrigin,jstring uid){try{
 if(!bytes||!mapOrigin||env->GetArrayLength(bytes)>8*1024*1024||env->GetArrayLength(mapOrigin)!=3)throw std::runtime_error("Invalid camera source input");slopport::coordinates::Vec3 origin;env->GetFloatArrayRegion(mapOrigin,0,3,origin.data());slopport::coordinates::finite(origin);const auto wanted=cameraQuery(env,uid);std::vector<uint8_t> source(size_t(env->GetArrayLength(bytes)));if(!source.empty())env->GetByteArrayRegion(bytes,0,jsize(source.size()),reinterpret_cast<jbyte*>(source.data()));if(env->ExceptionCheck())return nullptr;
 for(const auto& record:slopport::parsePlacements(source))if(record.uid==wanted)return record.scriptedCamera?cameraRecord(env,record,origin):nullptr;return nullptr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeScene_scriptedCameraPoint(JNIEnv* env,jclass,jlong h,jstring query,jboolean byUid){try{
 const auto& s=scene(h);if(!s.batch||!s.batch->sourceRecordsKnown)throw std::runtime_error("Full population source coverage required for camera query");auto wanted=cameraQuery(env,query);if(wanted.empty())return nullptr;
 const slopport::PlacedStaticBatch::SourceRecord* found=nullptr;
 for(const auto& source:s.batch->sourceRecords){const auto& record=source.record;if((byUid?record.uid:record.script)==wanted&&s.sectionActive(record.section)){if(found)throw std::runtime_error("Ambiguous source camera query");found=&source;}}
 if(!byUid&&found)for(const auto& actor:s.actorSpawns)if(actor.script==wanted&&actor.uid!=found->record.uid&&s.sectionActive(actor.section))throw std::runtime_error("Ambiguous runtime/source camera name");
 return found&&found->record.scriptedCamera?cameraRecord(env,found->record,found->origin):nullptr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-12-08 (step 144): CAMERA_POINT_SCRIPTED_SPLINE by ScriptName in an active section.
// Returns {worldX,worldY,worldZ,timeToPlay,n, n x (posX,posY,posZ,lookX,lookY,lookZ,duration,pause)} or null. Key positions are offsets from the thing.
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_splineCamera(JNIEnv* env,jclass,jlong h,jstring query){try{
 const auto& s=scene(h);if(!s.batch)return nullptr;auto wanted=cameraQuery(env,query);if(wanted.empty())return nullptr;
 for(const auto& source:s.batch->sourceRecords){const auto& r=source.record;if(r.script!=wanted||!s.sectionActive(r.section)||r.splineFields.empty())continue;
  auto get=[&](const std::string& k)->std::string{auto f=r.splineFields.find(k);return f==r.splineFields.end()?std::string():f->second;};
  auto vec=[&](const std::string& k,float* out){auto v=get(k);auto a=v.find('('),b=v.find(')');if(a==std::string::npos||b==std::string::npos)throw std::runtime_error("Bad spline vector "+k);if(std::sscanf(v.substr(a+1,b-a-1).c_str(),"%f,%f,%f",out,out+1,out+2)!=3)throw std::runtime_error("Bad spline vector "+k);};
  int n=std::atoi(get("NumKeyCameras").c_str());if(n<1||n>64)throw std::runtime_error("Bad spline key count");
  auto w=slopport::coordinates::localToWorld(source.origin,r.position);std::vector<float> out={w[0],w[1],w[2],float(std::atof(get("TimeToPlay").c_str())),float(n)};
  for(int i=0;i<n;++i){auto p="KeyCameras["+std::to_string(i)+"].";float v[6];vec(p+"Position",v);vec(p+"LookDirection",v+3);for(float x:v)out.push_back(x);out.push_back(float(std::atof(get(p+"Duration").c_str())));out.push_back(float(std::atof(get(p+"PauseTime").c_str())));}
  auto arr=env->NewFloatArray(jsize(out.size()));if(arr)env->SetFloatArrayRegion(arr,0,jsize(out.size()),out.data());return arr;}
 return nullptr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_loadedScriptNameAbsent(JNIEnv* env,jclass,jlong h,jstring value){try{
 const auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid source name query");
 const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)return false;std::string name(raw);env->ReleaseStringUTFChars(value,raw);for(unsigned char c:name)if(c<32||c>126)throw std::runtime_error("Source name must be ASCII");
 if(!s.batch||!s.batch->sourceRecordsKnown)return false;
 for(const auto& source:s.batch->sourceRecords)if(source.record.script==name&&s.sectionActive(source.record.section))return false;
 for(const auto& actor:s.actorSpawns)if(actor.script==name&&s.sectionActive(actor.section))return false;
 return true;
 }catch(const std::exception& e){fail(env,e);return false;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_findLoadedThing(JNIEnv* env,jclass,jlong h,jstring value){try{
 auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid loaded thing name");
 const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)return nullptr;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 for(unsigned char c:name)if(c<32||c>126)throw std::runtime_error("Loaded thing name must be ASCII");
 if(name.empty())return nullptr;
 std::string uid,script,definition,section,kind;slopport::coordinates::Vec3 position{};const slopport::PlacementRecord* marker=nullptr;
 auto accept=[&](const std::string& id,const std::string& sc,const std::string& def,const std::string& sec,const std::string& type,const slopport::coordinates::Vec3& pos,const slopport::PlacementRecord* rhs){
  if(sc!=name||!s.sectionActive(sec))return;
  if(id.empty())throw std::runtime_error("Missing loaded thing UID");
  if(!uid.empty()){if(uid==id&&script==sc&&definition==def&&section==sec&&kind=="door"&&type=="object")return;throw std::runtime_error("Ambiguous loaded thing name");}
  uid=id;script=sc;definition=def;section=sec;kind=type;position=pos;marker=rhs;
 };
 for(const auto& actor:s.actorSpawns)accept(actor.uid,actor.script,actor.definition,actor.section,actor.door<0?"creature":"door",{actor.model[12],actor.model[13],actor.model[14]},nullptr);
 if(s.batch){
  for(const auto& m:s.batch->markers)accept(m.record.uid,m.record.script,m.record.definition,m.record.section,"marker",m.position,m.record.oriented?&m.record:nullptr);
  for(const auto& in:s.batch->instances)accept(in.record.uid,in.record.script,in.record.definition,in.record.section,"object",{in.model[12],in.model[13],in.model[14]},nullptr);
 }
 if(uid.empty())return nullptr;std::ostringstream out;out.precision(std::numeric_limits<float>::max_digits10);
 auto text=slopport::placementJsonString;
 out<<"{\"uid\":"<<text(uid)<<",\"script\":"<<text(script)<<",\"definition\":"<<text(definition)<<",\"section\":"<<text(section)<<",\"kind\":"<<text(kind)<<",\"position\":["<<position[0]<<','<<position[1]<<','<<position[2]<<"],\"marker_rhs\":";
 if(marker){out<<'[';for(size_t i=0;i<6;++i){if(i)out<<',';out<<(i<3?marker->up[i]:marker->forward[i-3]);}out<<']';}else out<<"null";
 out<<'}';return env->NewStringUTF(out.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_loadedCreatureUids(JNIEnv* env,jclass,jlong h,jboolean includeLimbo){try{
 const auto& s=scene(h);std::vector<std::string> ids;std::set<std::string> seen;
 for(const auto& actor:s.actorSpawns)if(actor.door<0&&s.sectionActive(actor.section)&&(includeLimbo||!actor.limbo)){
  if(actor.uid.empty()||!seen.insert(actor.uid).second)throw std::runtime_error("Ambiguous loaded creature UID");ids.push_back(actor.uid);
 }
 auto cls=env->FindClass("java/lang/String");if(!cls)return nullptr;auto result=env->NewObjectArray(jsize(ids.size()),cls,nullptr);env->DeleteLocalRef(cls);if(!result)return nullptr;
 for(size_t i=0;i<ids.size();++i){auto id=env->NewStringUTF(ids[i].c_str());if(!id)return nullptr;env->SetObjectArrayElement(result,jsize(i),id);env->DeleteLocalRef(id);if(env->ExceptionCheck())return nullptr;}return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_actorDrawable(JNIEnv* env,jclass,jlong h,jint i){try{return loadedCreature(scene(h),i).drawable;}catch(const std::exception& e){fail(env,e);return false;}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_actorLimbo(JNIEnv* env,jclass,jlong h,jint i){try{return loadedCreature(scene(h),i).limbo;}catch(const std::exception& e){fail(env,e);return false;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorDrawable(JNIEnv* env,jclass,jlong h,jint i,jboolean value){try{auto& s=scene(h);auto& actor=loadedCreature(s,i);bool v=value!=0;if(actor.drawable!=v){actor.drawable=v;++s.runtimeRevision;}}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorLimbo(JNIEnv* env,jclass,jlong h,jint i,jboolean value){try{auto& s=scene(h);auto& actor=loadedCreature(s,i);bool v=value!=0;if(actor.limbo!=v){actor.limbo=v;++s.runtimeRevision;}}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_actorModel(JNIEnv* env,jclass,jlong h,jint i){try{const auto& actor=loadedCreature(scene(h),i);auto out=env->NewFloatArray(16);if(out)env->SetFloatArrayRegion(out,0,16,actor.model.data());return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorModel(JNIEnv* env,jclass,jlong h,jint i,jfloatArray values){try{
 auto& s=scene(h);auto& actor=loadedCreature(s,i);if(!values||env->GetArrayLength(values)!=16)throw std::runtime_error("Creature transform shape");
 slopport::coordinates::Mat4 model;env->GetFloatArrayRegion(values,0,16,model.data());if(env->ExceptionCheck())return;
 for(float value:model)if(!std::isfinite(value))throw std::runtime_error("Nonfinite creature transform");
 if(model[3]!=0||model[7]!=0||model[11]!=0||model[15]!=1)throw std::runtime_error("Invalid creature affine transform");
 if(std::memcmp(actor.model.data(),model.data(),sizeof(float)*16)!=0){slopport::assignCreatureModel(actor,model);++s.runtimeRevision;}
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeScene_creatureState(JNIEnv* env,jclass,jlong h){try{
 const auto& s=scene(h);std::vector<const slopport::CreatureSpawn*> actors;std::set<std::string> seen;
 for(const auto& actor:s.actorSpawns)if(actor.door<0){if(actor.uid.empty()||!seen.insert(actor.uid).second)throw std::runtime_error("Ambiguous creature UID");actors.push_back(&actor);}
 if(actors.size()>4096)throw std::runtime_error("Creature state count limit");const jsize count=jsize(actors.size());
 auto stringClass=env->FindClass("java/lang/String");if(!stringClass)return nullptr;
 auto ids=env->NewObjectArray(count,stringClass,nullptr);env->DeleteLocalRef(stringClass);auto models=env->NewFloatArray(count*16);
 auto drawable=env->NewBooleanArray(count),limbo=env->NewBooleanArray(count),hidden=env->NewBooleanArray(count);if(!ids||!models||!drawable||!limbo||!hidden)return nullptr;
 auto physics=env->NewFloatArray(count*7);auto physicsKnown=env->NewBooleanArray(count);if(!physics||!physicsKnown)return nullptr;
 for(jsize i=0;i<count;++i){const auto& actor=*actors[size_t(i)];auto uid=env->NewStringUTF(actor.uid.c_str());if(!uid)return nullptr;env->SetObjectArrayElement(ids,i,uid);env->DeleteLocalRef(uid);env->SetFloatArrayRegion(models,i*16,16,actor.model.data());
  jboolean d=actor.drawable,l=actor.limbo,v=actor.hidden;env->SetBooleanArrayRegion(drawable,i,1,&d);env->SetBooleanArrayRegion(limbo,i,1,&l);env->SetBooleanArrayRegion(hidden,i,1,&v);if(env->ExceptionCheck())return nullptr;}
 for(jsize i=0;i<count;++i){const auto& actor=*actors[size_t(i)];jboolean known=actor.placementKnown;env->SetBooleanArrayRegion(physicsKnown,i,1,&known);if(known){env->SetFloatArrayRegion(physics,i*7,6,actor.placementRhs.data());env->SetFloatArrayRegion(physics,i*7+6,1,&actor.placementScale);}if(env->ExceptionCheck())return nullptr;}
 auto cls=env->FindClass("org/slopport/fable/NativeCreatureState");if(!cls)return nullptr;auto ctor=env->GetMethodID(cls,"<init>","([Ljava/lang/String;[F[Z[Z[Z[F[Z)V");if(!ctor)return nullptr;
 auto result=env->NewObject(cls,ctor,ids,models,drawable,limbo,hidden,physics,physicsKnown);
 for(jobject value:{static_cast<jobject>(ids),static_cast<jobject>(models),static_cast<jobject>(drawable),static_cast<jobject>(limbo),static_cast<jobject>(hidden),static_cast<jobject>(physics),static_cast<jobject>(physicsKnown),static_cast<jobject>(cls)})env->DeleteLocalRef(value);return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-29 (step 29): build triangle collision from the loaded static batch (call on the loader thread).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_buildWalkCollision(JNIEnv* env,jclass,jlong h){try{auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load the population before collision");
 auto t0=std::chrono::steady_clock::now();auto w=std::make_unique<slopport::WalkCollision>(slopport::buildWalkCollision(*s.batch));double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count();
 for(const auto& actor:s.actorSpawns)if(actor.door>=0&&size_t(actor.door)>=w->off.size())
  throw std::runtime_error("Inconsistent door collision binding");
 s.applySectionCollision(*w);
 std::ostringstream o;o<<"{\"triangles\":"<<w->triangles()<<",\"cells\":"<<w->grid.size()<<",\"ms\":"<<long(ms)<<"}";s.walk=std::move(w);return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-12-06 (step 99): occupancy grid for NPC path search. Cell (i,j) centre = (x0+(i+.5)*cell, y0+(j+.5)*cell); 1 = blocked
// (collision triangles / boxes at the terrain height, or no terrain). Same blocked test as collideMove; one JNI call per plan.
extern "C" JNIEXPORT jbyteArray JNICALL Java_org_slopport_fable_NativeScene_blockedGrid(JNIEnv* env,jclass c,jlong h,jfloat x0,jfloat y0,jfloat cell,jint w,jint hgt,jfloat radius){try{
 if(w<=0||hgt<=0||w*hgt>200000||!(cell>0))throw std::runtime_error("Bad grid");auto& s=scene(h);std::vector<jbyte> out(size_t(w)*size_t(hgt),0);
 for(int j=0;j<hgt;++j)for(int i=0;i<w;++i){float x=x0+(i+.5f)*cell,y=y0+(j+.5f)*cell;float g=Java_org_slopport_fable_NativeScene_groundHeight(env,c,h,x,y);if(env->ExceptionCheck())return nullptr;
  bool b=std::isnan(g);if(!b){if(s.walk)b=s.walk->blocked(x,y,g,radius);else if(s.batch)b=blockedAt(collidersFor(*s.batch),x,y,g,radius);}out[size_t(j)*size_t(w)+size_t(i)]=b?1:0;}
 auto arr=env->NewByteArray(jsize(out.size()));if(arr)env->SetByteArrayRegion(arr,0,jsize(out.size()),out.data());return arr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Claude 2026-12-06 (step 119): fingerprint of the dynamic collision state (FNV-1a over walk->off: open doors, broken barrels,
// inactive sections) so Java can drop cached blockedGrid cells when anything changes. 0 when no triangle collision is built.
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeScene_collisionRevision(JNIEnv* env,jclass,jlong h){try{auto& s=scene(h);
 if(!s.walk)return 0;uint64_t f=1469598103934665603ull;for(char c:s.walk->off){f^=uint8_t(c);f*=1099511628211ull;}f^=s.walk->off.size();return jlong(f);
 }catch(const std::exception& e){fail(env,e);return 0;}}
// Ground under the feet: max(terrain, walkable object surface no higher than feet+STEP). NaN outside terrain.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_surfaceHeight(JNIEnv* env,jclass c,jlong h,jfloat x,jfloat y,jfloat feet){try{
 float g=Java_org_slopport_fable_NativeScene_groundHeight(env,c,h,x,y);if(env->ExceptionCheck()||std::isnan(g))return g;auto& s=scene(h);
 if(s.walk&&std::isfinite(feet)){float o=s.walk->surface(x,y,feet);
  /* step 427: never below the floor of a house: a teleport or a spawn puts the feet on the terrain under the raised floor (0.8-0.97 m in most houses) */
  if(s.batch)for(const auto& i:s.batch->instances){if(i.inner<0)continue;const auto& a=s.batch->assets[size_t(i.inner)];const auto& m=i.model;float d[2]={x-m[12],y-m[13]};bool in=true;float l=0;
   for(int k=0;k<2&&in;++k){float p=m[k*4],q=m[k*4+1];l=p*p+q*q;float v=l>0?(d[0]*p+d[1]*q)/l:0,edge=l>0?0.6f/std::sqrt(l):0;if(v<a.minimum[k]+edge||v>a.maximum[k]-edge)in=false;}
   if(!in)continue;float floor=m[14]+a.minimum[2]*std::sqrt(l);if(feet<floor-0.2f&&feet>floor-1.2f){float up=s.walk->surface(x,y,floor-0.3f);if(up>o)o=up;}}
  if(o>g)return o;}return g;
 }catch(const std::exception& e){fail(env,e);return NAN;}}

// Claude 2026-11-30 (step 31): doors. Batch instances whose mesh is a skinned *DOOR* mesh (e.g. MESH_VILLAGE_DOOR_TYPE_01) are
// taken out of the baked 64 m cells and drawn as skinned spawns with ANIM_<name>_OPEN (MESH_ -> ANIM_, + "_OPEN"; the clip's
// first frame is the closed pose). Opening plays it forward, closing backward. Their collision triangles (closed pose) are
// switched off while open. Call after loadCreatures (which replaces the spawn list) and before the first frame.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadDoors(JNIEnv* env,jclass,jlong h,jint bf){try{auto& s=scene(h);if(!s.batch)throw std::runtime_error("Load the population before doors");
 int copy=dup(bf);if(copy<0)throw std::runtime_error("Invalid door descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open door descriptor");}std::unique_ptr<FILE,decltype(&fclose)> owned(file,fclose);slopport::Input graphics(file);
 s.batchHidden.assign(s.batch->instances.size(),0);std::map<size_t,long> kindOf;std::map<std::string,int> perMesh;size_t doors=0;std::ostringstream fails;
 for(size_t i=0;i<s.batch->instances.size();++i){const auto& in=s.batch->instances[i];const auto& mesh=s.batch->assets.at(in.asset);
  const auto& clips=slopport::doorClips();auto listed=clips.find(in.record.definition); /* step 440: every object with a CDoorDef, clip from its CAppearanceDef (gates, bars) */
  if((mesh.name.find("DOOR")==std::string::npos&&listed==clips.end())||mesh.bones.empty()||mesh.bones.size()>80)continue;
  auto k=kindOf.find(in.asset);if(k==kindOf.end()){long kind=-1;std::string clip=mesh.name;if(clip.rfind("MESH_",0)==0)clip="ANIM_"+clip.substr(5);clip+="_OPEN";/* step 438 bug hunt: the cage door clip has another name than its mesh (graphics.big) */if(mesh.name=="MESH_BANDIT_CAGE_DOOR_01")clip="ANIM_BANDIT_CAMP_CAGE_DOOR_OPEN_01";if(listed!=clips.end())clip=listed->second;
   try{
    // Both naming layouts occur in the supplied bank. Resolve existence before
    // decoding so a corrupt primary clip is not hidden by a fallback.
    try{(void)slopport::meshEntry(graphics,clip);}catch(const std::exception&){
     std::string base=mesh.name.substr(5);auto tail=base.rfind('_');
     if(mesh.name.rfind("MESH_",0)!=0||tail==std::string::npos||tail+1==base.size()||
        base.find_first_not_of("0123456789",tail+1)!=std::string::npos)throw;
     clip="ANIM_"+base.substr(0,tail)+"_OPEN"+base.substr(tail);
     (void)slopport::meshEntry(graphics,clip);
    }
    Scene::ActorKind K;K.asset=in.asset;K.name=mesh.name.find("DOOR")==std::string::npos?mesh.name+"_DOOR":mesh.name; /* the Java side knows doors by this word */K.anim=slopport::loadAnimation(graphics,clip);K.anim->cyclic=false; /* flagged cyclic in the file, but sampling it cyclically blends the last frame back into the closed pose */K.binding=slopport::bindAnimation(mesh,*K.anim);s.actorKinds.push_back(std::move(K));kind=long(s.actorKinds.size()-1);}
   catch(const std::exception& e){fails<<(fails.tellp()>0?";":"")<<clip<<": "<<e.what();}k=kindOf.emplace(in.asset,kind).first;}
  if(k->second<0)continue;slopport::CreatureSpawn sp;sp.kind=size_t(k->second);sp.model=in.model;sp.door=long(i);sp.section=in.record.section;sp.uid=in.record.uid;sp.sectionActive=s.sectionActive(sp.section);sp.doorDur=s.actorKinds[size_t(k->second)].anim->duration;
  auto c=slopport::coordinates::apply(in.model,{(mesh.minimum[0]+mesh.maximum[0])*.5f,(mesh.minimum[1]+mesh.maximum[1])*.5f,(mesh.minimum[2]+mesh.maximum[2])*.5f});sp.cx=c[0];sp.cy=c[1];
  sp.script=in.record.script;sp.definition=in.record.definition;
  if(in.record.doorOpen){sp.open=true;sp.doorStart=-1e6f;if(s.walk&&i<s.walk->off.size())s.walk->off[i]=1;} /* step 440: open from the start */
  s.actorSpawns.push_back(std::move(sp));s.batchHidden[i]=1;++doors;++perMesh[mesh.name];}
 s.batchDirty=true;std::ostringstream o;o<<"{\"doors\":"<<doors<<",\"meshes\":{";bool first=true;for(auto& m:perMesh){o<<(first?"":",")<<"\""<<m.first<<"\":"<<m.second;first=false;}
 std::string f=fails.str();for(auto& ch:f)if(ch=='"'||ch==92)ch='_';o<<"},\"failed\":\""<<f<<"\"}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_nearestDoor(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat maxDist){try{auto& s=scene(h);int best=-1;float bd=maxDist*maxDist;
 for(size_t i=0;i<s.actorSpawns.size();++i){const auto& sp=s.actorSpawns[i];if(sp.door<0||!sp.sectionActive||sp.hidden||sp.limbo)continue;float dx=sp.cx-x,dy=sp.cy-y,d=dx*dx+dy*dy;const auto& nm=s.actorKinds[sp.kind].name;if(nm.size()>5&&(nm.compare(nm.size()-5,5,"_DOOR")==0||nm.find("MAIN_DOORS")!=std::string::npos)){d=std::max(0.f,std::sqrt(d)-2.f);d*=d;} /* wide gates: 2 m more */if(d<bd){bd=d;best=int(i);}}return best;
 }catch(const std::exception& e){fail(env,e);return -1;}}
// Toggles a door spawn; returns the new state (true = open). Collision of the door instance follows immediately.
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_toggleDoor(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||s.actorSpawns[size_t(i)].door<0)throw std::runtime_error("Invalid door index");auto& sp=s.actorSpawns[size_t(i)];
 float now=Scene::clock(),e=std::max(0.f,now-sp.doorStart),d=sp.doorDur;float shown=sp.open?std::min(e,d):std::max(0.f,d-e); /* reverse mid-swing from the current pose */
 sp.open=!sp.open;sp.doorStart=sp.open?now-shown:now-(d-shown);if(s.walk&&size_t(sp.door)<s.walk->off.size())s.walk->off[size_t(sp.door)]=sp.open||!sp.sectionActive?1:0;return sp.open?JNI_TRUE:JNI_FALSE;
 }catch(const std::exception& e){fail(env,e);return JNI_FALSE;}}

// Explicit desired state for a uniquely named, loaded, active door. False means
// this loaded-world adapter cannot execute the target, not original missing-thing semantics.
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_setLoadedDoorOpen(JNIEnv* env,jclass,jlong h,jstring value,jboolean desired){try{
 auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid door script");
 auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)return JNI_FALSE;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 if(name.empty()||name=="HERO")return JNI_FALSE;
 slopport::CreatureSpawn* found=nullptr;
 for(auto& actor:s.actorSpawns)if(actor.script==name&&actor.sectionActive){if(found)throw std::runtime_error("Ambiguous loaded actor script");found=&actor;}
 if(!found||found->door<0)return JNI_FALSE;
 auto& sp=*found;const bool open=desired!=JNI_FALSE;
 if(sp.open!=open){float now=Scene::clock(),e=std::max(0.f,now-sp.doorStart),d=sp.doorDur;float shown=sp.open?std::min(e,d):std::max(0.f,d-e);
  sp.open=open;sp.doorStart=open?now-shown:now-(d-shown);
 }
 if(s.walk&&size_t(sp.door)<s.walk->off.size())s.walk->off[size_t(sp.door)]=sp.open||!sp.sectionActive?1:0;
 return JNI_TRUE;
 }catch(const std::exception& e){fail(env,e);return JNI_FALSE;}}

// Claude 2026-11-30 (step 32): game text (lang/<Language>/text.big). loadTextBank keeps its own dup of the descriptor.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadTextBank(JNIEnv* env,jclass,jlong h,jint fd){try{auto& s=scene(h);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid text descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open text descriptor");}
 std::unique_ptr<FILE,int(*)(FILE*)> owned(file,fclose);auto input=std::make_unique<slopport::Input>(file);auto bank=std::make_unique<slopport::TextBank>(*input);
 size_t lines=0,groups=0;for(const auto& e:bank->entries){if(e.type==0)++lines;else if(e.type==1)++groups;}
 s.text.reset();s.textInput.reset();s.textFile=std::move(owned);s.textInput=std::move(input);s.text=std::move(bank);
 std::ostringstream o;o<<"{\"entries\":"<<s.text->entries.size()<<",\"lines\":"<<lines<<",\"groups\":"<<groups<<"}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Lines of a text line/group name as "speaker\ttext" (UTF-8; Java NewStringUTF needs modified UTF-8, so built via byte[] -> String in Java).
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_textLines(JNIEnv* env,jclass,jlong h,jstring name){try{auto& s=scene(h);if(!s.text)throw std::runtime_error("Load the text bank first");
 if(!name||env->GetStringUTFLength(name)>512)throw std::runtime_error("Invalid text name");auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read text name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 auto lines=s.text->lines(wanted);jclass bytes=env->FindClass("[B");auto out=env->NewObjectArray(jsize(lines.size()),bytes,nullptr);if(!out)return nullptr;
 for(size_t i=0;i<lines.size();++i){std::string v=lines[i].name+"\t"+lines[i].speaker+"\t"+lines[i].text;auto b=env->NewByteArray(jsize(v.size()));if(!b)return nullptr;env->SetByteArrayRegion(b,0,jsize(v.size()),reinterpret_cast<const jbyte*>(v.data()));env->SetObjectArrayElement(out,jsize(i),b);env->DeleteLocalRef(b);}
 return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-30 (step 33): voice-over. loadVoices(snds.bin bytes, .lut descriptor) for one speech bank (Dialogue.lug lines).
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadVoices(JNIEnv* env,jclass,jlong h,jbyteArray snds,jint fd){try{auto& s=scene(h);
 if(!snds||env->GetArrayLength(snds)>4*1024*1024)throw std::runtime_error("Invalid snds.bin");std::vector<uint8_t> b(size_t(env->GetArrayLength(snds)));if(!b.empty())env->GetByteArrayRegion(snds,0,jsize(b.size()),reinterpret_cast<jbyte*>(b.data()));
 auto index=std::make_unique<slopport::SoundIndex>(b);int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid voice descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open voice descriptor");}
 std::unique_ptr<FILE,int(*)(FILE*)> owned(file,fclose);auto input=std::make_unique<slopport::Input>(file);auto bank=std::make_unique<slopport::VoiceBank>(*input);
 s.voices.reset();s.voiceInput.reset();s.voiceFile=std::move(owned);s.voiceInput=std::move(input);s.voices=std::move(bank);s.sounds=std::move(index);
 std::ostringstream o;o<<"{\"clips\":"<<s.voices->clips.size()<<",\"sounds\":"<<s.sounds->pairs.size()<<"}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// PCM16 mono 22050 Hz of a text line's voice clip, or null when the line has none.
extern "C" JNIEXPORT jshortArray JNICALL Java_org_slopport_fable_NativeScene_voiceClip(JNIEnv* env,jclass,jlong h,jstring name){try{auto& s=scene(h);if(!s.voices||!s.sounds)throw std::runtime_error("Load voices first");
 if(!name||env->GetStringUTFLength(name)>512)throw std::runtime_error("Invalid voice name");auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read voice name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 long id=s.sounds->find(wanted);const slopport::VoiceBank* bank=s.voices.get();if(id<0&&s.scriptSounds&&s.scriptVoices){id=s.scriptSounds->find(wanted);bank=s.scriptVoices.get();}if(id<0)return nullptr;auto pcm=bank->pcm(uint32_t(id));auto out=env->NewShortArray(jsize(pcm.size()));if(out)env->SetShortArrayRegion(out,0,jsize(pcm.size()),pcm.data());return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-30 (step 39): second speech bank for quest/script lines (SpeechBank "ScriptDialogue.lug"):
// scriptdialoguesnds.bin + ScriptDialogue.lut + dialogue.big bank LIPSYNC_ENGLISH_SCRIPT. voiceClip/speakActor fall back to it.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadScriptVoices(JNIEnv* env,jclass,jlong h,jbyteArray snds,jint fd,jint df){try{auto& s=scene(h);
 if(!snds||env->GetArrayLength(snds)>4*1024*1024)throw std::runtime_error("Invalid snds.bin");std::vector<uint8_t> b(size_t(env->GetArrayLength(snds)));if(!b.empty())env->GetByteArrayRegion(snds,0,jsize(b.size()),reinterpret_cast<jbyte*>(b.data()));
 auto index=std::make_unique<slopport::SoundIndex>(b);
 auto openFd=[](int d)->std::unique_ptr<FILE,int(*)(FILE*)>{int copy=dup(d);if(copy<0)throw std::runtime_error("Invalid script voice descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open script voice descriptor");}return {f,fclose};};
 auto vf=openFd(fd);auto vin=std::make_unique<slopport::Input>(vf.get());auto bank=std::make_unique<slopport::VoiceBank>(*vin);
 auto lf=openFd(df);auto lin=std::make_unique<slopport::Input>(lf.get());auto lips=std::make_unique<slopport::LipsyncBank>(*lin,"LIPSYNC_ENGLISH_SCRIPT");
 s.scriptVoices.reset();s.scriptLips.reset();s.scriptVoiceInput=std::move(vin);s.scriptVoiceFile=std::move(vf);s.scriptVoices=std::move(bank);s.scriptSounds=std::move(index);
 s.scriptLipInput=std::move(lin);s.scriptLipFile=std::move(lf);s.scriptLips=std::move(lips);
 std::ostringstream o;o<<"{\"clips\":"<<s.scriptVoices->clips.size()<<",\"sounds\":"<<s.scriptSounds->pairs.size()<<",\"lipsync\":"<<s.scriptLips->byId.size()<<"}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-30 (step 34): lipsync. Loads dialogue.big (LIPSYNC_ENGLISH_MAIN) and the villager viseme pose sets
// (ANIM_VILLAGER_{MALE,FEMALE}_PHONEME_{AH,EE,MM,OH,SZ,WW}); binds them to every NPC kind (set by FEMALE in the kind name).
// faceMask = the bones of the pose clips' own AMSK mask (step 337): the pose anims carry the whole body, only these bones take the pose.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_loadLipsync(JNIEnv* env,jclass,jlong h,jint df,jint gf){try{auto& s=scene(h);
 int copy=dup(df);if(copy<0)throw std::runtime_error("Invalid lipsync descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open lipsync descriptor");}
 std::unique_ptr<FILE,int(*)(FILE*)> owned(file,fclose);auto input=std::make_unique<slopport::Input>(file);auto bank=std::make_unique<slopport::LipsyncBank>(*input,"LIPSYNC_ENGLISH_MAIN");
 int gcopy=dup(gf);if(gcopy<0)throw std::runtime_error("Invalid graphics descriptor");FILE* gfile=fdopen(gcopy,"rb");if(!gfile){close(gcopy);throw std::runtime_error("Cannot open graphics descriptor");}std::unique_ptr<FILE,decltype(&fclose)> gown(gfile,fclose);slopport::Input graphics(gfile);
 std::vector<std::map<std::string,slopport::Animation>> sets(4);const char* setName[4]={"VILLAGER_MALE","VILLAGER_FEMALE","BIPED_GENERIC_MAN","BIPED_BOY_01"};size_t poses=0; /* step 35: guards -> GENERIC_MAN (no AH pose), children -> BOY_01 */
 for(int k=0;k<4;++k)for(const char* v:{"AH","EE","MM","OH","SZ","WW"}){try{auto a=slopport::loadAnimation(graphics,std::string("ANIM_")+setName[k]+"_PHONEME_"+v);a.cyclic=false;sets[size_t(k)].emplace(v,std::move(a));++poses;}catch(const std::exception&){}}
 size_t bound=0;for(auto& K:s.actorKinds){if(!s.batch||K.asset>=s.batch->assets.size()||K.name.find("DOOR")!=std::string::npos)continue;const auto& mesh=s.batch->assets[K.asset];
  K.visemeSet=K.name.find("GUARD")!=std::string::npos?2:(K.name.find("CHILD")!=std::string::npos||K.name.find("BOY")!=std::string::npos||K.name.find("GIRL")!=std::string::npos)?3:K.name.find("FEMALE")!=std::string::npos?1:0;K.visemeBind.clear();for(auto& p:sets[size_t(K.visemeSet)])K.visemeBind.emplace(p.first,slopport::bindAnimation(mesh,p.second));
  K.faceMask.assign(mesh.bones.size(),0);const auto& vs=sets[size_t(K.visemeSet)];if(!vs.empty())for(const auto& b:vs.begin()->second.maskBones)for(size_t i=0;i<mesh.bones.size();++i)if(mesh.bones[i].name==b)K.faceMask[i]=1; /* step 337: the clip's own mask: chin, chin tip, top lip, both cheeks */++bound;}
 s.lips.reset();s.lipInput.reset();s.lipFile=std::move(owned);s.lipInput=std::move(input);s.lips=std::move(bank);s.visemeSets=std::move(sets);s.speech.spawn=-1;
 std::ostringstream o;o<<"{\"entries\":"<<s.lips->byId.size()<<",\"poses\":"<<poses<<",\"kinds\":"<<bound<<"}";return env->NewStringUTF(o.str().c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
// Starts the lipsync of a text line on an NPC spawn (needs loadVoices for the soundID). Returns its duration in seconds, 0 if none.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_speakActor(JNIEnv* env,jclass,jlong h,jint i,jstring name){try{auto& s=scene(h);if(!s.lips||!s.sounds)throw std::runtime_error("Load lipsync and voices first");
 if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");if(!name||env->GetStringUTFLength(name)>512)throw std::runtime_error("Invalid line name");
 auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read line name");std::string wanted(raw);env->ReleaseStringUTFChars(name,raw);
 long id=s.sounds->find(wanted);const slopport::LipsyncBank* lb=s.lips.get();if(id<0&&s.scriptSounds&&s.scriptLips){id=s.scriptSounds->find(wanted);lb=s.scriptLips.get();}
 if(id<0||!lb->byId.count(uint32_t(id)))return 0.f;s.speech.lip=lb->get(uint32_t(id));s.speech.spawn=i;s.speech.start=Scene::clock();return s.speech.lip.duration();
 }catch(const std::exception& e){fail(env,e);return 0.f;}}

// Claude 2026-11-30 (step 37): sound-effect banks (.lug). openSoundBank returns the slot index; soundClip returns interleaved PCM16
// prefixed by {channels, rate/10}; soundTag returns the sample ids of a criteria tag (empty if absent).
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_openSoundBank(JNIEnv* env,jclass,jlong h,jint fd){try{auto& s=scene(h);if(s.sfx.size()>=8)throw std::runtime_error("Too many sound banks");
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid sound descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open sound descriptor");}
 Scene::SfxBank b;b.file=std::unique_ptr<FILE,int(*)(FILE*)>(file,fclose);b.input=std::make_unique<slopport::Input>(file);b.bank=std::make_unique<slopport::SoundBank>(*b.input);s.sfx.push_back(std::move(b));return jint(s.sfx.size()-1);
 }catch(const std::exception& e){fail(env,e);return -1;}}
extern "C" JNIEXPORT jshortArray JNICALL Java_org_slopport_fable_NativeScene_soundClip(JNIEnv* env,jclass,jlong h,jint slot,jint id){try{auto& s=scene(h);if(slot<0||size_t(slot)>=s.sfx.size()||id<0)throw std::runtime_error("Invalid sound clip");
 auto c=s.sfx[size_t(slot)].bank->clip(uint32_t(id));auto out=env->NewShortArray(jsize(c.pcm.size()+2));if(!out)return nullptr;jshort head[2]={jshort(c.channels),jshort(c.rate/10)};env->SetShortArrayRegion(out,0,2,head);env->SetShortArrayRegion(out,2,jsize(c.pcm.size()),c.pcm.data());return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_soundTag(JNIEnv* env,jclass,jlong h,jint slot,jstring tag){try{auto& s=scene(h);if(slot<0||size_t(slot)>=s.sfx.size()||!tag||env->GetStringUTFLength(tag)>512)throw std::runtime_error("Invalid sound tag");
 auto raw=env->GetStringUTFChars(tag,nullptr);if(!raw)throw std::runtime_error("Cannot read sound tag");std::string t(raw);env->ReleaseStringUTFChars(tag,raw);auto f=s.sfx[size_t(slot)].bank->tags.find(t);
 std::vector<jint> ids;if(f!=s.sfx[size_t(slot)].bank->tags.end())for(auto v:f->second)ids.push_back(jint(v));auto out=env->NewIntArray(jsize(ids.size()));if(out&&!ids.empty())env->SetIntArrayRegion(out,0,jsize(ids.size()),ids.data());return out;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-30 (step 38): ENGINE_THEME name dominant at the terrain sample nearest to (x,y) (e.g. GROUND_GRASS_GREEN,
// PATH_COBBLES_IRREGULAR_ET), "" outside terrain or without themes. Used to pick the footstep material.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_groundTheme(JNIEnv* env,jclass,jlong h,jfloat wx,jfloat wy){try{auto& s=scene(h);
 auto pick=[&](const slopport::Terrain& t,const slopport::TerrainThemes* th,const Vec3& o)->const char*{if(!th)return nullptr;float x=wx-o[0],y=wy-o[1];if(!(x>=0&&y>=0&&x<=float(t.width)&&y<=float(t.height)))return nullptr;
  size_t ix=size_t(std::lround(x)),iy=size_t(std::lround(y));size_t i=iy*(size_t(t.width)+1)+ix;if(i>=th->dominant.size())return "";return th->names[th->dominant[i]].c_str();};
 const char* r=nullptr;if(s.terrain)r=pick(*s.terrain,s.terrainThemes.get(),s.terrainOrigin);if(!r)for(const auto& e:s.extraGrounds){r=pick(*e.terrain,e.themes.get(),e.origin);if(r)break;}
 return env->NewStringUTF(r?r:"");}catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-11-30 (step 42): play a one-shot clip (e.g. ANIM_VILLAGER_MALE_GET_HIT_BACK_01) on an NPC spawn instead of its idle.
// Clips are loaded once by name from graphics.big and bound per mesh on first draw. Returns the clip duration (s).
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_actorReact(JNIEnv* env,jclass,jlong h,jint gf,jint i,jstring name){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid actor reaction");auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read clip name");std::string clip(raw);env->ReleaseStringUTFChars(name,raw);
 auto f=s.reactByName.find(clip);int idx;if(f!=s.reactByName.end())idx=f->second;else{int copy=dup(gf);if(copy<0)throw std::runtime_error("Invalid graphics descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open graphics");}
  std::unique_ptr<FILE,decltype(&fclose)> own(file,fclose);slopport::Input graphics(file);Scene::ReactClip R;R.anim=slopport::loadAnimation(graphics,clip);R.anim.cyclic=false;s.reacts.push_back(std::move(R));idx=int(s.reacts.size()-1);s.reactByName[clip]=idx;}
 auto& sp=s.actorSpawns[size_t(i)];sp.react=idx;sp.reactLoop=false;sp.reactHold=false;sp.reactStart=Scene::clock();return s.reacts[size_t(idx)].anim.duration;
 }catch(const std::exception& e){fail(env,e);return 0.f;}}

// Claude 2026-11-30 (step 43): hide/show an NPC spawn (e.g. OVI_DeadFather, the post-attack father, during the prologue).
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setWorldSlow(JNIEnv* env,jclass,jlong h,jfloat by){try{scene(h);if(!(by>=1.f&&by<=16.f))throw std::runtime_error("Invalid world slow");Scene::slowClock(by);}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setSaturation(JNIEnv* env,jclass,jlong h,jfloat k){try{auto& s=scene(h);if(!(k>=0.f&&k<=1.f))throw std::runtime_error("Invalid saturation");s.saturation=k;}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setHeroTint(JNIEnv* env,jclass,jlong h,jfloat f){try{auto& s=scene(h);if(!std::isfinite(f))throw std::runtime_error("Invalid hero tint");s.heroTint=std::max(0.f,std::min(1.f,f));}catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorAlpha(JNIEnv* env,jclass,jlong h,jint i,jfloat f){try{auto& s=scene(h);if(i<0||size_t(i)>=s.actorSpawns.size()||!std::isfinite(f))throw std::runtime_error("Invalid actor alpha");if(f>=1.f)s.actorAlpha.erase(size_t(i));else s.actorAlpha[size_t(i)]=std::max(0.f,f);}catch(const std::exception& e){fail(env,e);}} /* step 310 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorTint(JNIEnv* env,jclass,jlong h,jint i,jfloat f){try{auto& s=scene(h);if(i<0||size_t(i)>=s.actorSpawns.size()||!std::isfinite(f))throw std::runtime_error("Invalid actor tint");if(f>=1.f)s.actorTint.erase(size_t(i));else s.actorTint[size_t(i)]=std::max(0.f,f);}catch(const std::exception& e){fail(env,e);}} /* step 300 */
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setActorHidden(JNIEnv* env,jclass,jlong h,jint i,jboolean hidden){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");auto& actor=s.actorSpawns[size_t(i)];if(actor.hidden!=bool(hidden)){actor.hidden=hidden;++s.runtimeRevision;}}catch(const std::exception& e){fail(env,e);}}
// Claude 2026-11-30 (step 43): breakable props. Finds the closest visible batch instance whose DefinitionType equals `part` (e.g. OBJECT_BARREL_BREAKABLE) within range of
// (x,y), hides it (batch re-upload) and switches off its walk collision. Returns "index\tmesh" or "" when none. No debris / break anim.
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_breakInstance(JNIEnv* env,jclass,jlong h,jfloat x,jfloat y,jfloat range,jstring part){try{auto& s=scene(h);
 if(!s.batch||!part||env->GetStringUTFLength(part)>128||!std::isfinite(x)||!std::isfinite(y)||!(range>0))throw std::runtime_error("Invalid break query");auto raw=env->GetStringUTFChars(part,nullptr);if(!raw)throw std::runtime_error("Cannot read part");std::string want(raw);env->ReleaseStringUTFChars(part,raw);
 if(s.batchHidden.size()!=s.batch->instances.size())s.batchHidden.assign(s.batch->instances.size(),0);long best=-1;float bd=range*range;
 for(size_t i=0;i<s.batch->instances.size();++i){if(!s.staticVisible(i))continue;const auto& in=s.batch->instances[i];if(in.record.definition!=want)continue;float dx=in.model[12]-x,dy=in.model[13]-y,d=dx*dx+dy*dy;if(d<bd){bd=d;best=long(i);}}
 if(best<0)return env->NewStringUTF("");if(want=="OBJECT_BARREL_BREAKABLE")s.brokenBarrelUids.insert(s.batch->instances[size_t(best)].record.uid);s.hideInstance(size_t(best));if(s.walk&&size_t(best)<s.walk->off.size())s.walk->off[size_t(best)]=1;
 {const auto& bm=s.batch->instances[size_t(best)].model;s.spawnDebris(bm[12],bm[13],bm[14],10);} /* step 121 */std::string r=std::to_string(best)+"\t"+s.batch->assets.at(s.batch->instances[size_t(best)].asset).name;return env->NewStringUTF(r.c_str());
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Persistent destroyed barrels are separate from temporary door/NPC visibility.
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_brokenBarrelCount(JNIEnv* env,jclass,jlong h){try{return jint(scene(h).brokenBarrelUids.size());}catch(const std::exception& e){fail(env,e);return 0;}}
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_brokenBarrels(JNIEnv* env,jclass,jlong h){try{const auto& values=scene(h).brokenBarrelUids;auto type=env->FindClass("java/lang/String");if(!type)return nullptr;auto out=env->NewObjectArray(jsize(values.size()),type,nullptr);env->DeleteLocalRef(type);if(!out)return nullptr;jsize i=0;for(const auto& uid:values){auto value=env->NewStringUTF(uid.c_str());if(!value)return nullptr;env->SetObjectArrayElement(out,i++,value);env->DeleteLocalRef(value);}return out;}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_restoreBrokenBarrels(JNIEnv* env,jclass,jlong h,jobjectArray values){try{auto& s=scene(h);if(!s.batch||!values||env->GetArrayLength(values)>4096)throw std::runtime_error("Invalid broken barrel state");std::map<std::string,size_t> indices;for(size_t i=0;i<s.batch->instances.size();++i)if(s.batch->instances[i].record.definition=="OBJECT_BARREL_BREAKABLE")indices.emplace(s.batch->instances[i].record.uid,i);std::set<std::string> requested;std::vector<size_t> targets;
 for(jsize i=0;i<env->GetArrayLength(values);++i){auto value=static_cast<jstring>(env->GetObjectArrayElement(values,i));if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>20)throw std::runtime_error("Invalid broken barrel UID");auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read broken UID");std::string uid(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);auto found=indices.find(uid);if(uid.find_first_not_of("0123456789")!=std::string::npos||!requested.insert(uid).second||found==indices.end())throw std::runtime_error("Unknown or duplicate broken barrel UID");targets.push_back(found->second);}
 if(targets.empty())return;if(!s.batchHidden.empty()&&s.batchHidden.size()!=s.batch->instances.size())throw std::runtime_error("Inconsistent hidden instance state");auto hidden=s.batchHidden;if(hidden.empty())hidden.assign(s.batch->instances.size(),0);auto off=s.walk?s.walk->off:std::vector<char>{};auto broken=s.brokenBarrelUids;
 for(auto i:targets){hidden[i]=1;if(s.walk){if(i>=off.size())throw std::runtime_error("Missing barrel collision state");off[i]=1;}broken.insert(s.batch->instances[i].record.uid);}s.batchHidden.swap(hidden);if(s.walk)s.walk->off.swap(off);s.brokenBarrelUids.swap(broken);s.batchDirty=true;
 }catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_openDoors(JNIEnv* env,jclass,jlong h){try{
 auto& s=scene(h);std::vector<std::string> values;
 if(s.batch)for(const auto& actor:s.actorSpawns)if(actor.door>=0&&actor.open)values.push_back(s.batch->instances.at(size_t(actor.door)).record.uid);
 std::sort(values.begin(),values.end());auto type=env->FindClass("java/lang/String");if(!type)return nullptr;
 auto result=env->NewObjectArray(jsize(values.size()),type,nullptr);env->DeleteLocalRef(type);if(!result)return nullptr;
 for(size_t i=0;i<values.size();++i){auto value=env->NewStringUTF(values[i].c_str());if(!value)return nullptr;env->SetObjectArrayElement(result,jsize(i),value);env->DeleteLocalRef(value);}return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_restoreWorld(JNIEnv* env,jclass type,jlong h,jobjectArray barrels,jobjectArray doors,jobjectArray sections,jfloat hour,jstring theme,jobjectArray runtimeFields,jfloatArray runtimeModels,jbooleanArray runtimeHidden,jobject creatureState){try{
 auto& s=scene(h);if(!s.batch||!doors||env->GetArrayLength(doors)>4096)throw std::runtime_error("Invalid saved door state");
 if(!std::isnan(hour)&&!std::isfinite(hour))throw std::runtime_error("Invalid saved world hour");
 auto lighting=s.world;
 if(theme){
  if(env->GetStringUTFLength(theme)<1||env->GetStringUTFLength(theme)>256)throw std::runtime_error("Invalid saved lighting theme");
  auto raw=env->GetStringUTFChars(theme,nullptr);if(!raw)throw std::runtime_error("Cannot read saved lighting theme");
  std::string name(raw);env->ReleaseStringUTFChars(theme,raw);
  auto found=s.worldThemes.find(name);if(found==s.worldThemes.end())throw std::runtime_error("Saved lighting theme is not loaded");
  lighting=found->second;
 }

 std::map<std::string,size_t> indices;
 for(size_t i=0;i<s.actorSpawns.size();++i){const auto& actor=s.actorSpawns[i];if(actor.door<0)continue;size_t instance=size_t(actor.door);
  if(instance>=s.batch->instances.size()||(s.walk&&instance>=s.walk->off.size()))throw std::runtime_error("Inconsistent door binding");
  if(!indices.emplace(s.batch->instances[instance].record.uid,i).second)throw std::runtime_error("Duplicate door UID");}
 std::set<size_t> opened;std::set<std::string> openedUids;
 for(jsize i=0;i<env->GetArrayLength(doors);++i){auto value=static_cast<jstring>(env->GetObjectArrayElement(doors,i));if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>20)throw std::runtime_error("Invalid saved door UID");
  auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read saved door UID");std::string uid(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);
  auto found=indices.find(uid);if(found==indices.end()||!opened.insert(found->second).second)throw std::runtime_error("Unknown or duplicate saved door UID");openedUids.insert(uid);}
 std::set<std::string> selectedSections;
 if(sections){if(env->GetArrayLength(sections)>256)throw std::runtime_error("Saved section count limit");
  for(jsize i=0;i<env->GetArrayLength(sections);++i){auto value=static_cast<jstring>(env->GetObjectArrayElement(sections,i));if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid saved section");auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read saved section");std::string section(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);if(!selectedSections.insert(section).second)throw std::runtime_error("Duplicate saved section");}
 }
 std::vector<slopport::CreatureSpawn> rebuilt;
 uint64_t savedSequence=s.runtimeActorSequence;
 const bool restoringRuntime=runtimeFields!=nullptr;
 if(restoringRuntime||runtimeModels||runtimeHidden){
  if(!runtimeFields||!runtimeModels||!runtimeHidden)throw std::runtime_error("Incomplete runtime actor state");
  const jsize fields=env->GetArrayLength(runtimeFields);
  if(fields<1||(fields-1)%5||fields>1+4096*5)throw std::runtime_error("Runtime actor field count");
  const size_t count=size_t((fields-1)/5);
  if(env->GetArrayLength(runtimeModels)!=jsize(count*16)||env->GetArrayLength(runtimeHidden)!=jsize(count))throw std::runtime_error("Runtime actor state shape");
  auto text=[&](size_t i){
   auto value=static_cast<jstring>(env->GetObjectArrayElement(runtimeFields,jsize(i)));
   if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid runtime actor field");
   auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read runtime actor field");
   std::string out(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);return out;
  };
  auto sequence=[](const std::string& value){
   uint64_t out=0;const auto result=std::from_chars(value.data(),value.data()+value.size(),out);
   if(result.ec!=std::errc{}||result.ptr!=value.data()+value.size()||std::to_string(out)!=value)throw std::runtime_error("Invalid runtime actor sequence");return out;
  };
  savedSequence=sequence(text(0));
  std::map<std::string,const slopport::CreatureSpawn*> sources;std::set<std::string> scripts,uids;
  for(const auto& actor:s.actorSpawns)if(!actor.runtime){
   rebuilt.push_back(actor);if(!actor.script.empty())scripts.insert(actor.script);uids.insert(actor.uid);
   if(actor.door<0&&!actor.uid.empty()&&!sources.emplace(actor.uid,&actor).second)throw std::runtime_error("Ambiguous runtime appearance source");
  }
  if(rebuilt.size()>4096||count>4096-rebuilt.size())throw std::runtime_error("Runtime actor population limit");
  std::vector<float> models(count*16);std::vector<jboolean> hidden(count);
  if(count){env->GetFloatArrayRegion(runtimeModels,0,jsize(models.size()),models.data());env->GetBooleanArrayRegion(runtimeHidden,0,jsize(count),hidden.data());if(env->ExceptionCheck())return;}
  for(size_t i=0;i<count;++i){
   const auto uid=text(1+i*5),sourceUid=text(2+i*5),definition=text(3+i*5),script=text(4+i*5),section=text(5+i*5);
   if(uid.rfind("runtime:",0)!=0)throw std::runtime_error("Invalid runtime actor identity");
   const auto ordinal=sequence(uid.substr(8));
   if(!ordinal||ordinal>savedSequence||!uids.insert(uid).second||!scripts.insert(script).second)throw std::runtime_error("Duplicate or out-of-range runtime actor identity");
   auto found=sources.find(sourceUid);if(found==sources.end()||found->second->definition!=definition||found->second->kind>=s.actorKinds.size())throw std::runtime_error("Missing runtime appearance source");
   const auto& source=*found->second;slopport::CreatureSpawn actor;
   actor.kind=source.kind;actor.clothes=source.clothes;actor.extraKinds=source.extraKinds;actor.hideBase=source.hideBase;
   actor.runtime=true;actor.runtimeSourceUid=sourceUid;actor.uid=uid;actor.definition=definition;actor.script=script;actor.section=section;actor.hidden=hidden[i]!=0;
   std::copy_n(models.data()+i*16,16,actor.model.begin());
   for(float value:actor.model)if(!std::isfinite(value))throw std::runtime_error("Nonfinite runtime actor transform");
   if(actor.model[3]!=0||actor.model[7]!=0||actor.model[11]!=0||actor.model[15]!=1)throw std::runtime_error("Invalid runtime actor affine transform");
   rebuilt.push_back(std::move(actor));
  }
 }
 if(!restoringRuntime)rebuilt=s.actorSpawns;
 if(creatureState){
  auto cls=env->GetObjectClass(creatureState);
  auto field=[&](const char* name,const char* signature){auto id=env->GetFieldID(cls,name,signature);if(!id)throw std::runtime_error("Invalid creature state field");return env->GetObjectField(creatureState,id);};
  auto ids=static_cast<jobjectArray>(field("uids","[Ljava/lang/String;"));auto poses=static_cast<jfloatArray>(field("models","[F"));
  auto drawable=static_cast<jbooleanArray>(field("drawable","[Z")),limbo=static_cast<jbooleanArray>(field("limbo","[Z")),hidden=static_cast<jbooleanArray>(field("hidden","[Z"));
  auto physics=static_cast<jfloatArray>(field("physics","[F"));auto physicsKnown=static_cast<jbooleanArray>(field("physicsKnown","[Z"));
  if(!ids||!poses||!drawable||!limbo||!hidden)throw std::runtime_error("Incomplete creature state");
  const jsize count=env->GetArrayLength(ids);
  if(count>4096)throw std::runtime_error("Creature state count limit");
  if(!physics||!physicsKnown||env->GetArrayLength(physics)!=count*7||env->GetArrayLength(physicsKnown)!=count)throw std::runtime_error("Creature physics state shape");
  std::vector<float> bases(size_t(count)*7);std::vector<jboolean> known(size_t(count),0);if(count){env->GetFloatArrayRegion(physics,0,count*7,bases.data());env->GetBooleanArrayRegion(physicsKnown,0,count,known.data());if(env->ExceptionCheck())return;}
  if(count>4096||env->GetArrayLength(poses)!=count*16||env->GetArrayLength(drawable)!=count||env->GetArrayLength(limbo)!=count||env->GetArrayLength(hidden)!=count)throw std::runtime_error("Creature state shape");
  std::map<std::string,size_t> byUid;
  for(size_t i=0;i<rebuilt.size();++i)if(rebuilt[i].door<0)if(rebuilt[i].uid.empty()||!byUid.emplace(rebuilt[i].uid,i).second)throw std::runtime_error("Ambiguous creature UID");
  if(size_t(count)!=byUid.size())throw std::runtime_error("Incomplete creature population snapshot");
  std::vector<float> models(size_t(count)*16);std::vector<jboolean> draw(size_t(count),0),lim(size_t(count),0),hid(size_t(count),0);
  if(count){env->GetFloatArrayRegion(poses,0,count*16,models.data());env->GetBooleanArrayRegion(drawable,0,count,draw.data());env->GetBooleanArrayRegion(limbo,0,count,lim.data());env->GetBooleanArrayRegion(hidden,0,count,hid.data());if(env->ExceptionCheck())return;}
  std::set<std::string> seen;
  for(jsize i=0;i<count;++i){
   auto value=static_cast<jstring>(env->GetObjectArrayElement(ids,i));if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid creature UID");
   auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read creature UID");std::string uid(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);
   auto found=byUid.find(uid);if(found==byUid.end()||!seen.insert(uid).second)throw std::runtime_error("Unknown or duplicate creature UID");
   auto& actor=rebuilt[found->second];const float* model=models.data()+size_t(i)*16;
   for(size_t k=0;k<16;++k)if(!std::isfinite(model[k]))throw std::runtime_error("Nonfinite creature transform");
   if(model[3]!=0||model[7]!=0||model[11]!=0||model[15]!=1)throw std::runtime_error("Invalid creature affine transform");
   if(restoringRuntime&&actor.runtime&&(std::memcmp(actor.model.data(),model,16*sizeof(float))!=0||actor.hidden!=(hid[size_t(i)]!=0)))throw std::runtime_error("Conflicting runtime and creature snapshots");
   std::copy_n(model,16,actor.model.begin());actor.placementKnown=known[size_t(i)]!=0;
   if(actor.placementKnown){slopport::CutsceneRhs rhs;std::copy_n(bases.data()+size_t(i)*7,6,rhs.begin());const float scale=bases[size_t(i)*7+6];auto expected=slopport::creaturePlacement({model[12],model[13],model[14]},rhs,scale);if(!slopport::sameCreatureBasis(expected,actor.model))throw std::runtime_error("Conflicting creature physics/model basis");actor.placementRhs=rhs;actor.placementScale=scale;}
   actor.drawable=draw[size_t(i)]!=0;actor.limbo=lim[size_t(i)]!=0;actor.hidden=hid[size_t(i)]!=0;
  }
  for(jobject value:{static_cast<jobject>(ids),static_cast<jobject>(poses),static_cast<jobject>(drawable),static_cast<jobject>(limbo),static_cast<jobject>(hidden),static_cast<jobject>(physics),static_cast<jobject>(physicsKnown),static_cast<jobject>(cls)})env->DeleteLocalRef(value);
 }else for(auto& actor:rebuilt)if(actor.door<0){actor.drawable=true;actor.limbo=false;actor.placementKnown=false;}
 Java_org_slopport_fable_NativeScene_restoreBrokenBarrels(env,type,h,barrels);if(env->ExceptionCheck())return;
 s.actorSpawns.swap(rebuilt);if(restoringRuntime)s.runtimeActorSequence=std::max(s.runtimeActorSequence,savedSequence);++s.runtimeRevision;
 float now=Scene::clock();for(auto& actor:s.actorSpawns){if(actor.door<0)continue;{const auto& rec=s.batch->instances[size_t(actor.door)].record;actor.open=rec.doorOpen||openedUids.count(rec.uid)!=0;}actor.doorStart=now-actor.doorDur;
  if(s.walk)s.walk->off[size_t(actor.door)]=actor.open?1:0;}
 if(sections){s.activeWorldSections.swap(selectedSections);s.worldSectionsSelected=true;}
 s.applyWorldSections();
 if(!std::isnan(hour))s.worldHour=hour;
 if(s.world!=lighting){s.world=std::move(lighting);s.sceneLit=bool(s.world);s.terrainDirty=true;}

 }catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_doorPose(JNIEnv* env,jclass,jlong h,jint index){try{
 auto& s=scene(h);if(!s.batch||index<0||size_t(index)>=s.actorSpawns.size())throw std::runtime_error("Invalid door pose index");
 const auto& door=s.actorSpawns[size_t(index)];if(door.door<0||door.kind>=s.actorKinds.size())throw std::runtime_error("Expected door actor");
 auto& kind=s.actorKinds[door.kind];const auto& mesh=s.batch->assets.at(kind.asset);
 if(kind.bindLocal.size()!=mesh.bones.size())kind.bindLocal=slopport::bindLocals(mesh);
 std::vector<slopport::Affine> pose;slopport::skinMatrices(mesh,kind.bindLocal,kind.anim?&*kind.anim:nullptr,kind.anim?&kind.binding:nullptr,slopport::doorAnimationTime(door,Scene::clock()),pose);
 std::vector<float> values;for(const auto& bone:pose)values.insert(values.end(),bone.begin(),bone.end());
 auto result=env->NewFloatArray(jsize(values.size()));if(result&&!values.empty())env->SetFloatArrayRegion(result,0,jsize(values.size()),values.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_setCreatureSections(JNIEnv* env,jclass,jlong h,jobjectArray values){try{
 auto& s=scene(h);if(!values||env->GetArrayLength(values)>256)throw std::runtime_error("Invalid active creature sections");std::set<std::string> active;
 for(jsize i=0;i<env->GetArrayLength(values);++i){auto value=static_cast<jstring>(env->GetObjectArrayElement(values,i));if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid creature section name");auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read creature section");std::string section(raw);env->ReleaseStringUTFChars(value,raw);env->DeleteLocalRef(value);if(section.empty()||!active.insert(section).second)throw std::runtime_error("Empty or duplicate creature section");}
 s.activeWorldSections.swap(active);s.worldSectionsSelected=true;
 s.applyWorldSections();
 }catch(const std::exception& e){fail(env,e);}}
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_actorActive(JNIEnv* env,jclass,jlong h,jint index){try{auto& s=scene(h);if(index<0||size_t(index)>=s.actorSpawns.size())throw std::runtime_error("Invalid actor index");const auto& actor=s.actorSpawns[size_t(index)];return !actor.hidden&&!actor.limbo&&actor.sectionActive;}catch(const std::exception& e){fail(env,e);return false;}}

extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_creatureSections(JNIEnv* env,jclass,jlong h){try{
 const auto& s=scene(h);if(!s.worldSectionsSelected)return nullptr;auto type=env->FindClass("java/lang/String");if(!type)return nullptr;auto result=env->NewObjectArray(jsize(s.activeWorldSections.size()),type,nullptr);env->DeleteLocalRef(type);if(!result)return nullptr;jsize i=0;for(const auto& section:s.activeWorldSections){auto value=env->NewStringUTF(section.c_str());if(!value)return nullptr;env->SetObjectArrayElement(result,i++,value);env->DeleteLocalRef(value);}return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Reports the same visibility predicate used when baking static render cells,
// and enabled collision triangles from the live collision structure.
extern "C" JNIEXPORT jintArray JNICALL Java_org_slopport_fable_NativeScene_sectionPopulation(JNIEnv* env,jclass,jlong h,jstring value){try{
 auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid section name");
 const char* raw=env->GetStringUTFChars(value,nullptr);if(!raw)return nullptr;
 std::string section(raw);env->ReleaseStringUTFChars(value,raw);
 jint counts[3]={0,0,0};
 if(s.batch){
  for(size_t i=0;i<s.batch->instances.size();++i)if(s.batch->instances[i].record.section==section){
   ++counts[0];if(s.staticVisible(i))++counts[1];
  }
  if(s.walk)for(size_t t=0;t<s.walk->owner.size();++t){
   size_t owner=s.walk->owner[t];
   if(owner<s.batch->instances.size()&&s.batch->instances[owner].record.section==section&&!s.walk->disabled(uint32_t(t)))++counts[2];
  }
 }
 auto result=env->NewIntArray(3);if(result)env->SetIntArrayRegion(result,0,3,counts);return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_worldHour(JNIEnv* env,jclass,jlong h){try{return scene(h).worldHour;}catch(const std::exception& e){fail(env,e);return 0;}}
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_NativeScene_worldLightingTheme(JNIEnv* env,jclass,jlong h){try{const auto& s=scene(h);return s.world?env->NewStringUTF(s.world->themeName.c_str()):nullptr;}catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_selectWorldLighting(JNIEnv* env,jclass,jlong h,jstring value){try{
 auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid lighting theme");
 auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)return;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 auto found=s.worldThemes.find(name);if(found==s.worldThemes.end())throw std::runtime_error("Lighting theme is not loaded");
 s.world=found->second;s.sceneLit=true;s.batchDirty=true;s.terrainDirty=true;
 }catch(const std::exception& e){fail(env,e);}}

extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_worldLightSample(JNIEnv* env,jclass,jlong h){try{
 const auto& s=scene(h);if(!s.world)throw std::runtime_error("World lighting is not loaded");
 const auto sample=s.world->at(s.worldHour);
 const float values[]={sample.diffuse[0],sample.diffuse[1],sample.diffuse[2],sample.ambient[0],sample.ambient[1],sample.ambient[2],sample.fog[0],sample.fog[1],sample.fog[2],sample.fogStart,sample.fogEnd};
 auto result=env->NewFloatArray(11);if(result)env->SetFloatArrayRegion(result,0,11,values);return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-12-09 (step 198): all active markers sharing one script name (crowd markers GCC1..5), flat x,y,z.
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_markerPositions(JNIEnv* env,jclass,jlong h,jstring value){try{
 const auto& s=scene(h);if(!value)return nullptr;auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)return nullptr;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 std::vector<float> out;if(s.batch)for(const auto& m:s.batch->markers)if(m.record.script==name&&s.sectionActive(m.record.section))out.insert(out.end(),m.position.begin(),m.position.end());
 auto result=env->NewFloatArray(jsize(out.size()));if(result&&!out.empty())env->SetFloatArrayRegion(result,0,jsize(out.size()),out.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jfloatArray JNICALL Java_org_slopport_fable_NativeScene_markerPosition(JNIEnv* env,jclass,jlong h,jstring value){try{
 const auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid marker script");
 auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)return nullptr;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 const auto* found=s.activeMarker(name);
 if(!found)return nullptr;auto result=env->NewFloatArray(3);if(result)env->SetFloatArrayRegion(result,0,3,found->position.data());return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_markerWithinRadius(JNIEnv* env,jclass,jlong h,jstring value,jfloat x,jfloat y,jfloat z,jfloat radius){try{
 const auto& s=scene(h);if(!value||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid marker script");
 auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)return false;std::string name(raw);env->ReleaseStringUTFChars(value,raw);
 const auto* marker=s.activeMarker(name);if(!marker)return false;
 if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(radius))return false;
 // Original 0x00CBE2FF compares squared XYZ distance strictly against r*r.
 // Double intermediates retain the tested binary32 boundary cases without float rounding.
 const double dx=double(x)-marker->position[0],dy=double(y)-marker->position[1],dz=double(z)-marker->position[2];
 return ((dz*dz+dx*dx)+dy*dy)<double(radius)*radius;
 }catch(const std::exception& e){fail(env,e);return false;}}

// Geometry/appearance creation from a cached creature kind. Full Create command
// semantics (AI ownership, registration and save persistence) are separate work.
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_spawnLoadedCreature(JNIEnv* env,jclass,jlong h,jstring definition,jstring markerName,jstring scriptName,jstring sectionName){try{
 auto& s=scene(h);
 auto text=[&](jstring value){
  if(!value||env->GetStringUTFLength(value)<1||env->GetStringUTFLength(value)>256)throw std::runtime_error("Invalid runtime creature name");
  auto raw=env->GetStringUTFChars(value,nullptr);if(!raw)throw std::runtime_error("Cannot read runtime creature name");
  std::string result(raw);env->ReleaseStringUTFChars(value,raw);return result;
 };
 const auto wanted=text(definition),markerScript=text(markerName),script=text(scriptName),section=text(sectionName);
 if(s.actorSpawns.size()>=4096||s.runtimeActorSequence==UINT64_MAX)throw std::runtime_error("Runtime creature limit");
 for(const auto& actor:s.actorSpawns)if(actor.script==script)throw std::runtime_error("Runtime creature script name already exists");
 // Claude 2026-12-11 (step 215): "@x,y,z,yaw" places the creature at a world point (creature generators have no script name).
 slopport::PlacedStaticBatch::Marker pointMarker;const slopport::PlacedStaticBatch::Marker* marker=nullptr;
 if(markerScript.size()>1&&markerScript[0]=='@'){float px,py,pz,yaw;if(std::sscanf(markerScript.c_str()+1,"%f,%f,%f,%f",&px,&py,&pz,&yaw)!=4||!std::isfinite(px)||!std::isfinite(py)||!std::isfinite(pz)||!std::isfinite(yaw))throw std::runtime_error("Invalid creature point");
  pointMarker.position={px,py,pz};pointMarker.record.position={px,py,pz};pointMarker.record.up={0,0,1};pointMarker.record.forward={std::cos(yaw),std::sin(yaw),0};pointMarker.record.oriented=true;marker=&pointMarker;}
 else{marker=s.activeMarker(markerScript);if(!marker||!marker->record.oriented)throw std::runtime_error("Active oriented creature marker required");}
 const slopport::CreatureSpawn* source=nullptr;
 for(const auto& actor:s.actorSpawns)if(!actor.runtime&&actor.door<0&&actor.definition==wanted){source=&actor;break;}
 if(!source||source->kind>=s.actorKinds.size())throw std::runtime_error("Creature appearance is not loaded");
 slopport::CreatureSpawn created;
 created.kind=source->kind;created.clothes=source->clothes;created.extraKinds=source->extraKinds;created.hideBase=source->hideBase;
 created.definition=wanted;created.script=script;created.section=section;created.sectionActive=s.sectionActive(section);
 created.uid="runtime:"+std::to_string(s.runtimeActorSequence+1);created.runtime=true;created.runtimeSourceUid=source->uid;
 created.model=slopport::coordinates::modelPlacement(marker->position,marker->record.up,marker->record.forward,1,1);
 created.placementKnown=true;created.placementRhs={marker->record.up[0],marker->record.up[1],marker->record.up[2],marker->record.forward[0],marker->record.forward[1],marker->record.forward[2]};created.placementScale=slopport::coordinates::modelScale(1,1);
 const auto index=s.actorSpawns.size();s.actorSpawns.push_back(std::move(created));++s.runtimeActorSequence;++s.runtimeRevision;
 return jint(index);
 }catch(const std::exception& e){fail(env,e);return -1;}}

// Claude 2026-12-08 (step 148): drop runtime creatures whose ScriptName starts with prefix (cutscene extras saved by WorldState).
// Only call when no index-based reference (walker, talk camera) points at them: indices after a removed actor shift.
extern "C" JNIEXPORT jint JNICALL Java_org_slopport_fable_NativeScene_removeRuntimeActors(JNIEnv* env,jclass,jlong h,jstring prefix){try{
 auto& s=scene(h);if(!prefix||env->GetStringUTFLength(prefix)<1||env->GetStringUTFLength(prefix)>64)throw std::runtime_error("Invalid runtime prefix");
 auto raw=env->GetStringUTFChars(prefix,nullptr);if(!raw)throw std::runtime_error("Cannot read prefix");std::string p(raw);env->ReleaseStringUTFChars(prefix,raw);
 size_t before=s.actorSpawns.size();s.actorSpawns.erase(std::remove_if(s.actorSpawns.begin(),s.actorSpawns.end(),[&](const slopport::CreatureSpawn& a){return a.runtime&&a.script.rfind(p,0)==0;}),s.actorSpawns.end());
 jint removed=jint(before-s.actorSpawns.size());if(removed)++s.runtimeRevision;return removed;
 }catch(const std::exception& e){fail(env,e);return -1;}}
// Claude 2026-12-08 (step 148): animation entry names (MBANK_ALLMESHES kind 6/7) starting with prefix, for cutscene alias lookup.
extern "C" JNIEXPORT jobjectArray JNICALL Java_org_slopport_fable_NativeScene_animationNames(JNIEnv* env,jclass,jint fd,jstring prefix){try{
 if(!prefix||env->GetStringUTFLength(prefix)>128)throw std::runtime_error("Invalid animation prefix");auto raw=env->GetStringUTFChars(prefix,nullptr);if(!raw)throw std::runtime_error("Cannot read prefix");std::string p(raw);env->ReleaseStringUTFChars(prefix,raw);
 int copy=dup(fd);if(copy<0)throw std::runtime_error("Invalid graphics descriptor");FILE* f=fdopen(copy,"rb");if(!f){close(copy);throw std::runtime_error("Cannot open graphics");}
 std::unique_ptr<FILE,decltype(&fclose)> file(f,fclose);slopport::Input in(file.get());slopport::MeshBankIndex bank(in,"MBANK_ALLMESHES");std::vector<std::string> out;
 bank.each([&](const slopport::MeshEntry& e){if((e.kind==6||e.kind==7)&&e.name.rfind(p,0)==0)out.push_back(e.name);});std::sort(out.begin(),out.end());
 auto cls=env->FindClass("java/lang/String");if(!cls)return nullptr;auto arr=env->NewObjectArray(jsize(out.size()),cls,nullptr);if(!arr)return nullptr;
 for(size_t i=0;i<out.size();++i){auto t=env->NewStringUTF(out[i].c_str());env->SetObjectArrayElement(arr,jsize(i),t);env->DeleteLocalRef(t);}return arr;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}
extern "C" JNIEXPORT jlong JNICALL Java_org_slopport_fable_NativeScene_runtimeActorRevision(JNIEnv* env,jclass,jlong h){try{return jlong(scene(h).runtimeRevision);}catch(const std::exception& e){fail(env,e);return 0;}}
extern "C" JNIEXPORT jobject JNICALL Java_org_slopport_fable_NativeScene_runtimeActors(JNIEnv* env,jclass,jlong h){try{
 const auto& s=scene(h);std::vector<const slopport::CreatureSpawn*> actors;
 for(const auto& actor:s.actorSpawns)if(actor.runtime)actors.push_back(&actor);
 auto stringType=env->FindClass("java/lang/String");if(!stringType)return nullptr;
 auto fields=env->NewObjectArray(jsize(1+actors.size()*5),stringType,nullptr);env->DeleteLocalRef(stringType);
 auto models=env->NewFloatArray(jsize(actors.size()*16));auto hidden=env->NewBooleanArray(jsize(actors.size()));if(!fields||!models||!hidden)return nullptr;
 auto put=[&](size_t index,const std::string& text){auto value=env->NewStringUTF(text.c_str());if(!value)throw std::runtime_error("Cannot allocate runtime actor field");env->SetObjectArrayElement(fields,jsize(index),value);env->DeleteLocalRef(value);};
 put(0,std::to_string(s.runtimeActorSequence));
 for(size_t i=0;i<actors.size();++i){const auto& actor=*actors[i];put(1+i*5,actor.uid);put(2+i*5,actor.runtimeSourceUid);put(3+i*5,actor.definition);put(4+i*5,actor.script);put(5+i*5,actor.section);
  env->SetFloatArrayRegion(models,jsize(i*16),16,actor.model.data());jboolean flag=actor.hidden;env->SetBooleanArrayRegion(hidden,jsize(i),1,&flag);
 }
 if(env->ExceptionCheck())return nullptr;auto type=env->FindClass("org/slopport/fable/NativeRuntimeActors");if(!type)return nullptr;
 auto ctor=env->GetMethodID(type,"<init>","([Ljava/lang/String;[F[Z)V");if(!ctor)return nullptr;
 auto result=env->NewObject(type,ctor,fields,models,hidden);env->DeleteLocalRef(type);env->DeleteLocalRef(fields);env->DeleteLocalRef(models);env->DeleteLocalRef(hidden);return result;
 }catch(const std::exception& e){fail(env,e);return nullptr;}}

// Claude 2026-12-05 (step 97): looping clip on an NPC instead of its idle (walk/run while it moves). clip "" stops it.
// Returns the clip's root-motion speed in m/s (|movement| * 0.01 / duration, as for the hero), 0 when it has none.
extern "C" JNIEXPORT jfloat JNICALL Java_org_slopport_fable_NativeScene_actorLoop(JNIEnv* env,jclass,jlong h,jint gf,jint i,jstring name){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||!name||env->GetStringUTFLength(name)>256)throw std::runtime_error("Invalid actor loop");auto raw=env->GetStringUTFChars(name,nullptr);if(!raw)throw std::runtime_error("Cannot read clip name");std::string clip(raw);env->ReleaseStringUTFChars(name,raw);
 auto& sp0=s.actorSpawns[size_t(i)];if(clip.empty()){sp0.react=-1;sp0.reactLoop=false;sp0.reactHold=false;return 0.f;}
 bool hold=clip[0]=='!';if(hold)clip=clip.substr(1); /* step 261: "!CLIP" = play once and hold the last frame */
 std::string key=clip+(hold?"#hold":"#loop");auto f=s.reactByName.find(key);int idx;if(f!=s.reactByName.end())idx=f->second;else{int copy=dup(gf);if(copy<0)throw std::runtime_error("Invalid graphics descriptor");FILE* file=fdopen(copy,"rb");if(!file){close(copy);throw std::runtime_error("Cannot open graphics");}
  std::unique_ptr<FILE,decltype(&fclose)> own(file,fclose);slopport::Input graphics(file);Scene::ReactClip R;R.anim=slopport::loadAnimation(graphics,clip);R.anim.cyclic=!hold;s.reacts.push_back(std::move(R));idx=int(s.reacts.size()-1);s.reactByName[key]=idx;}
 auto& sp=s.actorSpawns[size_t(i)];if(hold){sp.react=idx;sp.reactLoop=false;sp.reactHold=true;sp.reactStart=Scene::clock();}else if(sp.react!=idx||!sp.reactLoop){sp.react=idx;sp.reactLoop=true;sp.reactHold=false;sp.reactStart=Scene::clock();}
 const auto& a=s.reacts[size_t(idx)].anim;float d=a.duration;return d>0?std::hypot(a.movement[0],a.movement[1])*0.01f/d:0.f;
 }catch(const std::exception& e){fail(env,e);return 0.f;}}
// step 438 bug hunt (SlopPortLook NO_ANIM): true when a living creature would be drawn in its bind pose: its kind has no animation and no clip is set on it.
extern "C" JNIEXPORT jboolean JNICALL Java_org_slopport_fable_NativeScene_actorBare(JNIEnv* env,jclass,jlong h,jint i){try{auto& s=scene(h);if(i<0||size_t(i)>=s.actorSpawns.size())throw std::runtime_error("actor index past the end");const auto& sp=s.actorSpawns[size_t(i)];if(sp.door>=0||sp.kind>=s.actorKinds.size())return JNI_FALSE;const auto& K=s.actorKinds[sp.kind];return K.anim||!K.rigidBone.empty()||sp.react>=0?JNI_FALSE:JNI_TRUE;}catch(const std::exception& e){fail(env,e);return JNI_FALSE;}}
// Claude 2026-12-05 (step 97): place an NPC at (x,y,z) facing (fx,fy), through the same setCreaturePlacement as faceActor
// (keeps Codex's placementRhs/scale bookkeeping and the runtime revision used by the world save).
extern "C" JNIEXPORT void JNICALL Java_org_slopport_fable_NativeScene_moveActor(JNIEnv* env,jclass,jlong h,jint i,jfloat x,jfloat y,jfloat z,jfloat fx,jfloat fy){try{auto& s=scene(h);
 if(i<0||size_t(i)>=s.actorSpawns.size()||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(fx)||!std::isfinite(fy))throw std::runtime_error("Invalid actor move");
 float d=std::sqrt(fx*fx+fy*fy);if(d<1e-4f)throw std::runtime_error("Actor move needs a direction");auto& actor=s.actorSpawns[size_t(i)];const auto& m=actor.model;
 float sc=std::sqrt(m[0]*m[0]+m[1]*m[1]+m[2]*m[2]);if(!(sc>0))sc=1;const float scale=actor.placementKnown?actor.placementScale:slopport::coordinates::modelScale(1,sc*100.f);
 slopport::setCreaturePlacement(actor,{x,y,z},{0,0,1,fx/d,fy/d,0},scale);++s.runtimeRevision;
 }catch(const std::exception& e){fail(env,e);}}
