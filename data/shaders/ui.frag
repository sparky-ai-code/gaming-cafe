// k.x: mode 0 rounded rect, 1 font, 2 icon, 3 image, 4 ring; k.y radius, k.z border, k.w softness
in vec2 uv; in vec4 c; in vec2 p; flat in vec4 r; flat in vec4 k; out vec4 o; layout(binding=0) uniform sampler2D uFont; layout(binding=1) uniform sampler2D uIcon; layout(binding=2) uniform sampler2D uImg;
void main(){ int m=int(k.x+.5); if(m==1){ float d=texture(uFont,uv).r; float w=fwidth(d)*.7+1e-4; o=vec4(c.rgb,c.a*smoothstep(.5-w-k.y*.2,.5+w,d+k.y*.2)); return; } if(m==2){ vec4 t=texture(uIcon,uv); o=vec4(t.rgb,t.a)*c; return; } 
  vec2 h=r.zw*.5,q=abs(p-r.xy-h)-h+k.y; float d=length(max(q,0.))+min(max(q.x,q.y),0.)-k.y; if(m==3){ vec4 t=texture(uImg,uv); o=t*c; o.a*=clamp(.5-d,0.,1.); return; }
  if(m==4){ vec2 e=p-r.xy; float R=length(e); float a=atan(e.x,-e.y)/6.28318; a=a<0.?a+1.:a; float g=clamp(.5+k.z*.5-abs(R-r.z),0.,1.); o=vec4(c.rgb,c.a*g*(a<=r.w?1.:.0)); return; }
  float a=k.w>0.?1.-smoothstep(-k.w,k.w,d):clamp(.5-d,0.,1.); if(k.z>0.) a*=clamp(d+k.z+.5,0.,1.); o=vec4(c.rgb,c.a*a); }
