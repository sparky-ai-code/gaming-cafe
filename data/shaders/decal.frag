//#include mat
in V { vec3 wp; vec3 n; vec2 uv; flat uint inst; flat uint mat; vec3 lp; } v;
layout(location=0) out vec4 oA; layout(location=1) out vec4 oN; layout(location=2) out vec4 oM; layout(location=3) out vec4 oE;
void main(){ Inst I=insts[v.inst]; Mat M=mats[v.mat]; vec4 a=texAlb(M.tex.x,v.uv,dFdx(v.uv),dFdy(v.uv)); a.a*=I.misc.y; if(a.a<.01) discard; oA=vec4(sqrt(a.rgb*M.col.rgb),a.a); oN=vec4(0); oM=vec4(M.col.w,0,1,a.a); oE=vec4(0,0,0,a.a*.0); }
