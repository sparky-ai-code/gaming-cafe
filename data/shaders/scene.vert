layout(location=0) in vec3 aP; layout(location=1) in vec4 aN; layout(location=2) in vec2 aUV; layout(location=3) in vec4 aC; layout(location=4) in uvec2 aI;
struct Inst { vec4 r0,r1,r2,ta,tb,led,misc; };
struct Mat { vec4 col; vec4 pbr; ivec4 tex; };
layout(std430,binding=0) readonly buffer Insts { Inst insts[]; };
layout(std430,binding=1) readonly buffer Mats { Mat mats[]; };
uniform mat4 uVP; uniform int uMain;
out V { vec3 wp; vec3 n; vec2 uv; flat uint inst; flat uint mat; vec3 lp; } v;
void main(){
  Inst I=insts[aI.x]; vec4 p=vec4(aP,1); vec3 w=vec3(dot(I.r0,p),dot(I.r1,p),dot(I.r2,p)); vec3 n=vec3(dot(I.r0.xyz,aN.xyz),dot(I.r1.xyz,aN.xyz),dot(I.r2.xyz,aN.xyz));
  uint fl=uint(mats[aI.y].pbr.z);
  if((fl&64u)!=0u&&I.misc.w>0.){ float t=cam.w; float k=I.misc.w*smoothstep(0.,1.5,aP.y+.25); vec2 g=vec2(sin(t*1.1+w.x*.35+w.z*.2),cos(t*.9+w.z*.4))*.045+vec2(sin(t*3.7+w.x*2.3+w.y*1.7),cos(t*4.3+w.z*2.1+w.y))*.016; w.xz+=g*k; w.y+=sin(t*3.1+w.x*3.)*.010*k; }
  v.wp=w; v.n=n; v.uv=aUV; v.inst=aI.x; v.mat=aI.y; v.lp=aP; gl_Position=(uMain==1?VP:uVP)*vec4(w,1);
}
