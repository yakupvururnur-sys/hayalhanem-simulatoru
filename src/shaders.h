#pragma once
#define HDR "#version 300 es\nprecision highp float;precision highp int;precision highp sampler2DShadow;precision highp sampler3D;\n"
static const char*COMMON=R"(
uniform vec3 uEye,uSun;uniform float uTime;uniform mat4 uSM;uniform sampler2DShadow uShadow;uniform samplerCube uEnv;uniform vec3 uBa,uBb,uBc;uniform float uCube,uFy;
uniform sampler3D uProbe;uniform int uFl;
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fbm(vec2 p){return vn(p)*.5+vn(p*2.1+3.)*.27+vn(p*4.3+7.)*.15;}
vec3 dec(vec3 c){return c*c*4.;}
float shadow(vec3 p,vec3 n){vec4 q=uSM*vec4(p+n*.02,1.);vec3 s=q.xyz*.5+.5;if(any(lessThan(s,vec3(0)))||any(greaterThan(s,vec3(1))))return 0.;float r=0.;
 for(int i=0;i<8;i++){float a=float(i)*2.399+h21(gl_FragCoord.xy)*6.28;vec2 o=vec2(cos(a),sin(a))*sqrt((float(i)+.5)/8.)*.0016;r+=texture(uShadow,vec3(s.xy+o,s.z-.0008));}return r/8.;}
vec3 probe(vec3 p,vec3 n){vec3 g=vec3((p.x+7.)/14.*14.,(p.y-uFy-.15)/2.7*3.,(p.z-.1)/8.8*10.);g=clamp(g,vec3(0),vec3(14,3,10));vec3 n2=n*n;vec3 r=vec3(0);vec3 uv=vec3((g.x+.5)/15.,(g.y+.5)/4.,0);
 float b=float(uFl*6);float f0=n.x>0.?1.:0.,f1=n.y>0.?3.:2.,f2=n.z>0.?5.:4.;
 r+=n2.x*dec(texture(uProbe,vec3(uv.xy,((b+f0)*11.+g.z+.5)/132.)).rgb);r+=n2.y*dec(texture(uProbe,vec3(uv.xy,((b+f1)*11.+g.z+.5)/132.)).rgb);r+=n2.z*dec(texture(uProbe,vec3(uv.xy,((b+f2)*11.+g.z+.5)/132.)).rgb);return r;}
vec3 envs(vec3 p,vec3 r,float ro){vec3 a=(uBb-p)/r,b=(uBa-p)/r;vec3 m=max(a,b);float t=min(min(m.x,m.y),m.z);vec3 d=p+r*max(t,0.)-uBc;return dec(textureLod(uEnv,d,ro*6.).rgb)*1.;}
vec3 tone(vec3 c){c*=1.3;c=(c*(2.51*c+.03))/(c*(2.43*c+.59)+.14);return pow(clamp(c,0.,1.),vec3(1./2.2));}
vec3 lit(vec3 p,vec3 n,vec3 al,vec3 irr,float ro,float f0,float metal){vec3 v=normalize(uEye-p);float nl=max(dot(n,uSun),0.);float sh=nl>0.?shadow(p,n):0.;vec3 sun=vec3(9.5,7.4,4.9)*nl*sh;
 float nv=max(dot(n,v),0.02);vec3 F0=mix(vec3(f0),al,metal);vec3 F=F0+(max(vec3(1.-ro),F0)-F0)*pow(1.-nv,5.);
 vec3 h=normalize(uSun+v);float nh=max(dot(n,h),0.),a=ro*ro,a2=a*a+.0004,d=nh*nh*(a2-1.)+1.;float D=a2/(3.1416*d*d);
 vec3 col=al*(1.-metal)*(irr+sun/3.1416);col+=F*D*sun*.25;if(uCube<.5){float occ=clamp(dot(irr,vec3(.4))*1.3,0.,1.);col+=envs(p,reflect(-v,n),ro)*F*occ;}return col;}
