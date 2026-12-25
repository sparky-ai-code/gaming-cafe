float dggx(float nh,float a){ float a2=a*a,d=(nh*a2-nh)*nh+1.; return a2/(PI*d*d+1e-6); }
float vsm(float nv,float nl,float a){ float a2=a*a; return .5/(nl*sqrt((-nv*a2+nv)*nv+a2)+nv*sqrt((-nl*a2+nl)*nl+a2)+1e-5); }
vec3 brdf(vec3 N,vec3 V,vec3 L,vec3 alb,vec3 f0,float r){ vec3 H=normalize(V+L); float nl=max(dot(N,L),0.),nv=abs(dot(N,V))+1e-4,nh=max(dot(N,H),0.),vh=max(dot(V,H),0.),a=max(r*r,.0025); vec3 F=f0+(1.-f0)*pow(1.-vh,5.); return (alb/PI*(1.-F)+F*dggx(nh,a)*vsm(nv,nl,a))*nl; }
vec3 envB(vec3 f0,float r,float nv){ vec4 c0=vec4(-1,-.0275,-.572,.022),c1=vec4(1,.0425,1.04,-.04),q=r*c0+c1; float a=min(q.x*q.x,exp2(-9.28*nv))*q.x+q.y; vec2 ab=vec2(-1.04,1.04)*a+q.zw; return f0*ab.x+ab.y; }
vec3 lightAt(Light l,vec3 p,out vec3 L,out float at){ vec3 d=l.posR.xyz-p; float D=length(d); L=d/max(D,1e-4); float w=clamp(1.-pow(D/l.posR.w,4.),0.,1.); at=w*w/(D*D+.06); float c=dot(-L,l.dirCos.xyz); if(l.dirCos.w>-1.) at*=smoothstep(l.dirCos.w,l.dirCos.w+.35,c); return l.col.rgb; }
