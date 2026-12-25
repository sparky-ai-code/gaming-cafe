#version 450 core
#define PI 3.14159265
layout(std140,binding=0) uniform Frame {
  mat4 VP, VPnj, prevVP, invVP, view, invView;
  vec4 cam;        // xyz pos, w time
  vec4 res;        // internal w,h, 1/w,1/h
  vec4 outRes;     // output w,h,1/w,1/h
  vec4 sunDir;     // towards sun, w = intensity on/off
  vec4 sunCol; vec4 skyUp; vec4 skyHor; vec4 skyGnd;
  vec4 fog;        // rgb tint, w density
  vec4 misc;       // x frame index, y night 0..1, z exposure bias, w zNear
  mat4 casc[3]; vec4 cascR; // radii
  vec4 giMin, giSize; ivec4 giDim;
  vec4 proj;       // P00,P11, jitter xy
  vec4 clus;       // cluster zmin, log scale, nLights, nBoxes
  vec4 roomLo[4], roomHi[4], roomAmb[4]; // extra ambient zones (w of lo: mode)
  vec4 opts;       // x ssr on, y vol on, z ao on, w gi on
};
struct Light { vec4 posR; vec4 col; vec4 dirCos; ivec4 sh; };
layout(std430,binding=2) readonly buffer Lights { mat4 lightVP[8]; Light lights[]; };
layout(std430,binding=3) readonly buffer Clusters { uvec2 clusters[]; };
struct Box { vec4 lo; vec4 hi; vec4 alb; vec4 emi; };
layout(std430,binding=4) readonly buffer Boxes { Box boxes[]; };
float ign(vec2 p){ return fract(52.9829189*fract(dot(p,vec2(.06711056,.00583715)))); }
float ignT(vec2 p){ return ign(p+5.588238*mod(misc.x,64.)); }
float h12(vec2 p){ vec3 q=fract(vec3(p.xyx)*.1031); q+=dot(q,q.yzx+33.33); return fract((q.x+q.y)*q.z); }
vec2 h22(vec2 p){ vec3 q=fract(vec3(p.xyx)*vec3(.1031,.1030,.0973)); q+=dot(q,q.yzx+33.33); return fract((q.xx+q.yz)*q.zy); }
float vn(vec2 p){ vec2 i=floor(p),f=fract(p); f=f*f*(3.-2.*f); return mix(mix(h12(i),h12(i+vec2(1,0)),f.x),mix(h12(i+vec2(0,1)),h12(i+1.),f.x),f.y); }
float fbm(vec2 p){ float a=.5,s=0.; for(int i=0;i<5;i++){ s+=a*vn(p); p=mat2(1.6,1.2,-1.2,1.6)*p; a*=.5; } return s; }
vec3 worldPos(vec2 uv,float d){ vec4 q=invVP*vec4(uv*2.-1.,d*2.-1.,1.); return q.xyz/q.w; }
float luma(vec3 c){ return dot(c,vec3(.2126,.7152,.0722)); }
vec2 skyUV(vec3 d){ return vec2(atan(d.z,d.x)/(2.*PI)+.5, sqrt(clamp(d.y,0.,1.))); }
vec3 hemi(vec3 n){ float t=n.y; vec3 h=t>0.?mix(skyHor.rgb,skyUp.rgb,t):mix(skyHor.rgb*.75,skyGnd.rgb,min(1.,-t*1.5)); return mix(vec3(luma(h)),h,.5)*1.3; }