vec4 fin(vec3 c,float gl){return uCube>.5?vec4(sqrt(clamp(c/4.,0.,1.)),1.):vec4(tone(c)+(h21(gl_FragCoord.xy)-.5)/255.,gl);}
)";
static const char*VS_W=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 aUV;layout(location=3)in vec4 aC;
uniform mat4 uVP;out vec3 P,N;out vec4 U;out vec3 C;flat out int M;void main(){P=aP;N=aN;U=aUV;C=aC.rgb;M=int(aC.a+.5);gl_Position=uVP*vec4(aP,1.);})";
static const char*FS_W=R"(in vec3 P,N;in vec4 U;in vec3 C;flat in int M;uniform sampler2D uLM,uAtlas,uTV;out vec4 O;
vec2 wood(vec2 p,float s){float w=fbm(vec2(p.x*.9+s*13.,p.y*9.+s*7.));float g=sin((p.y*26.+w*9.+s*20.))*.5+.5;float f=vn(vec2(p.x*7.,p.y*190.));return vec2(mix(.72,1.18,g*.55+w*.45)*(.88+.2*f),g);}
void main(){vec3 n=normalize(N),al=C;vec3 q=P;q.y-=uFy;vec3 an=abs(n);vec2 uv=an.y>.7?q.xz:an.x>.7?q.zy:q.xy;float ro=.7,f0=.04,me=0.;vec3 e=vec3(0);float gl=0.;vec3 irr=dec(texture(uLM,U.xy).rgb);
 if(M==0){float g=fbm(uv*38.);al*=.97+.06*fbm(uv*1.7);n=normalize(n+(vec3(vn(uv*90.),vn(uv*90.+9.),vn(uv*90.+31.))-.5)*.035);if(an.y<.5&&q.y<.09){al=vec3(.17,.10,.06);ro=.45;float ed=smoothstep(.09,.082,q.y);al*=mix(1.5,1.,ed);}ro=.85+.1*g;}
 else if(M==1){float row=floor(uv.y/.14);float x=uv.x+h21(vec2(row,3.))*1.7;float k=floor(x/1.25);float id=h21(vec2(k,row));vec2 f=vec2(fract(x/1.25)*1.25,fract(uv.y/.14)*.14);vec2 w=wood(vec2(x,uv.y),id);al*=w.x*mix(.78,1.2,id);float g=min(min(f.x,1.25-f.x),min(f.y,.14-f.y));float s=smoothstep(.0,.0035,g);al*=mix(.35,1.,s);ro=.30+.16*w.y+.12*vn(uv*3.);n=normalize(n+vec3(w.y-.5,0,id-.5)*.012);}
 else if(M==2){vec2 p=an.y>.7?uv:(abs(dFdx(uv.x))>9.?uv:uv.yx);float s=h21(floor(C.rg*97.));p=an.y>.7?uv:uv.yx;vec2 w=wood(p*vec2(1.,1.2),s);al*=w.x;ro=.36+.12*w.y;}
 else if(M==3||M==10){float w=(sin(uv.x*1500.)*sin(uv.y*1500.))*.5+.5;float fw=fwidth(uv.x)*1500.;w=mix(w,.5,clamp(fw*.4,0.,1.));al*=.82+.3*w;al*=.9+.2*fbm(uv*9.);ro=.95;f0=.025;if(M==10){if(U.z>=0.){al=pow(texture(uAtlas,U.zw).rgb,vec3(2.2))*(.86+.25*w);}else{vec2 t=floor(uv/.5);al*=.85+.3*h21(t);al*=.75+.5*vn(uv*160.);vec2 f=abs(fract(uv/.5)-.5);al*=1.-.25*smoothstep(.495,.5,max(f.x,f.y));}}}
 else if(M==4){me=.85;ro=.34+.08*vn(uv*vec2(300.,3.));if(dot(C,vec3(1))<.45){me=0.;ro=.45;}if(C.r>.8){me=0.;ro=.4;}}
 else if(M==5||M==11||M==12){ro=M==11?.55:.42;}
 else if(M==6){if(an.y>.7&&C.b<.55){vec2 t=uv/.6;vec2 f=abs(fract(t)-.5);float id=h21(floor(t));float v=fbm(uv*2.2+id*9.);float vein=smoothstep(.06,.0,abs(fbm(uv*1.6+id*20.+v)-.45));al*=.86+.2*v+.08*id;al*=1.-.18*vein;float g=smoothstep(.496,.499,max(f.x,f.y));al*=1.-.45*g;ro=.12+.07*v+.5*g;}else{ro=.2;al*=.95+.08*fbm(uv*6.);}}
 else if(M==8){e=al*2.6;gl=.35;}
 else if(M==9){vec2 f=abs(fract(uv/.6)-.5);float g=smoothstep(.485,.495,max(f.x,f.y));al*=mix(1.,.72,g);al*=.95+.08*h21(floor(uv*220.));ro=.95;}
 if(M!=10&&M!=12&&U.z>=0.){vec3 t=pow(texture(uAtlas,U.zw).rgb,vec3(2.2));if(C.r<.04){e=t*1.15;al=vec3(.02);ro=.25;}else{al=t;ro=.45;}}
 if(M==12&&U.z>=0.){vec3 t=pow(texture(uTV,U.zw).rgb,vec3(2.2));e=t*1.1;al=vec3(.02);ro=.18;}
 vec3 c=lit(P,n,al,irr,ro,f0,me)+e;O=fin(c,gl);})";
