//#include shadow
//#include gi
in vec2 uv; out vec4 o; layout(binding=0) uniform sampler2D uD;
void main(){ float d=textureLod(uD,uv,0).r; vec3 P=worldPos(uv,min(d,.99999)); vec3 V=P-cam.xyz; float D=length(V); V/=D; float M=min(D,75.); float j=ignT(gl_FragCoord.xy); const int K=12; vec3 S=vec3(0); float T=1.; float mu=dot(V,sunDir.xyz); float g=.62,ph=(1.-g*g)/pow(1.+g*g-2.*g*mu,1.5)/(4.*PI)+.035; float pt=0.;
  bool camIn=indoor(cam.xyz);
  for(int i=0;i<K;i++){ float s=(float(i)+j)/float(K); float t=M*s*s; float dt=max(t-pt,.001); pt=t; vec3 q=cam.xyz+V*t; bool in_=indoor(q); float den=in_?.020:fog.w*exp(-max(q.y+.5,0.)*.075)*(1.); vec3 a=in_?giEval(q,vec3(0),0.)*.30:fog.rgb*(skyHor.rgb*.32+skyUp.rgb*.10); vec3 sc=a; if(sunDir.w>0.) sc+=sunCol.rgb*ph*sunShadow(q,vec3(0),0.,1); float tr=exp(-den*dt); S+=T*(1.-tr)*sc; T*=tr; }
  if(D>75.){ float tr=exp(-fog.w*(D-75.)*.35*exp(-max(P.y,0.)*.02)); if(d>=1.) tr=1.; S+=T*(1.-tr)*fog.rgb*(skyHor.rgb*.62+sunCol.rgb*ph*.6); T*=tr; }
  o=vec4(S,T); }
