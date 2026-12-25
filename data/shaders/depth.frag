//#include mat
in V { vec3 wp; vec3 n; vec2 uv; flat uint inst; flat uint mat; vec3 lp; } v;
void main(){ if(texAlb(mats[v.mat].tex.x,v.uv,dFdx(v.uv),dFdy(v.uv)).a<.4) discard; }
