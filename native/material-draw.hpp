#pragma once
#include <GLES2/gl2.h>
#include <cstddef>
#include <cstdint>

namespace slopport {
// The caller binds the material shader, texture and depth/blend/cull state.
inline void drawMaterialRange(GLuint vertex,GLuint index,size_t first,GLsizei count,bool textured,bool normals=false){
 glBindBuffer(GL_ARRAY_BUFFER,vertex);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,index);
 GLsizei stride=(textured?(normals?11:8):6)*sizeof(float);
 glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,stride,nullptr);
 glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(3*sizeof(float)));
 if(textured){glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(6*sizeof(float)));glEnableVertexAttribArray(2);}
 if(normals){glVertexAttribPointer(3,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(8*sizeof(float)));glEnableVertexAttribArray(3);}else glDisableVertexAttribArray(3);
 glDrawElements(GL_TRIANGLES,count,GL_UNSIGNED_SHORT,reinterpret_cast<void*>(first*sizeof(uint16_t)));
}
}
