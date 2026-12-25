//#include mat
//#include shadow
//#include gi
//#include pbr
in V { vec3 wp; vec3 n; vec2 uv; flat uint inst; flat uint mat; vec3 lp; } v; out vec4 o;
void main(){ Mat M=mats[v.mat]; vec3 N=normalize(v.n),V=normalize(cam.xyz-v.wp); if(dot(N,V)<0.) N=-N; float nv=max(dot(N,V),0.); vec2 q=v.wp.xz*1.3+v.wp.y; float sm=fbm(q*2.)*.5+.5; vec3 r=reflect(-V,N+ (vec3(vn(q*3.),vn(q*3.+9.),vn(q*3.+5.))-.5)*.012); float F=.04+.96*pow(1.-nv,5.); vec3 c; if(indoor(v.wp)&&clus.w>0.) c=traceSpec(v.wp+N*.05,r); else c=skyTex(r,1.5)*(r.y<0.?.5:1.); float dk=M.col.r<.5?1.:0.; vec3 dirt=(indoor(v.wp)?giEval(v.wp+N*.3,N,.667):hemi(N))*.014*sm*(1.-dk); if(sunDir.w>0.) c+=sunCol.rgb*pow(max(dot(r,sunDir.xyz),0.),900.)*6.*sunShadow(v.wp,N,0.,1); o=vec4(c*F*1.15+dirt,mix(.93-.10*sm,.34,dk)*(1.-F)); }
