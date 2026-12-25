layout(binding=10) uniform sampler3D uShR; layout(binding=11) uniform sampler3D uShG; layout(binding=12) uniform sampler3D uShB;
layout(binding=13) uniform sampler2D uSky;
bool indoor(vec3 p){ return all(greaterThan(p,giMin.xyz-vec3(.6,.3,.6)))&&all(lessThan(p,giMin.xyz+giSize.xyz+vec3(.6,.6,.6))); }
vec3 giUV(vec3 p){ vec3 g=(p-giMin.xyz)/giSize.xyz*vec3(giDim.xyz-1); return (clamp(g,vec3(0),vec3(giDim.xyz-1))+.5)/vec3(giDim.xyz); }
vec3 giEval(vec3 p,vec3 n,float k){ vec3 u=giUV(p); vec4 b=vec4(1,n*k); return max(vec3(dot(textureLod(uShR,u,0),b),dot(textureLod(uShG,u,0),b),dot(textureLod(uShB,u,0),b)),0.); }
vec3 skyTex(vec3 d,float l){ vec3 c=textureLod(uSky,skyUV(d),l).rgb; return d.y<0.?mix(c,skyGnd.rgb,min(1.,-d.y*5.)):c; }
// slab test against the simplified box scene
int trace(vec3 o,vec3 d,float tm,out float t,out vec3 n){
  vec3 iv=1./(d+vec3(equal(d,vec3(0)))*1e-6); t=tm; int h=-1; int N=int(clus.w);
  for(int i=0;i<N;i++){ vec3 a=(boxes[i].lo.xyz-o)*iv,b=(boxes[i].hi.xyz-o)*iv,mn=min(a,b),mx=max(a,b); float e=max(max(mn.x,mn.y),mn.z),x=min(min(mx.x,mx.y),mx.z); if(e<=x&&e>.0&&e<t){ t=e; h=i; n=-sign(d)*vec3(equal(mn,vec3(e))); } }
  return h;
}
bool occluded(vec3 o,vec3 d,float tm){ vec3 iv=1./(d+vec3(equal(d,vec3(0)))*1e-6); int N=int(clus.w); for(int i=0;i<N;i++){ vec3 a=(boxes[i].lo.xyz-o)*iv,b=(boxes[i].hi.xyz-o)*iv,mn=min(a,b),mx=max(a,b); float e=max(max(mn.x,mn.y),mn.z),x=min(min(mx.x,mx.y),mx.z); if(e<=x&&x>0.&&e<tm) return true; } return false; }
vec3 boxShade(int h,vec3 q,vec3 n){ return boxes[h].emi.rgb+boxes[h].alb.rgb*giEval(q+n*.25,n,.667); }
vec3 traceSpec(vec3 o,vec3 d){ float t; vec3 n; int h=trace(o,d,60.,t,n); if(h<0) return skyTex(d,2.); vec3 q=o+d*t; vec3 c=boxShade(h,q,n); if(sunDir.w>0.){ float nl=dot(n,sunDir.xyz); if(nl>0.&&!occluded(q+n*.02,sunDir.xyz,40.)) c+=boxes[h].alb.rgb*sunCol.rgb*nl/PI; } return c; }