static const char*FS_Z=HDR "void main(){}";
// Eşya şekilleri (örneklemeli)
static const char*VS_I=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 r0;layout(location=3)in vec4 r1;layout(location=4)in vec4 r2;layout(location=5)in vec4 iC;
uniform mat4 uVP;out vec3 P,N,L;flat out vec4 C;void main(){vec4 p=vec4(aP,1.);P=vec3(dot(r0,p),dot(r1,p),dot(r2,p));mat3 m=transpose(mat3(r0.xyz,r1.xyz,r2.xyz));vec3 s=vec3(dot(m[0],m[0]),dot(m[1],m[1]),dot(m[2],m[2]));N=m*(aN/s);L=aP;C=iC;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_I=R"(in vec3 P,N,L;flat in vec4 C;out vec4 O;void main(){vec3 n=normalize(N),al=C.rgb;float ro=.4,me=0.,f0=.04;vec3 e=vec3(0);float gl=0.;int m=int(C.a+.5);
 if(m==1){me=.95;ro=.22;}if(m==2){ro=.08;f0=.06;}if(m==3){e=al*3.;gl=.6;}if(m==4){ro=.75;al*=.7+.5*vn(L.xy*8.);if(!gl_FrontFacing)n=-n;}if(m==5){ro=.9;}
 O=fin(lit(P,n,al,probe(P,n),ro,f0,me)+e,gl);})";
