#pragma once
#include "material-probe.hpp"

namespace slopport {
inline std::vector<uint8_t> probeMaterialGrid(GLuint program,GLint matrix,GLint cutout,GLint opacity){
 if(!program||!glGetString(GL_VERSION))throw std::runtime_error("Alpha grid requires current material context");
 MaterialProbeState state;
 struct Uniforms{GLuint p;GLint m,c,o;GLfloat transform[16]{},reference=0,alpha=0;
  Uniforms(GLuint program,GLint matrix,GLint cutout,GLint opacity):p(program),m(matrix),c(cutout),o(opacity){glGetUniformfv(p,m,transform);glGetUniformfv(p,c,&reference);glGetUniformfv(p,o,&alpha);}
  ~Uniforms(){glUseProgram(p);glUniformMatrix4fv(m,1,GL_FALSE,transform);glUniform1f(c,reference);glUniform1f(o,alpha);}
 } uniforms(program,matrix,cutout,opacity);
 glGenFramebuffers(1,&state.fbo);glBindFramebuffer(GL_FRAMEBUFFER,state.fbo);glGenTextures(1,&state.color);glBindTexture(GL_TEXTURE_2D,state.color);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,256,256,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,state.color,0);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)throw std::runtime_error("Alpha grid framebuffer incomplete");
 const GLfloat vertices[]={-1,-1,0,1,1,1,0,0, 1,-1,0,1,1,1,1,0, -1,1,0,1,1,1,0,1, 1,1,0,1,1,1,1,1};
 glGenBuffers(1,&state.vbo);glBindBuffer(GL_ARRAY_BUFFER,state.vbo);glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),nullptr);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(3*sizeof(GLfloat)));glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*sizeof(GLfloat),reinterpret_cast<void*>(6*sizeof(GLfloat)));for(GLuint i=0;i<3;++i)glEnableVertexAttribArray(i);
 glGenTextures(1,&state.sample);glBindTexture(GL_TEXTURE_2D,state.sample);for(auto key:{GL_TEXTURE_MIN_FILTER,GL_TEXTURE_MAG_FILTER})glTexParameteri(GL_TEXTURE_2D,key,GL_NEAREST);for(auto key:{GL_TEXTURE_WRAP_S,GL_TEXTURE_WRAP_T})glTexParameteri(GL_TEXTURE_2D,key,GL_CLAMP_TO_EDGE);std::vector<uint8_t> ramp(256*4);for(unsigned sample=0;sample<256;++sample){ramp[sample*4]=255;ramp[sample*4+3]=uint8_t(sample);}glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,256,1,0,GL_RGBA,GL_UNSIGNED_BYTE,ramp.data());
 glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_SCISSOR_TEST);glDisable(GL_DITHER);glClearColor(0,0,1,1);glClear(GL_COLOR_BUFFER_BIT);glUseProgram(program);const GLfloat identity[]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};glUniformMatrix4fv(matrix,1,GL_FALSE,identity);
 for(unsigned alpha=0;alpha<256;++alpha){glViewport(0,GLint(alpha),256,1);glUniform1f(opacity,float(alpha)/255);glUniform1f(cutout,float(materialAlphaReference(retailPrimitiveAlphaRef,uint8_t(alpha))));normalMaterialBlend(normalMaterialBlendRequired(true,true,uint8_t(alpha)));glDrawArrays(GL_TRIANGLE_STRIP,0,4);}
 std::vector<uint8_t> pixels(256*256*4);glReadPixels(0,0,256,256,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Alpha grid GL failure");return pixels;
}
}
