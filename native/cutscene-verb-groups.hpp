#pragma once
#include "cutscene-verbs.hpp"
namespace slopport {
// First matching known prefix in each normal-return comparison group; not handler effects.
inline std::array<std::string_view,4> cutsceneVerbGroups(std::string_view text){
 constexpr std::array<size_t,4> ends={79,80,99,184};std::array<std::string_view,4> out{};size_t begin=0;
 for(size_t group=0;group<4;++group){for(size_t i=begin;i<ends[group];++i){auto prefix=cutsceneVerbPrefixes[i];if(text.substr(0,prefix.size())==prefix){out[group]=prefix;break;}}begin=ends[group];}return out;
}
}
