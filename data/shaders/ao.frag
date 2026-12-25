in vec2 uv; out vec2 o; layout(binding=0) uniform sampler2D uD; layout(binding=1) uniform sampler2D uN;
void main(){ float d=textureLod(uD,uv,0).r; if(d>=1.){ o=vec2(1,1000); return; } vec3 P=worldPos(uv,d); vec3 N=normalize(textureLod(uN,uv,0).xyz*2.-1.); vec3 V=cam.xyz-P; float D=length(V); V/=D; o.y=D; P+=N*.004*D*.3;
  float R=clamp(.55,.0,D*.5); float sr=R*proj.y*.5/D; vec2 px=gl_FragCoord.xy; float r0=ignT(px),r1=fract(r0+.5+ign(px.yx)*.5); float occ=0.; const int S=3,K=4;
  for(int s=0;s<S;s++){ float a=(float(s)+r0)*PI/float(S)*2.; vec2 dir=vec2(cos(a)*proj.x/proj.y,sin(a))*sr; float mh=0.12;
    for(int k=0;k<K;k++){ float t=(float(k)+r1)/float(K); t*=t; vec2 q=uv+dir*(t+.02); float dd=textureLod(uD,q,0).r; vec3 H=worldPos(q,dd)-P; float L=length(H); float h=dot(H,N)/max(L,1e-4)*clamp(1.6-L/R*1.3,0.,1.); mh=max(mh,h); }
    occ+=mh-.12; }
  o.x=clamp(1.-occ/float(S)*1.25,0.,1.); o.x*=o.x>.0?1.:0.; }
