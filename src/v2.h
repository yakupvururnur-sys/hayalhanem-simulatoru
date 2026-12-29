#pragma once
// V2 çizicisi: Blender'da kurulup ışığı işlenmiş odalar. Veriyi kabuk yükler (oda.bin), burada yalnız gölgelendirici ve geçişler var.
extern "C"{void v2man(int prog,int ch,int lod,int z,float r,float g,float b,float w);int v2ready();void v2draw(int prog,int pass);void v2sky(int prog,int on);}
static const char*VS_V=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec4 aN;layout(location=2)in vec4 aT;layout(location=3)in vec2 aU;layout(location=4)in vec2 aL;layout(location=5)in vec4 aC;layout(location=6)in vec4 aD;layout(location=7)in vec4 aA;
uniform mat4 uVP;uniform vec4 uMd[3];out vec3 P,N,C;out vec4 T,D;out vec2 U,L;out vec3 A;void main(){vec4 q=vec4(aP,1);P=vec3(dot(uMd[0],q),dot(uMd[1],q),dot(uMd[2],q));mat3 R=transpose(mat3(uMd[0].xyz,uMd[1].xyz,uMd[2].xyz));N=R*aN.xyz;T=vec4(R*aT.xyz,aT.w);U=vec2(aU.x,1.-aU.y);L=vec2(aL.x,1.-aL.y);C=aC.rgb*aC.rgb*2.;D=aD;A=aA.rgb;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_V=R"(in vec3 P,N,C;in vec4 T,D;in vec2 U,L;in vec3 A;uniform sampler2D uAl,uNm,uDM,uLp,uSu,uTV;uniform vec4 uMt,uMc;uniform ivec4 uFg;uniform float uPS;out vec4 O;
const float K=.365;
void main(){vec4 t=uFg.x>0?texture(uAl,U):vec4(1);if((uFg.w&1)>0&&t.a<.42)discard;vec3 al=pow(t.rgb,vec3(2.2))*uMc.rgb*C;vec3 n=normalize(N),ng;if(!gl_FrontFacing)n=-n;ng=n;float ro=uMt.x,me=uMt.z;
 if(uFg.y>0){vec3 m=texture(uNm,U).rgb;vec2 q=(m.xy*255.-128.)/127.*uMc.a;vec3 tt=T.xyz-n*dot(T.xyz,n);float l=dot(tt,tt);if(l>.01){tt/=sqrt(l);vec3 b=cross(n,tt)*(T.w<0.?-1.:1.);n=normalize(tt*q.x+b*q.y+n*sqrt(max(1.-dot(q,q),.05)));}ro=(m.b<.5?m.b/.47:(m.b-.53)/.47)*uMt.y;if(m.b>.51)me=1.;}
 ro=clamp(ro,.05,1.);{vec3 a=dFdx(n),b=dFdy(n);ro=sqrt(sqrt(clamp(ro*ro*ro*ro+min((dot(a,a)+dot(b,b))*.5,.18),0.,1.)));}
 if(uWx>.5&&uOut>.5&&kf(P)<.5&&n.y>.5&&(uFg.w&1)==0){float w=smoothstep(.5,.9,n.y);if(uWx<1.5){al*=1.-.35*w;ro=mix(ro,.18,w*.8);}else al=mix(al,vec3(.80,.83,.88),w*.85);}
 vec3 d,a;float s;if(uFg.z>0){d=texture(uDM,L).rgb;a=texture(uLp,L).rgb;s=texture(uSu,L).r;}else{d=D.rgb;a=A;s=D.a;}
 vec3 irr=K*16.*(d*d*uDay*2.1+a*a*mix(.02,1.,uLamp)*1.5)+vec3(.004,.005,.008);
 if(uOut>.5&&kf(P)>.5)irr+=K*16.*a*a*2.6+vec3(.075,.060,.045);bool dy=uFg.z<0;if(dy)irr=probe(P,n);
 vec3 v=normalize(uEye-P);float g0=max(dot(ng,uSun),.12),g1=max(dot(n,uSun),0.);float ps=uPS>.5&&s>.01?1.-shadow(P,ng):0.;float sv=s*8./.787*K*(uSunC.x/9.5)*(1.-ps);vec3 SC=vec3(1.,.80,.56);if(dy){float k=max(dot(ng,uSun),0.);sv=k>0.?shadow(P,ng)*uSunC.x/3.1416:0.;g0=1.;SC=uSunC/max(uSunC.x,.01);if(uSunC.x<.01)sv=0.;}
 vec3 sun=SC*sv*clamp(g1/g0,0.,1.7);if((uFg.w&1)>0)sun=SC*sv*.8;
 float nv=clamp(dot(n,v),.02,1.);vec3 F0=mix(vec3(.04),al,me);vec4 r4=ro*vec4(-1.,-.0275,-.572,.022)+vec4(1.,.0425,1.04,-.04);float a4=min(r4.x*r4.x,exp2(-9.28*nv))*r4.x+r4.y;vec2 AB=vec2(-1.04,1.04)*a4+r4.zw;
 float occ=clamp(dot(irr+sun*.3,vec3(.5)),0.,1.);occ=mix(occ,sqrt(occ),.5);
 if((uFg.w&2)>0){float f=.04+.96*pow(1.-nv,5.);vec3 r=envs(P,reflect(-v,n),.03);O=vec4(tone(r*f*1.6+al*irr*.03),clamp(f*1.3+.05,0.,1.));return;}
 if((uFg.w&4)>0){vec3 e=pow(texture(uTV,vec2(U.x,1.-U.y)).rgb,vec3(2.2))*1.15/uExp*1.3;O=fin(e+envs(P,reflect(-v,n),.15)*.03,0.);return;}
 vec3 c=al*(1.-me)*(irr+sun);
 if(uCube<.5)c+=envs(P,reflect(-v,n),1.22*pow(ro,.55))*(F0*AB.x+AB.y)*occ;
 {vec3 h=normalize(uSun+v);float nh=max(dot(n,h),0.),aa=max(ro*ro,.02),a2=aa*aa,dd=nh*nh*(a2-1.)+1.;float D0=a2/(3.1416*dd*dd);c+=F0*min(D0,40.)*SC*sv*3.1416*step(.001,g1)*.25/max(.25,nv+g1)*g1/g0*(1.-.6*ro);}
 c=mix(vec3(dot(c,vec3(.3,.6,.1))),c,.86);float gl=0.;if(uMt.w>0.){if((uFg.w&8)>0){c=al*uMt.w*K*mix(.02,1.,uLamp);gl=.45*uLamp;}else c+=al*uMt.w*.75/uExp*1.25;}
 O=fin(c,gl);})";
static Prog pV,pN;static int zN,zNv,zNb;static int uPSl;static bool v2init=true;
