#pragma once
#include <string>
namespace slopport {
// Original word predicates are case-insensitive ASCII comparisons, not a
// generic Boolean conversion. Whitespace, numeric tokens and missing values
// do not match either word. Optional-argument defaults belong to each caller.
inline bool cutsceneWord(const std::string& value,const char* expected){
 size_t i=0;
 for(;expected[i];++i){
  if(i>=value.size())return false;unsigned char c=value[i];if(c>='A'&&c<='Z')c+=('a'-'A');
  if(c!=static_cast<unsigned char>(expected[i]))return false;
 }
 return i==value.size();
}
inline unsigned cutsceneTokenFlags(const std::string& value){
 return (cutsceneWord(value,"true")?1u:0u)|(cutsceneWord(value,"false")?2u:0u);
}
struct CutsceneCreateFlags {bool trackCreatedThing,attachScriptController;};
// Caller branches at 0x00CCC402..0x00CCC430, after successful CreateCreature.
inline CutsceneCreateFlags cutsceneCreateFlags(const std::string& fourth,const std::string& seventh){
 return {fourth.empty()||cutsceneWord(fourth,"true"),!cutsceneWord(seventh,"false")};
}
}
