layout(location=0) in vec2 aP; layout(location=1) in vec2 aUV; layout(location=2) in vec4 aC; layout(location=3) in vec4 aR; layout(location=4) in vec4 aK; uniform vec2 uSz; out vec2 uv; out vec4 c; out vec2 p; flat out vec4 r; flat out vec4 k;
void main(){ uv=aUV; c=aC; p=aP; r=aR; k=aK; gl_Position=vec4(aP.x/uSz.x*2.-1.,1.-aP.y/uSz.y*2.,0,1); }
