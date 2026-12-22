#pragma once
#include <GLES2/gl2.h>
#include <jni.h>
#include <cstdint>
#include <array>
#include <stdexcept>
#include "material-state.hpp"
#include "transparent-order.hpp"
#include "material-draw.hpp"

namespace slopport {
struct MaterialProbeState {
  GLuint indexedBuffers[4]{};GLint element=0;
  GLint framebuffer=0,viewport[4]{},array=0,active=0,texture=0,program=0,enabled[3]{};
  GLint renderbuffer=0,depthFunction=0;GLfloat clearDepth=1;
  GLint srcRGB=0,dstRGB=0,srcAlpha=0,dstAlpha=0,equationRGB=0,equationAlpha=0;GLboolean write=true;
  GLboolean depth=false,blend=false,cull=false,scissor=false,dither=false;GLuint fbo=0,color=0,sample=0,vbo=0,depthBuffer=0;
  MaterialProbeState(){scissor=glIsEnabled(GL_SCISSOR_TEST);dither=glIsEnabled(GL_DITHER);glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING,&element);glGetIntegerv(GL_RENDERBUFFER_BINDING,&renderbuffer);glGetIntegerv(GL_DEPTH_FUNC,&depthFunction);glGetFloatv(GL_DEPTH_CLEAR_VALUE,&clearDepth);glGetBooleanv(GL_DEPTH_WRITEMASK,&write);glGetIntegerv(GL_BLEND_SRC_RGB,&srcRGB);glGetIntegerv(GL_BLEND_DST_RGB,&dstRGB);glGetIntegerv(GL_BLEND_SRC_ALPHA,&srcAlpha);glGetIntegerv(GL_BLEND_DST_ALPHA,&dstAlpha);glGetIntegerv(GL_BLEND_EQUATION_RGB,&equationRGB);glGetIntegerv(GL_BLEND_EQUATION_ALPHA,&equationAlpha);glGetIntegerv(GL_FRAMEBUFFER_BINDING,&framebuffer);glGetIntegerv(GL_VIEWPORT,viewport);glGetIntegerv(GL_ARRAY_BUFFER_BINDING,&array);glGetIntegerv(GL_ACTIVE_TEXTURE,&active);glActiveTexture(GL_TEXTURE0);glGetIntegerv(GL_TEXTURE_BINDING_2D,&texture);glGetIntegerv(GL_CURRENT_PROGRAM,&program);depth=glIsEnabled(GL_DEPTH_TEST);blend=glIsEnabled(GL_BLEND);cull=glIsEnabled(GL_CULL_FACE);for(GLuint i=0;i<3;++i)glGetVertexAttribiv(i,GL_VERTEX_ATTRIB_ARRAY_ENABLED,&enabled[i]);}
  ~MaterialProbeState(){if(scissor)glEnable(GL_SCISSOR_TEST);else glDisable(GL_SCISSOR_TEST);if(dither)glEnable(GL_DITHER);else glDisable(GL_DITHER);scissor=glIsEnabled(GL_SCISSOR_TEST);dither=glIsEnabled(GL_DITHER);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,GLuint(element));glDeleteBuffers(4,indexedBuffers);glBindRenderbuffer(GL_RENDERBUFFER,GLuint(renderbuffer));glDepthFunc(GLenum(depthFunction));glClearDepthf(clearDepth);glDeleteRenderbuffers(1,&depthBuffer);glDepthMask(write);glBlendFuncSeparate(srcRGB,dstRGB,srcAlpha,dstAlpha);glBlendEquationSeparate(equationRGB,equationAlpha);glBindFramebuffer(GL_FRAMEBUFFER,GLuint(framebuffer));glViewport(viewport[0],viewport[1],viewport[2],viewport[3]);glBindBuffer(GL_ARRAY_BUFFER,GLuint(array));glUseProgram(GLuint(program));glBindTexture(GL_TEXTURE_2D,GLuint(texture));glActiveTexture(GLenum(active));if(depth)glEnable(GL_DEPTH_TEST);else glDisable(GL_DEPTH_TEST);if(blend)glEnable(GL_BLEND);else glDisable(GL_BLEND);if(cull)glEnable(GL_CULL_FACE);else glDisable(GL_CULL_FACE);for(GLuint i=0;i<3;++i){if(enabled[i])glEnableVertexAttribArray(i);else glDisableVertexAttribArray(i);}glDeleteBuffers(1,&vbo);glDeleteTextures(1,&sample);glDeleteTextures(1,&color);glDeleteFramebuffers(1,&fbo);}
};
// Explicit diagnostic only: runs on the owning GL thread, outside frame timing.
inline std::array<jint,49> probeMaterialShader(GLuint program,GLint matrix,GLint cutout,GLint opacity){
 if(!program||!glGetString(GL_VERSION))throw std::runtime_error("Material probe requires a current GL context");
 MaterialProbeState state;
 GLfloat oldMatrix[16]{},oldCutout=0,oldOpacity=0;glGetUniformfv(program,opacity,&oldOpacity);glGetUniformfv(program,matrix,oldMatrix);glGetUniformfv(program,cutout,&oldCutout);
 glGenFramebuffers(1,&state.fbo);glBindFramebuffer(GL_FRAMEBUFFER,state.fbo);glGenTextures(1,&state.color);glBindTexture(GL_TEXTURE_2D,state.color);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,64,64,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,state.color,0);
 glGenRenderbuffers(1,&state.depthBuffer);glBindRenderbuffer(GL_RENDERBUFFER,state.depthBuffer);glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT16,64,64);glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,state.depthBuffer);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)throw std::runtime_error("Material probe framebuffer incomplete");
 const GLfloat vertices[]={-1,-1,0,1,1,1,0,1, 1,-1,0,1,1,1,1,1, -1,1,0,1,1,1,0,0, 1,1,0,1,1,1,1,0};
 glGenBuffers(1,&state.vbo);glBindBuffer(GL_ARRAY_BUFFER,state.vbo);glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(3*sizeof(GLfloat)));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(6*sizeof(GLfloat)));for(GLuint i=0;i<3;++i)glEnableVertexAttribArray(i);
 glViewport(0,0,64,64);glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);glDisable(GL_CULL_FACE);glUseProgram(program);glUniform1f(opacity,1);const GLfloat identity[]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};glUniformMatrix4fv(matrix,1,GL_FALSE,identity);glUniform1f(cutout,-1);
 glGenTextures(1,&state.sample);glBindTexture(GL_TEXTURE_2D,state.sample);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 const GLubyte colors[]={255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,0,255};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,2,2,0,GL_RGBA,GL_UNSIGNED_BYTE,colors);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
 auto read=[](GLint x,GLint y){GLubyte rgba[4]{};glReadPixels(x,y,1,1,GL_RGBA,GL_UNSIGNED_BYTE,rgba);return jint((uint32_t(rgba[0])<<24)|(uint32_t(rgba[1])<<16)|(uint32_t(rgba[2])<<8)|rgba[3]);};
 std::array<jint,49> result{read(16,48),read(48,48),read(16,16),read(48,16),0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
 const GLubyte alpha[]={255,0,0,0, 0,255,0,255};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,2,1,0,GL_RGBA,GL_UNSIGNED_BYTE,alpha);glClearColor(0,0,1,1);glClear(GL_COLOR_BUFFER_BIT);glUniform1f(cutout,float(materialAlphaReference(retailPrimitiveAlphaRef,255)));glDrawArrays(GL_TRIANGLE_STRIP,0,4);result[4]=read(16,32);result[5]=read(48,32);
 const GLubyte fractional[]={255,0,0,85, 0,255,0,170};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,2,1,0,GL_RGBA,GL_UNSIGNED_BYTE,fractional);glClearColor(0,0,1,1);glClear(GL_COLOR_BUFFER_BIT);glUniform1f(cutout,-1);normalMaterialBlend(true);glDrawArrays(GL_TRIANGLE_STRIP,0,4);result[6]=read(16,32);result[7]=read(48,32);
 GLboolean write=GL_TRUE;glGetBooleanv(GL_DEPTH_WRITEMASK,&write);if(write||!glIsEnabled(GL_BLEND))throw std::runtime_error("Transparent material state not applied");
 // Geometry checks: nearer opaque rejects glass behind; glass must not
 // write depth; glass in front still blends against the opaque color.
 glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LESS);glClearDepthf(1);
 auto reset=[&](){normalMaterialBlend(false);glClearColor(0,0,1,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);};
 auto pane=[&](GLfloat z,const GLubyte* pixel,bool transparent){GLfloat transform[16];for(unsigned i=0;i<16;++i)transform[i]=identity[i];transform[14]=z;glUniformMatrix4fv(matrix,1,GL_FALSE,transform);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,pixel);normalMaterialBlend(transparent);glDrawArrays(GL_TRIANGLE_STRIP,0,4);};
 const GLubyte green[]={0,255,0,255},redGlass[]={255,0,0,85};
 reset();pane(-0.5f,green,false);pane(0.5f,redGlass,true);result[8]=read(32,32);
 reset();pane(-0.5f,redGlass,true);pane(0,green,false);result[9]=read(32,32);
 reset();pane(0.5f,green,false);pane(-0.5f,redGlass,true);result[10]=read(32,32);
 // Shared ordering helper, two colored layers, viewed from opposite sides.
 const std::vector<float> points={-1,-1,0.5f,1,-1,0.5f,0,1,0.5f,-1,-1,-0.5f,1,-1,-0.5f,0,1,-0.5f};const std::vector<uint16_t> indices={0,1,2,3,4,5};
 const GLubyte greenGlass[]={0,255,0,170};
 for(unsigned side=0;side<2;++side){coordinates::Mat4 view{};for(unsigned i=0;i<16;++i)view[i]=identity[i];view[10]=side?-1.0f:1.0f;view[14]=-2;auto ordered=transparentOrder(points,indices,view);reset();for(size_t t=0;t<ordered.size();t+=3){bool red=ordered[t]<3;float worldZ=red?0.5f:-0.5f;pane((side?1.0f:-1.0f)*worldZ,red?redGlass:greenGlass,true);}result[11+side]=read(32,32);}
 const std::vector<uint16_t> redIndices={0,1,2,3,4,5},greenIndices={0,1,2};const std::vector<float> middle={-1,-1,0,1,-1,0,0,1,0};coordinates::Mat4 view{};for(unsigned i=0;i<16;++i)view[i]=identity[i];view[14]=-2;
 auto multi=transparentQueue({{&points,&redIndices,view},{&middle,&greenIndices,view}});
 if(multi.runs.size()!=3||multi.runs[0].source!=0||multi.runs[1].source!=1||multi.runs[2].source!=0||multi.runs[2].first!=3)throw std::runtime_error("Interleaved transparent queue routing failed");
 reset();for(const auto& run:multi.runs){if(run.count!=3)throw std::runtime_error("Unexpected probe run size");uint16_t vertex=multi.indices[run.source][run.first];float z=run.source?0.0f:points[size_t(vertex)*3+2];pane(-z,run.source?greenGlass:redGlass,true);}result[13]=read(32,32);
 // Same indexed range submission as the scene, separate VBO/IBO per group.
 glGenBuffers(4,state.indexedBuffers);
 for(size_t source=0;source<2;++source){const auto& positions=source?middle:points;std::vector<float> packed;for(size_t i=0;i<positions.size();i+=3)packed.insert(packed.end(),{positions[i],positions[i+1],positions[i+2],1,1,1,0.5f,0.5f});glBindBuffer(GL_ARRAY_BUFFER,state.indexedBuffers[source*2]);glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(packed.size()*sizeof(float)),packed.data(),GL_STATIC_DRAW);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,state.indexedBuffers[source*2+1]);const auto& ordered=multi.indices[source];glBufferData(GL_ELEMENT_ARRAY_BUFFER,GLsizeiptr(ordered.size()*sizeof(uint16_t)),ordered.data(),GL_STATIC_DRAW);}
 reset();GLfloat projection[16];for(unsigned i=0;i<16;++i)projection[i]=identity[i];projection[10]=-1;glUniformMatrix4fv(matrix,1,GL_FALSE,projection);
 for(const auto& run:multi.runs){glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,run.source?greenGlass:redGlass);normalMaterialBlend(true);drawMaterialRange(state.indexedBuffers[run.source*2],state.indexedBuffers[run.source*2+1],run.first,GLsizei(run.count),true);}result[14]=read(32,32);
 // Exact boundary of default normal BooleanAlpha pass: GREATER than 239.
 glBindBuffer(GL_ARRAY_BUFFER,state.vbo);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(3*sizeof(GLfloat)));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(6*sizeof(GLfloat)));glUniformMatrix4fv(matrix,1,GL_FALSE,identity);reset();normalMaterialBlend(normalMaterialBlendRequired(true,true));GLboolean cutoutWrite=GL_FALSE;glGetBooleanv(GL_DEPTH_WRITEMASK,&cutoutWrite);if(!cutoutWrite||glIsEnabled(GL_BLEND))throw std::runtime_error("Combined flags must use opaque depth-writing cutout pass");glDisable(GL_DEPTH_TEST);glUniform1f(cutout,float(materialAlphaReference(retailPrimitiveAlphaRef,255)));
 const GLubyte boundary[]={255,255,255,238,255,255,255,239,255,255,255,240};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,3,1,0,GL_RGBA,GL_UNSIGNED_BYTE,boundary);glDrawArrays(GL_TRIANGLE_STRIP,0,4);result[15]=read(10,32);result[16]=read(32,32);result[17]=read(54,32);
 reset();glDisable(GL_DEPTH_TEST);glUniform1f(opacity,128.0f/255.0f);glUniform1f(cutout,float(materialAlphaReference(retailPrimitiveAlphaRef,128)));normalMaterialBlend(normalMaterialBlendRequired(true,true,128));
 GLboolean fadedWrite=GL_TRUE;glGetBooleanv(GL_DEPTH_WRITEMASK,&fadedWrite);if(fadedWrite||!glIsEnabled(GL_BLEND))throw std::runtime_error("Faded cutout must blend without writing depth");
 const GLubyte faded[]={255,0,0,239,255,0,0,241,255,0,0,255};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,3,1,0,GL_RGBA,GL_UNSIGNED_BYTE,faded);glDrawArrays(GL_TRIANGLE_STRIP,0,4);result[18]=read(10,32);result[19]=read(32,32);result[20]=read(54,32);
 // Same controlled inputs as the original DX9 shader oracle on Windows.
 unsigned caseIndex=21;for(unsigned alpha:{255u,128u,64u,1u})for(unsigned sample:{0u,128u,238u,239u,240u,241u,255u}){reset();glDisable(GL_DEPTH_TEST);glUniform1f(opacity,float(alpha)/255.0f);glUniform1f(cutout,float(materialAlphaReference(retailPrimitiveAlphaRef,uint8_t(alpha))));normalMaterialBlend(normalMaterialBlendRequired(true,true,uint8_t(alpha)));const GLubyte pixel[]={255,0,0,GLubyte(sample)};glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,pixel);glDrawArrays(GL_TRIANGLE_STRIP,0,4);result[caseIndex++]=read(32,32);}
 GLenum error=glGetError();glUniformMatrix4fv(matrix,1,GL_FALSE,oldMatrix);glUniform1f(cutout,oldCutout);glUniform1f(opacity,oldOpacity);if(error!=GL_NO_ERROR)throw std::runtime_error("Material probe GL failure");return result;
}
}
