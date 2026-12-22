#pragma once
namespace slopport {
// Pixel-stage module only. The source lighting/tangent frame and shadow
// coordinates must be supplied by a separately verified vertex/world path.
inline const char* bumpShadowFragmentSource(){return
 "precision highp float;varying vec3 ambient;varying vec3 direct;varying vec3 tangentLight;varying vec2 uv;varying vec2 bumpUv;varying vec2 shadowUv;"
 "uniform highp sampler2D diffuse;uniform highp sampler2D bump;uniform highp sampler2D shadow;uniform vec4 outputFactor;uniform bool applyOutputFactor;uniform float cutout;"
 "void main(){vec4 base=texture2D(diffuse,uv);vec3 normal=2.0*texture2D(bump,bumpUv).rgb-1.0;float weight=clamp(dot(normal,2.0*tangentLight-1.0),0.0,1.0);"
 "vec3 illumination=clamp(ambient+weight*weight*texture2D(shadow,shadowUv).rgb*direct,0.0,1.0);if(applyOutputFactor)illumination*=clamp(outputFactor.rgb,-1.0,1.0);"
 "float alpha=floor(base.a*outputFactor.a*4096.0)/4096.0;if(cutout>=0.0&&floor(alpha*255.0+0.5)<=cutout)discard;gl_FragColor=vec4(clamp(2.0*base.rgb*illumination,0.0,1.0),alpha);}";
}
}
