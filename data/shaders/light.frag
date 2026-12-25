//#include shadow
//#include gi
//#include pbr
in vec2 uv; layout(location=0) out vec3 o; layout(binding=0) uniform sampler2D uA; layout(binding=1) uniform sampler2D uN; layout(binding=2) uniform sampler2D uM; layout(binding=3) uniform sampler2D uD; layout(binding=4) uniform sampler2D uAO; layout(binding=5) uniform sampler2D uRef;
void main(){
  float d=textureLod(uD,uv,0).r; if(d>=1.){ vec3 D=normalize(worldPos(uv,.5)-cam.xyz); o=skyTex(D,0.); if(D.y<.0) o=mix(textureLod(uSky,vec2(skyUV(D).x,.01),0).rgb,skyGnd.rgb,min(1.,-D.y*3.)); float s=dot(D,sunDir.xyz); if(sunDir.w>0.&&D.y>0.) o+=sunCol.rgb*smoothstep(.99985,.99995,s)*18.; return; }
  vec4 A=textureLod(uA,uv,0),n4=textureLod(uN,uv,0),m=textureLod(uM,uv,0); vec3 c=A.rgb*A.rgb; vec3 N=normalize(n4.xyz*2.-1.); int mode=int(n4.a*3.+.5); float R=m.r,Me=m.g; vec3 P=worldPos(uv,d); vec3 V=cam.xyz-P; float D=length(V); V/=D;
  vec3 f0=mix(vec3(.04),c,Me),alb=c*(1.-Me); float nv=max(dot(N,V),.02);
  vec2 hs=textureSize(uAO,0); vec2 tx=1./hs; vec2 b=uv*hs-.5; vec2 f=fract(b); vec2 u0=(floor(b)+.5)*tx; vec4 w=vec4((1.-f.x)*(1.-f.y),f.x*(1.-f.y),(1.-f.x)*f.y,f.x*f.y); float ao=0.,ws=0.; vec3 rf=vec3(0); float rs=0.; vec3 n0=N;
  for(int i=0;i<4;i++){ vec2 q=u0+vec2(i&1,i>>1)*tx; vec2 s=textureLod(uAO,q,0).rg; float k=w[i]*exp(-abs(s.y-D)/(D*.02+.02))+1e-5; ao+=s.x*k; ws+=k; vec4 r=textureLod(uRef,q,0); float kr=k*r.a*pow(max(dot(normalize(textureLod(uN,q,0).xyz*2.-1.),N),0.),8.)+1e-7*r.a; rf+=r.rgb*kr; rs+=kr; }
  ao=ao/ws; ao=mix(1.,ao,opts.z)*A.a; float ang=ignT(gl_FragCoord.xy)*6.2832; bool in_=indoor(P); vec3 L0=vec3(0);
  if(sunDir.w>0.){ float nl=dot(N,sunDir.xyz); float sh=0.; if(nl>0.||mode==1) sh=sunShadow(P,nl>0.?N:-N,ang,D<14.?4:3); if(sh>0.){ L0+=brdf(N,V,sunDir.xyz,alb,f0,max(R,.09))*sunCol.rgb*sh; if(mode==1) L0+=alb*vec3(1.05,1.15,.45)*sunCol.rgb*sh*(.10*max(-nl,0.)+.16*pow(max(dot(-V,sunDir.xyz),0.),4.)+.035); if(mode==2) L0+=alb*vec3(1.,.35,.2)*sunCol.rgb*sh*.03; } }
  ivec3 ci=ivec3(clamp(vec3(uv*vec2(16,9),log(max(D,.05)/clus.x)*clus.y),vec3(0),vec3(15,8,23))); uvec2 mk=clusters[ci.x+16*(ci.y+9*ci.z)];
  for(int k=0;k<2;k++){ uint q=mk[k]; while(q!=0u){ int i=findLSB(q); q&=q-1u; Light l=lights[i+k*32]; if(l.sh.y!=0&&in_!=(l.sh.y==1)) continue; vec3 L; float at; vec3 lc=lightAt(l,P,L,at); if(at*max(lc.r,max(lc.g,lc.b))<=2e-4) continue; float nl=dot(N,L); if(nl<=0.&&mode!=1) continue; if(l.sh.x>=0) at*=spotShadow(l.sh.x,P,N,ang,D<6.?3:2); vec3 b2=brdf(N,V,L,alb,f0,max(R,.14)); if(mode==1) b2+=alb*.05; L0+=b2*lc*at; } }
  vec3 amb; if(in_) amb=giEval(P+N*.32+V*.08,N,.667)*1.45; else { amb=hemi(N)*(1.+.0*c); for(int i=0;i<4;i++){ if(roomLo[i].w<=0.) continue; vec3 e=max(roomLo[i].xyz-P,P-roomHi[i].xyz); float k=smoothstep(roomLo[i].w,0.,max(max(e.x,e.y),e.z)); amb=mix(amb,roomAmb[i].w>.5?amb*roomAmb[i].rgb:roomAmb[i].rgb*(.8+.35*N.y),k); } }
  vec3 mb=max(vec3(ao),((ao*(2.0404*alb-.3324)+(-4.7951*alb+.6417))*ao+(2.7552*alb+.6903))*ao);
  L0+=alb*amb*mb/ (in_?1.:1.); 
  vec3 r=reflect(-V,N); vec3 sp; if(rs>1e-6){ sp=rf/rs; sp=sp/max(1.-luma(sp),.03); } else sp=vec3(0); vec3 rough=in_?giEval(P+N*.32,r,1.0)*.95:skyTex(r,3.+R*5.)*mix(.35,1.,ao); if(!in_) for(int i=0;i<4;i++) if(roomLo[i].w>0.&&all(greaterThan(P,roomLo[i].xyz))&&all(lessThan(P,roomHi[i].xyz))) rough=roomAmb[i].w>.5?rough*roomAmb[i].rgb:roomAmb[i].rgb; sp=mix(sp,rough,rs>1e-6?smoothstep(.42,.58,R):1.);
  float so=clamp(pow(nv+ao,exp2(-16.*R-1.))-1.+ao,0.,1.); L0+=sp*envB(f0,R,nv)*so*(mode==1?.35:1.);
  o=L0;
}