// İnsan
static const char*VS_H=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 aB;layout(location=3)in vec4 aX;
uniform mat4 uVP;uniform vec4 uB[42];out vec3 P,N,R;out vec4 X;
void main(){ivec2 b=ivec2(aB.xy+.5)*3;vec4 a=uB[b.x]*aB.z+uB[b.y]*aB.w,c=uB[b.x+1]*aB.z+uB[b.y+1]*aB.w,d=uB[b.x+2]*aB.z+uB[b.y+2]*aB.w;vec4 p=vec4(aP,1.);P=vec3(dot(a,p),dot(c,p),dot(d,p));N=vec3(dot(a.xyz,aN),dot(c.xyz,aN),dot(d.xyz,aN));R=aP;X=aX;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_H=R"(in vec3 P,N,R;in vec4 X;uniform vec3 uPal[6];uniform vec4 uTr;uniform float uBlink;out vec4 O;
void main(){vec3 n=normalize(N);float ro=.55,f0=.035;vec3 al=uPal[0];vec3 r=R;float ax=abs(r.x);bool skin=true;
 if(X.w>.5){ // kafa
  vec3 fp=vec3(ax,r.y,r.z);
  al*=1.+.10*(vn(r.xy*70.)-.5);float cheek=smoothstep(.035,.0,length(fp-vec3(.042,1.598,-.075)));al=mix(al,al*vec3(1.13,.82,.76),cheek*.5);
  float lip=length((fp-vec3(0,1.560,-.093))/vec3(.024,.0085,.03));al=mix(al*vec3(1.02,.66,.60),al,smoothstep(.75,1.1,lip));al*=1.-.55*smoothstep(.0012,.0,abs(r.y-1.5605))*smoothstep(.024,.018,ax)*step(r.z,-.07);
  vec2 ed=(vec2(ax,r.y)-vec2(.0315,1.632));float ey=length(ed/vec2(.0145,.0068*(1.-uBlink)+.0004));
  if(r.z<-.05){al*=mix(.62,1.,smoothstep(1.,1.9,ey));if(ey<1.){float i=length(vec2(ax-.0315,r.y-1.632));al=mix(vec3(.62,.59,.55),uPal[5],smoothstep(.0062,.0054,i));al=mix(al,vec3(.004),smoothstep(.0028,.0022,i));al*=.65+.35*smoothstep(1.,.55,ey);if(length(vec2(r.x-(r.x>0.?.0315:-.0315)+.002,r.y-1.6345))<.0013)al=vec3(1.6);ro=.12;skin=false;}
   float bx=(ax-.032)/.021;float br=abs(r.y-(1.6515-.004*bx*bx+.0015*bx));float bm=smoothstep(.0052,.0028,br)*smoothstep(1.1,.8,abs(bx));al=mix(al,uPal[4],bm*.9);}
  float st=(vn(vec2(atan(r.x,r.z)*60.,r.y*50.))-.5);
  float hr=smoothstep(.0012,-.0012,X.x+st*.0035);float bd=smoothstep(.0015,-.0025,X.y+st*.005)*uTr.x;
  float hs=max(hr*(1.-uTr.y*0.),bd);if(hs>.02){float s=vn(vec2(atan(r.x,r.z)*140.,r.y*30.));al=mix(al,uPal[4]*(.65+.8*s),hs);ro=mix(ro,.62,hs);n=normalize(n+vec3(s-.5,0,s-.5)*.5*hs);}
  if(uTr.y>.5&&r.y-1.694+(r.z)*.10>0.){al=vec3(.72,.70,.64)*(.85+.25*(sin(r.x*900.)*sin(r.y*900.)*.5+.5));ro=.9;skin=false;n=normalize(N);}
 }else{ float arm=X.z;
  if(arm>.5&&X.x>.0){}else{skin=false;ro=.88;f0=.02;float fold=fbm(vec2(atan(r.x,r.z)*2.,r.y*5.)+uPal[1].xy*30.);
   if(arm<.5&&r.y<.955){al=uPal[2];if(r.y<.095+.02*step(-.02,r.z)*0.){al=uPal[3];ro=.4;f0=.04;if(r.y<.022)al=vec3(.02);}else{float cr=smoothstep(.004,.0,abs(ax-.095))*step(r.z,0.)*smoothstep(.8,.6,r.y);al*=1.+.35*cr;}}
   else if(arm<.5&&r.y<.985){al=vec3(.035,.022,.016);ro=.4;if(ax<.02&&r.z<0.){al=vec3(.5);ro=.25;}}
   else{al=uPal[1];float pl=smoothstep(.0015,.0,abs(ax-.014))*step(r.z,0.)*step(arm,.5);al*=1.-.3*pl;if(arm<.5&&r.z<0.&&ax<.006&&fract(r.y/.085)<.12)al=vec3(.75);
    if(uTr.z>.5&&arm<.42){float v=.012+max(0.,(r.y-1.20))*.32;if(r.z>0.||ax>v){al=uPal[3+0]*0.+vec3(uTr.w)*vec3(1.,1.03,1.1);if(r.z<0.&&abs(ax-v)<.004)al*=.5;}}}
   al*=.80+.4*fold;n=normalize(n+(vec3(fold,vn(r.yx*vec2(24.,40.)),fold)-.45)*.22);al*=.96+.07*sin(r.x*1300.)*sin(r.y*1300.)*clamp(1.5-fwidth(r.y)*1300.,0.,1.);}
 }
 vec3 irr=probe(P,n);if(skin){irr=mix(irr,probe(P,normalize(n+uSun*.4))*vec3(1.12,.96,.9),.45);}
 O=fin(lit(P,n,al,irr,ro,f0,0.),0.);})";
