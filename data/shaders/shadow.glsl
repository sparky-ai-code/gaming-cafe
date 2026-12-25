layout(binding=8) uniform sampler2DArrayShadow uSunSh;
layout(binding=9) uniform sampler2DArrayShadow uSpotSh;
const vec2 VOG[8]=vec2[](vec2(.25,0),vec2(-.319,.292),vec2(.049,-.557),vec2(.402,.524),vec2(-.739,-.130),vec2(.699,-.445),vec2(-.234,.870),vec2(-.446,-.859));
float sunShadow(vec3 p,vec3 n,float ang,int taps){
  float d=distance(p,cam.xyz); int c=d<cascR.x*.92?0:(d<cascR.y*.92?1:2); if(d>cascR.z*.98) return 1.;
  float tx=2.*cascR[c]/float(textureSize(uSunSh,0).x); vec3 q=p+n*tx*(1.6+1.6*(1.-max(dot(n,sunDir.xyz),0.)));
  vec3 s=(casc[c]*vec4(q,1)).xyz*.5+.5; if(s.z>1.) return 1.; float sa=sin(ang),ca=cos(ang); mat2 R=mat2(ca,sa,-sa,ca); float r=(c==0?.013:c==1?.028:.06)/(2.*cascR[c]); r=max(r,1.1/float(textureSize(uSunSh,0).x)); float o=0.;
  for(int i=0;i<taps;i++) o+=texture(uSunSh,vec4(s.xy+R*VOG[i]*r,float(c),s.z-.0004)); return o/float(taps);
}
float spotShadow(int k,vec3 p,vec3 n,float ang,int taps){
  vec4 h=lightVP[k]*vec4(p+n*.03,1); if(h.w<=0.) return 1.; vec3 s=h.xyz/h.w*.5+.5; float sa=sin(ang),ca=cos(ang); mat2 R=mat2(ca,sa,-sa,ca); float o=0.; for(int i=0;i<taps;i++) o+=texture(uSpotSh,vec4(s.xy+R*VOG[i]*.007,float(k),s.z-.0012)); return o/float(taps);
}
