// AI-authored implementation from the documented BIGB wire format.
// Reference: BuffJesus/FableDecomp docs/formats/BIG.md (consulted 2026-11-23).
#include "bigb.hpp"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <memory>
#include <limits>
#ifdef __ANDROID__
#include <jni.h>
#include <unistd.h>
#endif
namespace slopport {
std::string inspect(FILE* file){
 Input input(file);auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB")throw std::runtime_error("Not a BIGB archive");if(h.u32()!=100)throw std::runtime_error("Unsupported BIGB version");uint32_t footer=h.u32(),footerSize=h.u32();if(footer<16)throw std::runtime_error("Invalid footer");
 auto directory=input.read(footer,footerSize);Cursor d{directory};uint32_t banks=d.u32();if(banks>1024)throw std::runtime_error("Too many banks");
 std::ostringstream out;out<<"BIGB v100 | "<<input.size<<" bytes | "<<banks<<" banks\n";uint64_t total=0;
 for(uint32_t b=0;b<banks;++b){
  std::string name=d.terminated();uint32_t version=d.u32(),count=d.u32(),offset=d.u32(),length=d.u32(),alignment=d.u32();
  if(count>1000000||total+count>1000000)throw std::runtime_error("Too many entries");if(offset<16||offset>footer||length>footer-offset)throw std::runtime_error("Invalid TOC range");if(!alignment||(alignment&(alignment-1)))throw std::runtime_error("Invalid bank alignment");
  auto toc=input.read(offset,length);Cursor c{toc};uint32_t stats=c.u32();if(stats==42)c.pos=0;else{if(stats>=1000)throw std::runtime_error("Invalid statistics header");uint64_t sum=0;for(uint32_t i=0;i<stats;++i){c.u32();sum+=c.u32();}if(sum!=count)throw std::runtime_error("Statistics count mismatch");}
  out<<name<<" v"<<version<<": "<<count<<" entries\n";
  for(uint32_t i=0;i<count;++i){
   if(c.u32()!=42)throw std::runtime_error("Invalid entry marker");uint32_t id=c.u32();c.u32();uint32_t bytes=c.u32(),payload=c.u32();c.u32();input.range(payload,bytes);if(bytes&&(payload<16||payload>footer||bytes>footer-payload))throw std::runtime_error("Invalid payload range");std::string entry=c.lp();c.u32();uint32_t deps=c.u32();if(deps>4096)throw std::runtime_error("Too many dependencies");for(uint32_t j=0;j<deps;++j)c.lp();uint32_t info=c.u32();c.skip(info);
   if(i<6)out<<"  #"<<id<<" "<<entry<<" ("<<bytes<<" B)\n";
  }
  if(c.pos!=toc.size())throw std::runtime_error("TOC has unexplained trailing bytes");total+=count;
 }
 if(d.pos!=directory.size())throw std::runtime_error("Footer has unexplained trailing bytes");out<<"PASS: "<<total<<" entries validated";return out.str();
}
}
#ifdef __ANDROID__
extern "C" JNIEXPORT jstring JNICALL Java_org_slopport_fable_MainActivity_inspectBank(JNIEnv* env,jclass,jint fd){
 try{int copy=dup(fd);if(copy<0)throw std::runtime_error("Cannot duplicate descriptor");FILE* raw=fdopen(copy,"rb");if(!raw){close(copy);throw std::runtime_error("Cannot open descriptor");}std::unique_ptr<FILE,decltype(&fclose)> file(raw,fclose);std::string text=slopport::inspect(file.get());return env->NewStringUTF(text.c_str());}
 catch(const std::exception& e){std::string error=std::string("FAIL: ")+e.what();return env->NewStringUTF(error.c_str());}
}
#else
int main(int argc,char** argv){if(argc!=2){fprintf(stderr,"usage: bigb-check archive.big\n");return 2;}try{std::unique_ptr<FILE,decltype(&fclose)> file(fopen(argv[1],"rb"),fclose);puts(slopport::inspect(file.get()).c_str());return 0;}catch(const std::exception& e){fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
#endif
