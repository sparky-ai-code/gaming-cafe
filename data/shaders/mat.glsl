struct Inst { vec4 r0,r1,r2,ta,tb,led,misc; };
struct Mat { vec4 col; vec4 pbr; ivec4 tex; }; // col.rgb,rough | metal,emis,flags,- | alb,nor,arm
layout(std430,binding=0) readonly buffer Insts { Inst insts[]; };
layout(std430,binding=1) readonly buffer Mats { Mat mats[]; };
layout(binding=0) uniform sampler2DArray uA0; layout(binding=1) uniform sampler2DArray uA1; layout(binding=2) uniform sampler2DArray uM0; layout(binding=3) uniform sampler2DArray uM1;
layout(binding=4) uniform sampler2DArray uN0; layout(binding=5) uniform sampler2DArray uN1; layout(binding=6) uniform sampler2DArray uR0; layout(binding=7) uniform sampler2DArray uR1;
vec4 texAlb(int id,vec2 uv,vec2 dx,vec2 dy){ if(id<0) return vec4(1); vec3 c=vec3(uv,float(id&0xffff)); if((id&0x20000)!=0) return (id&0x10000)==0?textureGrad(uM0,c,dx,dy):textureGrad(uM1,c,dx,dy); return (id&0x10000)==0?textureGrad(uA0,c,dx,dy):textureGrad(uA1,c,dx,dy); }
vec3 texNor(int id,vec2 uv,vec2 dx,vec2 dy){ if(id<0) return vec3(0,0,1); vec3 c=vec3(uv,float(id&0xffff)); vec2 n=((id&0x10000)==0?textureGrad(uN0,c,dx,dy).rg:textureGrad(uN1,c,dx,dy).rg)*2.-1.; return vec3(n,sqrt(max(0.,1.-dot(n,n)))); }
vec3 texArm(int id,vec2 uv,vec2 dx,vec2 dy){ if(id<0) return vec3(1); vec3 c=vec3(uv,float(id&0xffff)); return (id&0x10000)==0?textureGrad(uR0,c,dx,dy).rgb:textureGrad(uR1,c,dx,dy).rgb; }
