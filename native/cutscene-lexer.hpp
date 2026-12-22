#pragma once
#include <array>
#include <string>
#include <stdexcept>
namespace slopport {
// Lexical stage only: substitution, prefix dispatch and execution follow separately.
class CutsceneLexer {
 std::array<std::string,12> arguments;
public:
 std::array<std::string,14> parse(const std::string& line){
  if(line.size()>32768)throw std::runtime_error("Cutscene line size limit");
  for(unsigned char c:line)if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene line character");
  auto next=arguments;for(size_t i=0;i<10;++i)next[i].clear();
  std::array<std::string,14> out;const auto dot=line.find('.'),space=line.find(' ');
  if(dot!=std::string::npos&&space!=std::string::npos&&space>dot){out[0]=line.substr(0,dot);out[1]=line.substr(dot);}
  else out[1]=line.substr(0,space);
  if(space!=std::string::npos){size_t argument=0;bool quoted=false;
   for(size_t i=space+1;i<line.size();++i){const char c=line[i];
    if(c=='\'')quoted=!quoted;
    else if(c==','&&!quoted)argument=(argument+1)%12;
    else if(c!=' '||quoted){if(next[argument].size()>=65536)throw std::runtime_error("Cutscene accumulated argument limit");next[argument].push_back(c);}
   }
  }
  for(size_t i=0;i<12;++i)out[2+i]=next[i];arguments.swap(next);return out;
 }
};
}
