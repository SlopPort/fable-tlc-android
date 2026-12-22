#pragma once
#include <GLES2/gl2.h>
#include <cstdint>

namespace slopport {
// Ordinary runtime flags=0: fading adds blend; full alpha uses BooleanAlpha routing.
inline bool normalMaterialBlendRequired(bool transparent,bool booleanAlpha,uint8_t drawAlpha=255){
 return drawAlpha<255||(transparent&&!booleanAlpha);
}
// Fixed retail value only for controlled GPU probes. The scene loads ENGINE
// settings from user data through engine-policy.hpp.
constexpr uint8_t retailPrimitiveAlphaRef=240;
inline uint8_t materialAlphaReference(uint8_t objectReference,uint8_t drawAlpha){
 return uint8_t((unsigned(objectReference)*unsigned(drawAlpha))>>8);
}
// Normal static-mesh pass observed at retail PC 0x00BA5260. Special passes
// and BooleanAlpha routing must be selected separately by the caller.
inline void normalMaterialBlend(bool transparent) {
 if(transparent){
  glEnable(GL_BLEND);
  glBlendEquation(GL_FUNC_ADD);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glDepthMask(GL_FALSE);
 }else{
  glDisable(GL_BLEND);
  glDepthMask(GL_TRUE);
 }
}
}