static const char*VS_F=HDR "out vec2 V;void main(){vec2 p=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);V=p*.5+.5;gl_Position=vec4(p,1.,1.);}";
static const char*FS_S=R"(in vec2 V;uniform vec3 uF,uR,uU;out vec4 O;void main(){vec2 p=V*2.-1.;vec3 d=normalize(uF+uR*p.x+uU*p.y);float t=clamp(d.y*1.6+.1,0.,1.);vec3 c=mix(vec3(2.7,2.6,2.5),vec3(1.0,1.6,2.7),t);
 float cl=fbm(d.xz/max(d.y+.12,.05)*1.2+uTime*.004);c=mix(c,vec3(3.1),smoothstep(.45,.7,cl)*smoothstep(.0,.25,d.y)*.8);
 float a=atan(d.x,-d.z);float mt=.035+.05*fbm(vec2(a*3.,2.))+.012*vn(vec2(a*30.,1.));float y=d.y-(uFy<-1.?.06:.0);if(y<mt)c=mix(vec3(1.0,1.2,1.5),vec3(1.5,1.6,1.75),clamp(y/mt,0.,1.));
 for(int k=0;k<3;k++){float s=float(k),w=22.-s*5.;float i=floor(a*w+s*7.),f=fract(a*w+s*7.);float h=(.015-.05*s)+.09*h21(vec2(i,s+3.));if(uFy<-1.)h+=.10;if(y<h){vec3 b=mix(vec3(.95,.80,.62),vec3(.85,.62,.48),h21(vec2(i,s+9.)))*(1.15-.18*s);vec2 q=vec2(f*5.,(h-y)*(150.-s*30.));vec2 g=fract(q);if(g.x>.25&&g.x<.72&&g.y>.3&&g.y<.8&&q.y>.4)b*=.5;if(h-y<.004)b=vec3(.75,.33,.2);b*=.8+.3*step(f,.75);c=mix(b,vec3(1.6,1.65,1.7),.30-.12*s);}}
 float tr=-.10+.05*fbm(vec2(a*14.,5.))+(uFy<-1.?.035:0.);if(y<tr)c=mix(vec3(.10,.17,.06),vec3(.35,.45,.17),fbm(vec2(a*60.,d.y*60.)));
 O=fin(c*.46,.0);})";
static const char*VS_G=HDR "layout(location=0)in vec3 aP;uniform mat4 uVP;out vec3 P;void main(){P=aP;gl_Position=uVP*vec4(aP,1.);}";
static const char*FS_G=R"(in vec3 P;out vec4 O;void main(){vec3 v=normalize(uEye-P);vec3 n=vec3(sign(v.x),0,0);float f=.05+.95*pow(1.-abs(v.x),5.);vec3 r=envs(P,reflect(-v,n),.03);float b=smoothstep(.04,.0,abs(P.y-1.25)-.09)*.0;O=vec4(tone(r*f+vec3(.01,.014,.013))*.9,clamp(f*.8+.05+b,0.,1.));})";
static const char*VS_B=HDR "layout(location=0)in vec3 aP;layout(location=1)in vec3 aQ;uniform mat4 uVP;out vec3 Q;void main(){Q=aQ;gl_Position=uVP*vec4(aP,1.);}";
static const char*FS_B=HDR "in vec3 Q;out vec4 O;void main(){float d=length(Q.xy);O=vec4(0,0,0,Q.z*pow(max(1.-d,0.),1.6));}";
static const char*FS_BL=HDR "in vec2 V;uniform sampler2D uT;uniform vec4 uD;out vec4 O;void main(){if(uD.z>.5){vec3 s=vec3(0);for(int i=0;i<4;i++){vec4 t=texture(uT,V+uD.xy*vec2(i&1,i>>1)*2.-uD.xy);float l=max(t.r,max(t.g,t.b));s+=t.rgb*max(t.a,smoothstep(.86,1.,l)*.55);}O=vec4(s*.25,1);return;}vec3 s=texture(uT,V).rgb*.227;s+=(texture(uT,V+uD.xy*1.385).rgb+texture(uT,V-uD.xy*1.385).rgb)*.316;s+=(texture(uT,V+uD.xy*3.231).rgb+texture(uT,V-uD.xy*3.231).rgb)*.0703;O=vec4(s,1);}";
static const char*FS_C=HDR "in vec2 V;uniform sampler2D uT,uT2;uniform vec4 uD;out vec4 O;void main(){vec3 c=texture(uT,V).rgb;vec3 b=texture(uT2,V).rgb;c=1.-(1.-c)*(1.-b*.45);vec2 p=V-.5;c*=1.-dot(p,p)*.42;if(uD.x>.5){float l=dot(c,vec3(.3,.6,.1));c=mix(vec3(l),c,.45)*vec3(.92,1.02,.98);c*=.94+.06*sin(V.y*uD.y*1.6);}else{c=mix(c,c*c*(3.-2.*c),.22);}O=vec4(c,1);}";
