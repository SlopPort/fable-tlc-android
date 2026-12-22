#pragma once
// Claude 2026-11-29: placed creatures (NPCs) for the walk scene.
// Source: level .tng "NewThing AICreature" records (DefinitionType, CTCPhysicsNavigator position/orientation).
// CREATURE wrapper payload: inline tag+value pairs; Graphic = (tag CRC32("Graphic"), u32 type, u32 MBANK_ALLMESHES id)
// -> skinned (type 5) base mesh. The u32 at payload offset 21 is the global index of the creature's CAppearanceDef,
// which lists the animation ids it can play (verified on CREATURE_OAKVALE_VILLAGER_MALE_UNEMPLOYED -> 8940).
// Idle choice is a NAME HEURISTIC over those ids (GENERIC_IDLE > BREATHE_IDLE > other *_IDLE_*), not the engine's
// CIdleSchedulerDef logic. Clothing composition (HEAD/TORSO/LEGS parts; 41-byte part records seen in some
// CCreatureDef payloads) is NOT decoded yet: villagers render with their base ("UNCLOTHED") body mesh.
#include "map-placements.hpp"
#include "load-index.hpp"
#include "anim.hpp"
#include "definition-payload.hpp"
#include "coordinates.hpp"
#include <map>
#include <algorithm>
#include <optional>
namespace slopport {
struct CreatureKind {std::string definition,mesh,idle;size_t meshIndex=0;long farMeshIndex=-1; /* LOD1 for distant draws */std::vector<std::vector<size_t>> clothes; /* Claude 2026-11-30: HEAD/TORSO/LEGS options (mesh indices) */std::optional<Animation> animation;};
struct CreatureSpawn {size_t kind=0;std::string script,section,uid,definition,runtimeSourceUid;bool runtime=false; /* Claude step 40: .tng ScriptName */coordinates::Mat4 model{};float phase=0;std::vector<size_t> clothes; /* chosen mesh indices (loader) */std::vector<size_t> extraKinds; /* scene: kinds drawn with the same pose */bool hideBase=false;
 /* Claude 2026-11-30 step 31: doors are spawns too (door = batch instance index, -1 for creatures); the OPEN clip is played forward/backward, clamped */
 long door=-1;bool open=false;float doorStart=-1e9f,doorDur=1;float cx=0,cy=0;
 /* Claude 2026-11-30 step 42: one-shot reaction clip (Scene::reacts index) played instead of the idle from reactStart */
 int react=-1;float reactStart=-1e9f;bool reactLoop=false,reactHold=false; /* step 261: play once, hold last frame */ /* Claude step 97: looping clip (walk) instead of idle */bool hidden=false,sectionActive=true;
 // Drawable affects rendering only. Limbo excludes this loaded representation
 // from rendering/interaction/enumeration, without invalidating its UID.
 bool drawable=true,limbo=false;
 bool placementKnown=false;std::array<float,6> placementRhs{};float placementScale=0;};
inline float doorAnimationTime(const CreatureSpawn& door,float now){
 const float elapsed=std::max(0.f,now-door.doorStart);
 const float end=std::max(0.f,door.doorDur-1e-3f);
 return door.open?std::min(elapsed,end):std::max(0.f,end-elapsed);
}
struct CreatureLoad {std::vector<StaticMesh> meshes;std::vector<CreatureKind> kinds;std::vector<CreatureSpawn> spawns;std::vector<std::pair<std::string,std::string>> skipped;};
inline int creatureIdleScore(const std::string& n){
 if(n.find("IDLE")==std::string::npos&&n.find("BREATHE")==std::string::npos)return -1;
 static const char* bad[]={"FEAR","DRUNK","SEATED","SAT_","HOMICIDAL","KNOCK","GHOST","DAZED","SAD","CONCERN","HOSTAGE","CRATE","SLUMP","SIT","LEAN","INTO","OUT","WOUND","DEAD","SLEEP","COWER","CARRY","DEMON","STRAFE"};
 for(auto b:bad)if(n.find(b)!=std::string::npos)return -1;
 if(n.find("ON_FLOOR")!=std::string::npos)return 2; /* step 295: the STUNNED pose, not an idle */if(n.find("GENERIC_IDLE")!=std::string::npos)return 5;if(n.find("BREATHE_IDLE")!=std::string::npos||n.find("IDLE_BREATHE")!=std::string::npos)return 4;return n.find("_IDLE")!=std::string::npos?3:1;}
/* Claude 2026-12-11 (step 216): the appearance scan reads raw u32s, so a stray id can win (STAG_BEETLE got ANIM_CREATURE_CHICKEN_NEW_IDLE).
 * Prefer animations sharing a word (>=4 letters, not CREATURE/LEVEL) with the definition name. */
inline int creatureNameBonus(const std::string& def,const std::string& anim){int bonus=0;size_t i=0;
 while(i<def.size()){size_t j=def.find('_',i);if(j==std::string::npos)j=def.size();std::string w=def.substr(i,j-i);i=j+1;
  if(w.size()>=4&&w!="CREATURE"&&w!="LEVEL"&&anim.find(w)!=std::string::npos)bonus=10;}
 return bonus;}
inline CreatureLoad loadCreatures(Input& wad,Input& names,Input& game,Input& graphics,const WorldLayout& layout,const std::vector<std::string>& levels,const std::vector<std::string>& templates={}){
 CreatureLoad out;DefinitionIndex index(names,game);MeshBankIndex bank(graphics,"MBANK_ALLMESHES");std::map<std::string,long> kindOf;std::map<uint32_t,size_t> meshOf;const uint32_t graphicTag=definitionTag("Graphic");
 /* Claude 2026-12-08 (step 141): kind loading as a lambda so cutscene-only definitions (bandits) can be loaded as limbo templates */
 auto kindFor=[&](const std::string& definition)->long{auto known=kindOf.find(definition);if(known!=kindOf.end())return known->second;long kind=-1;
    try{const bool thing=definition.rfind("OBJECT_",0)==0; /* step 321: animated objects (nymph thorns); their component list starts 12 bytes earlier */auto p=index.named(definition,thing?"OBJECT":"CREATURE").payload;uint32_t meshId=0;bool found=false;
     for(size_t k=5;k+12<=p.size();++k){uint32_t t;std::memcpy(&t,p.data()+k,4);if(t==graphicTag){std::memcpy(&meshId,p.data()+k+8,4);found=true;break;}}
     if(!found)throw std::runtime_error("no Graphic");const auto& e=bank.get(meshId);if(e.kind!=5)throw std::runtime_error("Graphic is not a skinned mesh: "+e.name);
     CreatureKind ck;ck.definition=definition;ck.mesh=e.name;auto m=meshOf.find(meshId);
     if(m==meshOf.end()){auto mesh=loadStaticMesh(graphics,e);if(mesh.bones.empty()||mesh.bones.size()>255)throw std::runtime_error("bone count unsupported"); /* step 217: >80 bones (WOOD_NYMPH) skin on the CPU path */out.meshes.push_back(std::move(mesh));m=meshOf.emplace(meshId,out.meshes.size()-1).first;}
     ck.meshIndex=m->second;
     {auto farMesh=loadStaticMeshLod(graphics,e,1);size_t farTris=0,nearTris=0;for(const auto& p:farMesh.primitives)farTris+=p.indices.size();for(const auto& p:out.meshes[ck.meshIndex].primitives)nearTris+=p.indices.size();
      if(farTris<nearTris*3/4&&!farMesh.bones.empty()&&farMesh.bones.size()<=80){out.meshes.push_back(std::move(farMesh));ck.farMeshIndex=long(out.meshes.size()-1);}}
     if(p.size()>=25){uint32_t ai;std::memcpy(&ai,p.data()+(thing?9:21),4);
      try{auto ap=readIndexedDefinitionPayload(names,game,ai,"CAppearanceDef").payload;int best=-1;std::string bestName;
       for(size_t k=0;k+4<=ap.size();++k){uint32_t v;std::memcpy(&v,ap.data()+k,4);if(v<10||v>20000)continue;const MeshEntry* a=nullptr;try{a=&bank.get(v);}catch(const std::exception&){continue;}
        if(a->kind!=6&&a->kind!=7)continue;int sc=creatureIdleScore(a->name);if(sc>=0)sc+=creatureNameBonus(definition,a->name);if(sc>best){best=sc;bestName=a->name;}}
       if(best>=0){ck.animation=loadAnimation(graphics,bestName);ck.idle=bestName;}}catch(const std::exception&){/* no appearance / anim: bind pose */}}
     // Claude 2026-11-30: clothing. The CREATURE payload lists components as {u32 tag, u32 def index, u32 owner} from offset 5;
     // the CCreatureDef component holds part-option records with MBANK_ALLMESHES ids (e.g. 8 HEAD / 4 TORSO / 4 LEGS for male villagers).
     // Record layout not fully decoded: ids are found by scanning for kind-5 meshes and grouped by name (_HEAD_/_TORSO_/_LEGS_).
     for(size_t o=9;o+4<=p.size()&&o<9+12*64;o+=12){uint32_t ci;std::memcpy(&ci,p.data()+o,4);if(index.typeOf(ci)!="CCreatureDef")continue;
      try{auto cp=index.indexed(ci,"CCreatureDef").payload;std::vector<uint32_t> ids[3];
       for(size_t k=0;k+4<=cp.size();++k){uint32_t v;std::memcpy(&v,cp.data()+k,4);if(v<10||v>30000)continue;const MeshEntry* m=nullptr;try{m=&bank.get(v);}catch(const std::exception&){continue;}if(m->kind!=5)continue;
        int g=m->name.find("_HEAD_")!=std::string::npos?0:m->name.find("_TORSO_")!=std::string::npos?1:m->name.find("_LEGS_")!=std::string::npos?2:-1;if(g<0)continue;if(std::find(ids[g].begin(),ids[g].end(),v)==ids[g].end())ids[g].push_back(v);}
       for(auto& group:ids){std::vector<size_t> opts;for(uint32_t id:group){auto mm=meshOf.find(id);if(mm==meshOf.end()){try{auto mesh=loadStaticMesh(graphics,bank.get(id));if(mesh.bones.empty()||mesh.bones.size()>80)continue;out.meshes.push_back(std::move(mesh));mm=meshOf.emplace(id,out.meshes.size()-1).first;}catch(const std::exception&){continue;}}opts.push_back(mm->second);}
        if(!opts.empty())ck.clothes.push_back(std::move(opts));}}catch(const std::exception&){}
      break;}
     out.kinds.push_back(std::move(ck));kind=long(out.kinds.size()-1);}
    catch(const std::exception& ex){out.skipped.push_back({definition,ex.what()});}
    kindOf.emplace(definition,kind);return kind;};
 for(const auto& level:levels){auto map=loadMapPlacements(wad,layout,level);
  for(const auto& r:map.records){if(r.kind!="AICreature"||!r.oriented)continue;long kind=kindFor(r.definition);
   if(kind<0)continue;CreatureSpawn s;s.kind=size_t(kind);s.script=r.script;s.section=r.section;s.uid=r.uid;s.definition=r.definition;s.model=coordinates::modelPlacement(coordinates::localToWorld(map.map.origin,r.position),r.up,r.forward,1,r.scale);
   s.placementKnown=true;s.placementRhs={r.up[0],r.up[1],r.up[2],r.forward[0],r.forward[1],r.forward[2]};s.placementScale=coordinates::modelScale(1,r.scale);
   s.phase=float(out.spawns.size()%7)*0.37f;{size_t n=out.spawns.size();const auto& cl=out.kinds[size_t(kind)].clothes;for(size_t g=0;g<cl.size();++g)s.clothes.push_back(cl[g][(n*7+g*3+n/3)%cl[g].size()]);}out.spawns.push_back(s);}}
 for(const auto& def:templates){bool placed=false;for(const auto& sp:out.spawns)if(sp.definition==def){placed=true;break;}if(placed)continue;long kind=kindFor(def);if(kind<0)continue;
  CreatureSpawn s;s.kind=size_t(kind);s.definition=def;s.uid="template:"+def;s.limbo=true;s.drawable=false;s.model=coordinates::Mat4{};s.model[0]=s.model[5]=s.model[10]=s.model[15]=1;
  {const auto& cl=out.kinds[size_t(kind)].clothes;for(size_t g=0;g<cl.size();++g)s.clothes.push_back(cl[g][(g*3)%cl[g].size()]);}out.spawns.push_back(s);}
 return out;}
}
