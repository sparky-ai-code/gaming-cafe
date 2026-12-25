//#include mat
in V { vec3 wp; vec3 n; vec2 uv; flat uint inst; flat uint mat; vec3 lp; } v;
layout(location=0) out vec4 oA; layout(location=1) out vec4 oN; layout(location=2) out vec4 oM; layout(location=3) out vec3 oE;
layout(binding=14) uniform sampler2DArray uScreens; layout(binding=15) uniform sampler2D uOS;
vec3 hue(float h){ return clamp(abs(fract(h+vec3(0,2./3.,1./3.))*6.-3.)-1.,0.,1.); }
void main(){
  Inst I=insts[v.inst]; Mat M=mats[v.mat]; uint F=uint(M.pbr.z); vec2 dx=dFdx(v.uv),dy=dFdy(v.uv);
  if((F&1024u)!=0u){ M=mats[uint(M.pbr.w)+uint(I.misc.x)]; }
#ifdef MASK
  dx*=.6; dy*=.6;
#endif
  vec4 a=texAlb(M.tex.x,v.uv,dx,dy);
#ifdef MASK
  if(a.a<.42) discard;
#endif
  vec3 N=normalize(v.n); vec3 V=normalize(cam.xyz-v.wp); 
#ifdef MASK
  if((F&64u)==0u&&!gl_FrontFacing) N=-N; 
#endif
  if(M.tex.y>=0){ vec3 dp1=dFdx(v.wp),dp2=dFdy(v.wp); vec3 p2=cross(dp2,N),p1=cross(N,dp1); vec2 d1=dFdx(v.uv),d2=dFdy(v.uv); vec3 T=p2*d1.x+p1*d2.x,Bt=p2*d1.y+p1*d2.y; float im=1./sqrt(max(max(dot(T,T),dot(Bt,Bt)),1e-20)); vec3 t=texNor(M.tex.y,v.uv,dx,dy); N=normalize(T*im*t.x-Bt*im*t.y+N*max(t.z,.2)); }
  vec3 arm=texArm(M.tex.z,v.uv,dx,dy); vec3 c=a.rgb*M.col.rgb; float R=clamp(arm.g*M.col.w,.04,1.),Me=(M.tex.z>=0?arm.b:1.)*M.pbr.x,ao=M.tex.z>=0?arm.r:1.;
  if((F&8u)!=0u) c*=I.ta.rgb; if((F&16u)!=0u) c*=I.tb.rgb;
  if(M.tex.x>=0&&(M.tex.x&0x10000)==0&&(F&1u)==0u&&I.misc.z>0.){ float m=fbm(v.wp.xz*.35+v.wp.y*.31+7.); c*=.72+.56*m; R=clamp(R*(.80+.4*vn(v.wp.xz*1.3+v.wp.y)),.05,1.); }
  if((F&512u)!=0u){ vec2 q=floor(v.uv*180.); float w=mod(q.x+q.y,4.)<2.?1.:.55; float fd=clamp(1.-max(length(dx),length(dy))*180.,0.,1.); c*=mix(.78,w,fd)*1.3; R=mix(.5,.35+.3*w,fd); }
  vec3 e=vec3(0); float mode=0.; float em=M.pbr.y;
  if((F&32u)!=0u){ vec3 L=I.led.a>.5?mix(hue(fract(cam.w*.06+v.lp.y*1.3-v.lp.x*3.5+I.misc.x*.13)),vec3(1),.06):I.led.rgb; e=L*em*I.misc.y; c=vec3(.6)*L+.02; }
  else if((F&128u)!=0u){ if(I.misc.x>=0.){ e=textureLod(uScreens,vec3(v.uv.x,v.uv.y,I.misc.x),0.).rgb*1.9; } c=vec3(.01); R=.22; Me=0.; }
  else if((F&256u)!=0u){ e=texture(uOS,vec2(v.uv.x,1.-v.uv.y)).rgb; e*=e*1.15*(.96+.04*sin(v.uv.y*768.*3.14)); c=vec3(.012); R=.12; Me=0.; }
  else if((F&2048u)!=0u) e=a.rgb*misc.y*2.2*I.misc.y;
  else if((F&4096u)!=0u) e=I.ta.rgb*em*I.misc.y;
  else if(em>0.) e=c*em*I.misc.y;
  if((F&64u)!=0u){ mode=1.; vec3 up=normalize(mix(N,normalize(v.wp-vec3(I.r0.w,I.r1.w,I.r2.w)-vec3(0,.3,0)+vec3(0,1.2,0)),.35)); N=dot(N,V)<0.?normalize(-N+up*.8):up; R=max(R,.5); }
  if((F&8192u)!=0u) mode=2.;
  oA=vec4(sqrt(clamp(c,0.,1.)),ao); oN=vec4(N*.5+.5,mode/3.); oM=vec4(R,Me,I.misc.z,1); oE=e;
}
