#pragma once
#include <GLES2/gl2.h>
#include <stdexcept>
namespace slopport {
inline GLuint createEnvironmentProgram(){
 const char* vertex="attribute vec3 p;attribute vec3 c;attribute vec2 u;attribute vec3 n;uniform mat4 m;uniform vec4 sphereX;uniform vec4 sphereY;varying vec3 light;varying vec2 uv;varying vec2 environmentUv;void main(){gl_Position=m*vec4(p,1.0);light=c;uv=u;environmentUv=vec2(dot(vec4(n,1.0),sphereX),dot(vec4(n,1.0),sphereY));}";
 const char* fragment="precision highp float;varying vec3 light;varying vec2 uv;varying vec2 environmentUv;uniform highp sampler2D tex;uniform highp sampler2D reflection;uniform vec4 outputFactor;uniform vec4 inputFactor;uniform float cutout;void main(){vec4 base=texture2D(tex,uv);float alpha=floor(base.a*outputFactor.a*4096.0)/4096.0;if(cutout>=0.0&&floor(alpha*255.0+0.5)<=cutout)discard;vec3 rgb=2.0*base.rgb*light*clamp(outputFactor.rgb,-1.0,1.0)+texture2D(reflection,environmentUv).rgb*clamp(inputFactor.rgb,-1.0,1.0);gl_FragColor=vec4(clamp(rgb,0.0,1.0),alpha);}";
 GLuint vs=0,fs=0,program=0;try{
  auto compile=[](GLenum kind,const char* text){GLuint shader=glCreateShader(kind);if(!shader)throw std::runtime_error("Environment shader requires GL context");glShaderSource(shader,1,&text,nullptr);glCompileShader(shader);GLint ok=0;glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);if(!ok){glDeleteShader(shader);throw std::runtime_error("Environment shader compile failed");}return shader;};
  vs=compile(GL_VERTEX_SHADER,vertex);fs=compile(GL_FRAGMENT_SHADER,fragment);program=glCreateProgram();glAttachShader(program,vs);glAttachShader(program,fs);glBindAttribLocation(program,0,"p");glBindAttribLocation(program,1,"c");glBindAttribLocation(program,2,"u");glBindAttribLocation(program,3,"n");glLinkProgram(program);GLint ok=0;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok)throw std::runtime_error("Environment shader link failed");glDeleteShader(vs);glDeleteShader(fs);return program;
 }catch(...){if(program)glDeleteProgram(program);if(vs)glDeleteShader(vs);if(fs)glDeleteShader(fs);throw;}
}
}
