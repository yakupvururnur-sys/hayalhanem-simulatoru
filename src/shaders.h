#pragma once
#define HDR "#version 300 es\nprecision highp float;precision highp int;precision highp sampler2DShadow;precision highp sampler3D;\n"
static const char*COMMON=R"(
uniform vec3 uEye,uSun;uniform float uTime;uniform mat4 uSM;uniform sampler2DShadow uShadow;uniform samplerCube uEnv;uniform vec3 uBa,uBb,uBc;uniform float uCube,uFy;
uniform sampler3D uProbe;uniform int uFl;uniform vec3 uSunC;uniform float uDay,uOut,uLv,uExp,uLamp,uWx;const vec3 NT=vec3(1.0,.90,.74);
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fbm(vec2 p){return vn(p)*.5+vn(p*2.1+3.)*.27+vn(p*4.3+7.)*.15;}
vec3 dec(vec3 c){return c*c*4.;}
vec3 dn(vec4 t){vec3 nl=t.a*t.a*4.*NT;return max(dec(t.rgb)*uDay+nl*(1.-uDay)-nl*(1.-uLamp)*.93,vec3(.004));}
float shadow(vec3 p,vec3 n){vec4 q=uSM*vec4(p+n*.02,1.);vec3 s=q.xyz*.5+.5;if(any(lessThan(s,vec3(0)))||any(greaterThan(s,vec3(1))))return 0.;float r=0.;
 for(int i=0;i<8;i++){float a=float(i)*2.399+h21(gl_FragCoord.xy)*6.28;vec2 o=vec2(cos(a),sin(a))*sqrt((float(i)+.5)/8.)*.0016;r+=texture(uShadow,vec3(s.xy+o,s.z-.0008));}return r/8.;}
float kf(vec3 p){return p.x<-292.9&&p.x>-307.1&&p.z>13.0&&p.z<23.1&&p.y<-116.3?1.:0.;}
vec3 probe(vec3 p,vec3 n){if(uOut>.5&&kf(p)>.5)return vec3(.50,.40,.30)*(1.+.25*n.y)*(.8+.35*uDay)+vec3(.35,.38,.42)*uDay*max(-n.z,0.)*.8;if(uOut>.5)return mix(vec3(.42,.46,.26),vec3(1.25,1.45,1.85),n.y*.5+.5)*(.12+.88*uDay)*.8;vec3 g=vec3((p.x+7.)/32.*23.,(p.y-uFy-.15)/2.7*3.,(p.z-.1)/17.*13.);g=clamp(g,vec3(0),vec3(23,3,13));vec3 n2=n*n;vec3 r=vec3(0);vec3 uv=vec3((g.x+.5)/24.,(g.y+.5)/4.,0);
 float b=float(uFl*6);float f0=n.x>0.?1.:0.,f1=n.y>0.?3.:2.,f2=n.z>0.?5.:4.;
 r+=n2.x*dn(texture(uProbe,vec3(uv.xy,((b+f0)*14.+g.z+.5)/672.)));r+=n2.y*dn(texture(uProbe,vec3(uv.xy,((b+f1)*14.+g.z+.5)/672.)));r+=n2.z*dn(texture(uProbe,vec3(uv.xy,((b+f2)*14.+g.z+.5)/672.)));if(uLv<0.)r+=vec3(.06,.07,.10)*(1.-uDay);return r;}
vec3 envs(vec3 p,vec3 r,float ro){vec3 a=(uBb-p)/r,b=(uBa-p)/r;vec3 m=max(a,b);float t=min(min(m.x,m.y),m.z);vec3 d=p+r*max(t,0.)-uBc;return dec(textureLod(uEnv,d,ro*6.).rgb)*mix(vec3(.30,.27,.24),vec3(1),uDay)*(uOut>.5&&kf(p)>.5?.14:1.);}
vec3 haze(vec3 c,vec3 p){if(uOut<.5)return c;float d=length(p-uEye);return mix(c,vec3(.95,1.05,1.15)*(.05+.95*uDay),1.-exp(-d*(uLv<0.?.0011:.0045)));}
vec3 tone(vec3 c){c*=1.3*uExp;c=(c*(2.51*c+.03))/(c*(2.43*c+.59)+.14);return pow(clamp(c,0.,1.),vec3(1./2.2));}
vec3 lit(vec3 p,vec3 n,vec3 al,vec3 irr,float ro,float f0,float metal){vec3 v=normalize(uEye-p);float nl=max(dot(n,uSun),0.);float sh=nl>0.?shadow(p,n):0.;vec3 sun=uSunC*nl*sh;
 float nv=max(dot(n,v),0.02);vec3 F0=mix(vec3(f0),al,metal);vec3 F=F0+(max(vec3(1.-ro),F0)-F0)*pow(1.-nv,5.);
 vec3 h=normalize(uSun+v);float nh=max(dot(n,h),0.),a=ro*ro,a2=a*a+.0004,d=nh*nh*(a2-1.)+1.;float D=a2/(3.1416*d*d);
 vec3 col=al*(1.-metal)*(irr+sun/3.1416);col+=F*D*sun*.25;if(uCube<.5){float occ=clamp(dot(irr,vec3(.4))*1.3,0.,1.);col+=envs(p,reflect(-v,n),ro)*F*occ;}return haze(col,p);}
vec4 fin(vec3 c,float gl){return uCube>.5?vec4(sqrt(clamp(c/4.,0.,1.)),1.):vec4(tone(c)+(h21(gl_FragCoord.xy)-.5)/255.,gl);}
)";
static const char*VS_W=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 aUV;layout(location=3)in vec4 aC;
uniform mat4 uVP;out vec3 P,N;out vec4 U;out vec3 C;flat out int M;void main(){P=aP;N=aN;U=aUV;C=aC.rgb;M=int(aC.a+.5);gl_Position=uVP*vec4(aP,1.);})";
static const char*FS_W=R"(in vec3 P,N;in vec4 U;in vec3 C;flat in int M;uniform sampler2D uLM,uLN,uAtlas,uTV;out vec4 O;
vec2 wood(vec2 p,float s){float w=fbm(vec2(p.x*.9+s*13.,p.y*9.+s*7.));float g=sin((p.y*26.+w*9.+s*20.))*.5+.5;float f=vn(vec2(p.x*7.,p.y*190.));return vec2(mix(.72,1.18,g*.55+w*.45)*(.88+.2*f),g);}
void main(){vec3 n=normalize(N),al=C;vec3 q=P;q.y-=uFy;vec3 an=abs(n);vec2 uv=an.y>.7?q.xz:an.x>.7?q.zy:q.xy;float ro=.7,f0=.04,me=0.;vec3 e=vec3(0);float gl=0.;vec3 irr=uOut>.5?probe(P,n):dn(vec4(texture(uLM,U.xy).rgb,texture(uLN,U.xy).r));if(uOut<.5&&uLv<0.)irr=max(irr,probe(P,n)*.3);if(uLv<0.)irr+=vec3(.06,.07,.10)*(1.-uDay);
 if(M==0){float g=fbm(uv*38.);al*=.97+.06*fbm(uv*1.7);n=normalize(n+(vec3(vn(uv*90.),vn(uv*90.+9.),vn(uv*90.+31.))-.5)*.035);if(an.y<.5&&q.y<.09){al=vec3(.07,.075,.08);ro=.45;float ed=smoothstep(.09,.082,q.y);al*=mix(1.5,1.,ed);}ro=.85+.1*g;}
 else if(M==1){float row=floor(uv.y/.14);float x=uv.x+h21(vec2(row,3.))*1.7;float k=floor(x/1.25);float id=h21(vec2(k,row));vec2 f=vec2(fract(x/1.25)*1.25,fract(uv.y/.14)*.14);vec2 w=wood(vec2(x,uv.y),id);al*=w.x*mix(.78,1.2,id);float g=min(min(f.x,1.25-f.x),min(f.y,.14-f.y));float s=smoothstep(.0,.0035,g);al*=mix(.35,1.,s);ro=.30+.16*w.y+.12*vn(uv*3.);n=normalize(n+vec3(w.y-.5,0,id-.5)*.012);}
 else if(M==2){vec2 p=an.y>.7?uv:(abs(dFdx(uv.x))>9.?uv:uv.yx);float s=h21(floor(C.rg*97.));p=an.y>.7?uv:uv.yx;vec2 w=wood(p*vec2(1.,1.2),s);al*=w.x;float po=vn(vec2(p.x*22.,p.y*640.));al*=1.-.22*smoothstep(.72,.9,po);ro=.34+.12*w.y+.12*po;n=normalize(n+vec3(w.y-.5,po-.5,w.y-.5)*.03);}
 else if(M==3||M==10){float w=(sin(uv.x*1500.)*sin(uv.y*1500.))*.5+.5;float fw=fwidth(uv.x)*1500.;w=mix(w,.5,clamp(fw*.4,0.,1.));al*=.82+.3*w;al*=.9+.2*fbm(uv*9.);ro=.95;f0=.025;if(M==3&&C.r>.2&&C.g<.05){vec2 t=vec2(uv.x+uv.y,uv.x-uv.y)/.19;vec2 f=fract(t)-.5;float d=length(f);al*=mix(1.25,.45,smoothstep(.18,.62,d));n=normalize(n+vec3(f.x+f.y,f.x-f.y,f.y)*.5);float nv=max(dot(n,normalize(uEye-P)),0.);al*=1.+1.2*pow(1.-nv,2.);ro=.6;}if(M==10){if(U.z>=0.){al=pow(texture(uAtlas,U.zw).rgb,vec3(2.2))*(.86+.25*w);}else{vec2 hs=vec2(1.1,1.905);vec2 a0=mod(uv,hs)-hs*.5,b0=mod(uv-hs*.5,hs)-hs*.5;vec2 gv=dot(a0,a0)<dot(b0,b0)?a0:b0;vec2 id=floor((uv-gv)/.275+.5);float an2=atan(gv.y,gv.x)+3.1416;float sec=floor(an2/2.0944);float ht=h21(id*.37),cl=vn(id*.075+3.7);al*=.80+.17*sec+.22*(h21(id*.71+sec)-.5);al*=.94+.12*step(.5,fract((sec<.5?uv.x:uv.y)*22.));if(cl>.60&&ht>.38)al=mix(vec3(.40,.055,.018),vec3(.62,.15,.03),sec*.5)*(.85+.3*h21(id+sec));al*=.75+.5*vn(uv*160.);}}}
 else if(M==4){me=.85;ro=.34+.08*vn(uv*vec2(300.,3.));if(dot(C,vec3(1))<.45){me=0.;ro=.45;}if(C.r>.8){me=0.;ro=.4;}}
 else if(M==5&&an.y>.7&&abs(C.r-.09)<.004&&C.b>.095){vec2 k=abs(fract(uv/vec2(.0195,.0195))-.5);float g=smoothstep(.47,.40,max(k.x,k.y));al=mix(vec3(.012),vec3(.075,.076,.082),g);ro=.5;float lt=vn(floor(uv/.0195)*3.1+uv*420.);al+=vec3(.25)*step(.78,lt)*g*step(max(k.x,k.y),.2);}
 else if(M==5||M==11||M==12){ro=M==11?.55:.42;if(M==11&&C.r>.33&&C.g>.12){float cg=vn(uv*230.),cr=fbm(uv*vec2(7.,5.));al*=.74+.42*cr+.12*cg;al*=1.-.07*smoothstep(.45,.7,vn(uv*vec2(9.,7.)+cr*2.));n=normalize(n+(vec3(cg,vn(uv*230.+7.),vn(uv*210.+3.))-.5)*.16+(vec3(cr)-.45)*.12);ro=.34+.12*cg;f0=.05;}}
 else if(M==6){if(an.y>.7&&C.b<.55){vec2 t=uv/.6;vec2 f=abs(fract(t)-.5);float id=h21(floor(t));float v=fbm(uv*2.2+id*9.);float vein=smoothstep(.06,.0,abs(fbm(uv*1.6+id*20.+v)-.45));al*=.86+.2*v+.08*id;al*=1.-.18*vein;float g=smoothstep(.496,.499,max(f.x,f.y));al*=1.-.45*g;ro=.12+.07*v+.5*g;}else{ro=.2;al*=.95+.08*fbm(uv*6.);}}
 else if(M==8){e=al*mix(3.1,2.6,uDay)*mix(.03,1.,uLamp);gl=.35*uLamp;}
 else if(M==9){vec2 f=abs(fract(uv/vec2(2.4,1.2))-.5);float g=smoothstep(.496,.499,max(f.x,f.y));al*=mix(1.,.82,g);al*=.95+.08*h21(floor(uv*220.));ro=.95;}
 else if(M==14){float a=fbm(P.xz*.35),b=vn(P.xz*9.),c=vn(P.xz*41.);al=mix(vec3(.10,.17,.035),vec3(.24,.27,.07),a)*(.65+.4*b+.35*c);float hl=smoothstep(.72,.93,n.y);al=mix(vec3(.19,.17,.13)*(.7+.6*b),al,hl);float pt=smoothstep(.9,.4,abs(P.x-2.5+sin(P.z*.35)*1.2))*smoothstep(5.,9.,P.z);al=mix(al,vec3(.30,.23,.15)*(.8+.4*c),pt*.85);n=normalize(n+vec3(b-.5,0,c-.5)*.35);ro=.95;f0=.01;}
 else if(M==15){float g=fbm(uv*2.3);al*=.78+.35*g+.08*vn(uv*70.);if(an.y>.7){float st=smoothstep(.62,.75,fbm(uv*1.1+4.));al*=1.-.35*st;ro=.55-.25*st;}else{al*=1.-.3*smoothstep(.02,.0,abs(fract(q.y/1.0)-.5)-.0+.0)*step(abs(fract(q.y)-.5),.008);ro=.85;}}
 else if(M==16){float a=fbm(uv*3.),b=vn(uv*vec2(26.,9.)),c=vn(uv*60.);al*=.45+.9*a*b*1.7+.35*c;n=normalize(n+(vec3(b,c,vn(uv*22.+4.))-.5)*1.1);ro=.92;}
 else if(M==17){float r=fract(q.y/.46);al*=.9+.2*h21(vec2(floor(q.y/.46),floor((uv.x)/3.1)));float g=min(r,1.-r);al*=mix(.35,1.,smoothstep(.0,.03,g));float v=abs(fract(uv.x/3.1)-.5);al*=mix(.4,1.,smoothstep(.5,.494,v));ro=.30;f0=.06;}
 else if(M==18){vec2 t=vec2(uv.x/1.25,q.y/1.42);vec2 f=abs(fract(t)-.5);float g=max(smoothstep(.470,.476,f.x),smoothstep(.474,.48,f.y));float id=h21(floor(t)+floor(P.z));al=mix(vec3(.012,.016,.02),vec3(.02),g);ro=mix(.03,.4,g);f0=mix(.22,.04,g);n=normalize(n+(vec3(h21(floor(t)),h21(floor(t)+3.),0)-.5)*.018*(1.-g));e=vec3(2.4,1.7,.95)*step(.45,id)*(1.-uDay)*(1.-g)*(.35+.65*vn(uv*2.+id*9.));gl=(1.-uDay)*.2;}
 else if(M==19){e=al*(1.-uDay)*(1.-uDay)*4.;gl=(1.-uDay);al=vec3(.55,.56,.57);ro=.35;}
 else if(M==20){vec2 t=vec2(uv.x/1.5,q.y/1.0);vec2 f=abs(fract(t)-.5);float g=max(smoothstep(.494,.497,f.x),smoothstep(.491,.496,f.y));al*=.80+.35*fbm(uv*1.9)+.08*vn(uv*50.);al*=1.-.55*g;vec2 hp=(f-vec2(.36,.30))*vec2(1.5,1.);al*=1.-.75*smoothstep(.016,.011,length(hp));ro=.8;}
 else if(M==21){uv.x=(uv.x-7.5)*.62+3.6;float a=fbm(uv*2.2),b=vn(uv*17.);al*=.5+1.1*a*b*1.6;ro=.45;me=.55;for(int k=0;k<9;k++){float fk=float(k);float an3=h21(vec2(fk,1.))*3.1416;vec2 d2=vec2(cos(an3),sin(an3));vec2 c2=vec2(1.7+3.8*h21(vec2(fk,2.)),.4+2.2*h21(vec2(fk,3.)));vec2 r2=uv-vec2(0.,0.)-c2;float w=abs(dot(r2,vec2(-d2.y,d2.x)));if(w<.05){al=vec3(.34)*(.7+.6*b);float rv=length(vec2(fract(dot(r2,d2)/.14)-.5,w/.14));al*=1.-.6*smoothstep(.16,.10,rv);al*=mix(.4,1.,smoothstep(.05,.043,w));}}
  float gz=smoothstep(2.4,.0,length(vec2(uv.x-2.0,q.y-1.6))),rz=smoothstep(1.9,.0,length(vec2(uv.x-5.3,q.y-1.2)));e=(vec3(.05,1.1,.16)*gz+vec3(1.4,.16,.03)*rz)*(.03+al*.8)*(.12+.22*(1.-uDay));}
 else if(M==23){float ax=abs(P.x),z=P.z;float g=fbm(P.xz*.35),b=vn(P.xz*9.),c=vn(P.xz*41.);vec3 gr=mix(vec3(.10,.16,.04),vec3(.25,.25,.09),g)*(.65+.4*b+.35*c);vec3 as=vec3(.10,.102,.108)*(.62+.35*fbm(P.xz*.7)+.4*vn(P.xz*55.));vec3 cn=vec3(.33,.325,.315)*(.8+.3*b);vec2 pv=abs(fract(P.xz/1.2)-.5);cn*=1.-.3*smoothstep(.485,.495,max(pv.x,pv.y));
  float rd=0.;rd=max(rd,step(0.,z)*step(z,6.6));rd=max(rd,step(-17.,z)*step(z,0.)*step(ax,17.));rd=max(rd,step(19.3,ax)*step(ax,25.3)*step(0.,z)*step(z,50.2));rd=max(rd,step(44.,z)*step(z,50.2)*step(ax,25.3));
  float pvd=max(step(6.6,z)*step(z,15.5)*step(ax,19.3),step(37.5,z)*step(z,44.)*step(ax,19.3));if(P.x<-62.)pvd=max(step(6.6,z)*step(z,12.6),step(-6.2,z)*step(z,0.));al=mix(gr,cn,pvd);al=mix(al,as,rd);float ln=0.;if(rd>.5){ln=max(ln,step(abs(z-3.3),.07)*step(fract(P.x/4.),.45)*step(ax,400.));ln=max(ln,step(abs(ax-22.3),.07)*step(fract(z/4.),.45)*step(7.,z)*step(z,43.));ln=max(ln,step(abs(z-47.1),.07)*step(fract(P.x/4.),.45)*step(ax,19.));if(ax<13.6&&((z>-6.2&&z<-1.5)||(z>-15.5&&z<-10.8)))ln=max(ln,step(abs(fract((P.x+13.5)/2.7+.5)-.5),.018));}
  al=mix(al,vec3(.72),ln);ro=.9;f0=mix(.01,.03,rd);n=normalize(n+vec3(b-.5,0,c-.5)*mix(.3,.06,max(rd,pvd)));}
 else if(M==22){al*=.72+.32*fbm(uv*.7)+.35*vn(uv*55.)-.1;al*=1.-.25*smoothstep(.62,.7,fbm(uv*.5+4.));ro=.88;}
 if(M!=10&&M!=12&&U.z>=0.){vec3 t=pow(texture(uAtlas,U.zw).rgb,vec3(2.2));if(C.r<.04){e=t*1.15;al=vec3(.02);ro=.25;}else{al=t;ro=.45;}}
 if(M==12&&U.z>=0.){vec3 t=pow(texture(uTV,U.zw).rgb,vec3(2.2));e=t*1.1;al=vec3(.02);ro=.18;}
 if(uWx>.5&&uOut>.5&&kf(P)<.5&&n.y>.5){float w=smoothstep(.5,.9,n.y);if(uWx>1.5&&M==23&&P.z>.1&&P.z<6.5)w*=.25+.35*fbm(vec2(P.x*.2,P.z*2.));if(uWx<1.5){al*=1.-.42*w;ro=mix(ro,.12+.35*vn(P.xz*.6),w*.9);f0=.05;n=normalize(mix(n,vec3(0,1,0),.6*w));}else al=mix(al,vec3(.80,.83,.88),w*(.72+.28*smoothstep(.3,.6,fbm(P.xz*.5))));}
 vec3 c=lit(P,n,al,irr,ro,f0,me)+e;O=fin(c,gl);})";
static const char*FS_Z=HDR "void main(){}";
// Eşya şekilleri (örneklemeli)
static const char*VS_I=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 r0;layout(location=3)in vec4 r1;layout(location=4)in vec4 r2;layout(location=5)in vec4 iC;
uniform mat4 uVP;out vec3 P,N,L;flat out vec4 C;void main(){vec4 p=vec4(aP,1.);P=vec3(dot(r0,p),dot(r1,p),dot(r2,p));mat3 m=transpose(mat3(r0.xyz,r1.xyz,r2.xyz));vec3 s=vec3(dot(m[0],m[0]),dot(m[1],m[1]),dot(m[2],m[2]));N=m*(aN/s);L=aP;C=iC;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_I=R"(in vec3 P,N,L;flat in vec4 C;out vec4 O;void main(){vec3 n=normalize(N),al=C.rgb;float ro=.4,me=0.,f0=.04;vec3 e=vec3(0);float gl=0.;int m=int(C.a+.5);
 if(m==1){me=.95;ro=.22;}if(m==2){ro=.08;f0=.06;}if(m==3){e=al*3.;gl=.6;}if(m==4){ro=.75;al*=.7+.5*vn(L.xy*8.);if(!gl_FrontFacing)n=-n;}if(m==5){ro=.9;}if(m==6){ro=.16;f0=.05;al*=.94+.06*n.y;}if(m==7){ro=.95;f0=.01;al*=.55+.75*L.y+.35*vn(L.xz*30.);n=normalize(n+vec3(0,.6,0));}if(m==9){ro=.8;al*=.6+.5*vn(L.xy*8.);e=al*mix(.3,.75,1.-uDay);if(!gl_FrontFacing)n=-n;}if(m==8){e=mix(vec3(3.2,.55,.05),vec3(4.,2.4,.6),L.y<.35?1.:0.)*(1.-L.y*.6);al=vec3(0);gl=.8;}
 if(m==10){vec3 v=normalize(uEye-P);float l=.42+.40*max(n.y,0.)+.18*abs(n.z)+.12*n.y*P.y*0.;float br=vn(vec2(L.x*3.,P.y*260.));vec3 c=al*l*(.94+.12*br)*1.9+vec3(.30)*pow(max(dot(reflect(-v,n),normalize(vec3(.1,1.,.05))),0.),18.);O=fin(c/uExp,0.);return;}
 if(m==11){O=fin(al*2.2/uExp,uCube>.5?0.:.5);return;}
 O=fin(lit(P,n,al,probe(P,n),ro,f0,me)+e,gl);})";
// İnsan
static const char*VS_H=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec3 aN;layout(location=2)in vec4 aB;layout(location=3)in vec4 aX;
uniform mat4 uVP;uniform vec4 uB[42];out vec3 P,N,R;out vec4 X;
void main(){ivec2 b=ivec2(aB.xy+.5)*3;vec4 a=uB[b.x]*aB.z+uB[b.y]*aB.w,c=uB[b.x+1]*aB.z+uB[b.y+1]*aB.w,d=uB[b.x+2]*aB.z+uB[b.y+2]*aB.w;vec4 p=vec4(aP,1.);P=vec3(dot(a,p),dot(c,p),dot(d,p));N=vec3(dot(a.xyz,aN),dot(c.xyz,aN),dot(d.xyz,aN));R=aP;X=aX;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_H=R"(in vec3 P,N,R;in vec4 X;uniform vec3 uPal[6];uniform vec4 uTr;uniform sampler2D uAtlas;uniform float uBlink;out vec4 O;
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
  hr*=mix(.45,1.,smoothstep(1.595,1.690,r.y));float hs=max(hr,bd);if(hs>.02){float s=vn(vec2(atan(r.x,r.z)*140.,r.y*30.));al=mix(al,uPal[4]*(.65+.8*s),hs);ro=mix(ro,.62,hs);n=normalize(n+vec3(s-.5,0,s-.5)*.5*hs);}
  if(uTr.y>1.5){vec2 q=abs(vec2(ax-.0325,r.y-1.6295))-vec2(.0125,.0085);float g=length(max(q,0.))+min(max(q.x,q.y),0.)-.008;float rim=r.z<-.045?smoothstep(.0022,.0012,abs(g)):0.;if(r.z<-.06&&ax<.013&&abs(r.y-1.6345)<.0016)rim=1.;if(r.z>-.06&&r.z<.012&&ax>.055&&abs(r.y-1.6345)<.0019)rim=1.;if(rim>.3){al=vec3(.012);ro=.2;skin=false;n=normalize(N);}else if(g<0.&&r.z<-.045)al=mix(al,vec3(.55,.62,.68),.10);}
 }else{ float arm=X.z;
  if(arm>.5&&X.x>.0){}else{skin=false;ro=.88;f0=.02;float fold=fbm(vec2(atan(r.x,r.z)*2.,r.y*5.)+uPal[1].xy*30.);
   if(arm<.5&&r.y<.955){al=uPal[2];if(r.y<.095+.02*step(-.02,r.z)*0.){al=uPal[3];ro=.4;f0=.04;if(r.y<.030&&uPal[3].r>.3)al=vec3(.72);}else{float cr=smoothstep(.004,.0,abs(ax-.095))*step(r.z,0.)*smoothstep(.8,.6,r.y);al*=1.+.35*cr;}}
   else if(arm<.5&&r.y<.985){al=mod(uTr.y,2.)>.5?uPal[1]*.72:vec3(.02);}
   else{al=uPal[1];bool tee=mod(uTr.y,2.)>.5;
    if(tee){float rib=step(r.y,1.0)+step(1.468,r.y);if(arm>.5)rib=step(r.y,.925);al*=1.-.28*min(rib,1.);if(arm<.4&&r.z<0.){float pk=max(abs(r.y-1.075)-.055,ax-.105+max(0.,r.y-1.07)*.6);al*=1.-.35*smoothstep(.004,.0,abs(pk));float lg=max(abs(r.y-1.30),abs(r.x-.065))-.016;if(lg<0.)al=mix(al,vec3(.85),step(.35,fract((r.x+r.y)*60.)));}}
    else{float pl=smoothstep(.0015,.0,abs(ax-.014))*step(r.z,0.)*step(arm,.5);al*=1.-.25*pl;if(arm<.5&&r.z<0.&&ax<.004&&fract(r.y/.085)<.09)al*=.55;}
    if(uTr.z>1.5){al=vec3(.018);if(arm<.45){vec2 l=r.z>0.?vec2(r.x/.21+.5,(1.335-r.y)/.054):vec2((.105-r.x)/.075,(1.345-r.y)/.02);if(all(greaterThan(l,vec2(0)))&&all(lessThan(l,vec2(1)))){vec3 t=texture(uAtlas,vec2(0.,566.)/2048.+l*vec2(508.,130.)/2048.).rgb;al=mix(al,t*t,step(.25,max(t.r,t.g)));}}if(abs(r.y-(1.405-ax*.12))<.004&&r.z>0.)al=vec3(.75,.42,.03);}else if(uTr.z>.5){float v=.018+max(0.,(r.y-1.12))*.26+max(0.,1.05-r.y)*.35;if(r.z>0.||ax>v||arm>.45){al=uTr.w>.5?vec3(.10,.105,.12):uTr.w>.25?vec3(.03,.05,.10):vec3(.26,.23,.19);if(arm<.4&&r.z<0.){if(abs(ax-v)<.003)al*=.4;float lp=v+.028+max(0.,.02-abs(r.y-1.33))*.8;if(r.y>1.16&&ax<lp)al*=1.22;if(abs(ax-lp)<.0022&&r.y>1.16)al*=.5;if(abs(r.y-1.02)<.003&&ax>.07&&ax<.135)al*=.45;}if(arm>.5&&r.y<.905&&r.y>.89)al=uPal[1];}}}
   al*=.80+.4*fold;n=normalize(n+(vec3(fold,vn(r.yx*vec2(24.,40.)),fold)-.45)*.22);al*=.96+.07*sin(r.x*1300.)*sin(r.y*1300.)*clamp(1.5-fwidth(r.y)*1300.,0.,1.);}
 }
 vec3 irr=probe(P,n);if(skin){irr=mix(irr,probe(P,normalize(n+uSun*.4))*vec3(1.12,.96,.9),.45);}
 O=fin(lit(P,n,al,irr,ro,f0,0.),0.);})";
static const char*VS_F=HDR "out vec2 V;void main(){vec2 p=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);V=p*.5+.5;gl_Position=vec4(p,1.,1.);}";
static const char*FS_S=R"(in vec2 V;uniform vec3 uF,uR,uU;uniform sampler2D uBD,uBN;uniform float uV2;out vec4 O;void main(){vec2 p=V*2.-1.;vec3 d=normalize(uF+uR*p.x+uU*p.y);
 if(uV2>.5){vec2 q=vec2(atan(d.x,-d.z)/3.14159+.5,1.-clamp((asin(d.y)+.6109)/1.0472,.002,.998));vec3 a=pow(textureLod(uBD,q,0.).rgb,vec3(2.2)),b=pow(textureLod(uBN,q,0.).rgb,vec3(2.2));float g=1.-uDay,k=clamp(g*2.,0.,1.)*clamp(uDay*3.,0.,1.);a*=mix(vec3(1),vec3(1.25,.62,.36),k*.8);vec3 c=a*uDay*uDay*1.25+b*g*1.2;O=fin(c/uExp,0.);return;}
 float t=clamp(d.y*1.6+.1,0.,1.);float ng=1.-uDay,du=clamp(ng*2.,0.,1.)*clamp(uDay*3.,0.,1.);vec3 c=mix(vec3(2.7,2.6,2.5),vec3(1.0,1.6,2.7),t);
 float sd=max(dot(d,uSun),0.);if(uWx>.5)c=mix(c,uWx<1.5?vec3(.62,.68,.76):vec3(1.25,1.30,1.38),.82);else if(uOut>.5||uLv<0.)c+=vec3(9.,7.,4.)*pow(sd,900.)*8.*uDay+vec3(1.6,1.1,.6)*pow(sd,12.)*uDay;
 float cl=fbm(d.xz/max(d.y+.12,.05)*1.2+uTime*.004);c=mix(c,vec3(3.1),smoothstep(.45,.7,cl)*smoothstep(.0,.25,d.y)*.8);
 c=mix(c,mix(vec3(2.9,1.15,.42),vec3(.55,.55,1.1),t),du*.8);c=mix(c,mix(vec3(.10,.13,.26),vec3(.015,.025,.07),t),ng*ng);vec2 sg=vec2(atan(d.x,-d.z)*60.,d.y*70.);float sr=h21(floor(sg));c+=vec3(1.2)*step(.985,sr)*smoothstep(.35,.0,length(fract(sg)-.5))*ng*ng*smoothstep(.1,.3,d.y);
 float k0=.08+.92*uDay;float a=atan(d.x,-d.z);
 if(uOut>.5&&uLv>=0.){for(int k=0;k<4;k++){float s=float(k);float h=.34-.085*s+(.17-.03*s)*(fbm(vec2(a*(1.6+s)+s*9.,s*3.))-.45)+.02*vn(vec2(a*(18.+s*8.),s))*(1.+s*.3)+.012*s*vn(vec2(a*150.,s));if(d.y<h){vec3 b=mix(vec3(.75,.95,1.25),vec3(.10,.20,.09),s/3.);b*=.8+.45*fbm(vec2(a*20.,d.y*40.)+s);if(k==0&&d.y>h-.06)b=mix(b,vec3(2.2),smoothstep(.4,.6,fbm(vec2(a*40.,d.y*60.)))*.8);c=b*k0;}}}
 else{float mt=.035+.05*fbm(vec2(a*3.,2.))+.012*vn(vec2(a*30.,1.));float y=d.y-uLv;if(y<mt)c=mix(vec3(1.0,1.2,1.5),vec3(1.5,1.6,1.75),clamp(y/mt,0.,1.))*k0;
 for(int k=0;k<3;k++){float s=float(k),w=22.-s*5.;float i=floor(a*w+s*7.),f=fract(a*w+s*7.);float h=(.015-.05*s)+.09*h21(vec2(i,s+3.))+max(uLv,0.)*1.6;if(y<h){vec3 b=mix(vec3(.95,.80,.62),vec3(.85,.62,.48),h21(vec2(i,s+9.)))*(1.15-.18*s);vec2 q=vec2(f*5.,(h-y)*(150.-s*30.));vec2 g=fract(q);float wn=0.;if(g.x>.25&&g.x<.72&&g.y>.3&&g.y<.8&&q.y>.4){b*=.5;wn=step(.55,h21(floor(q)+i*7.+s));}if(h-y<.004)b=vec3(.75,.33,.2);b*=.8+.3*step(f,.75);c=mix(b,vec3(1.6,1.65,1.7),.30-.12*s)*k0+wn*ng*vec3(2.6,1.7,.75);}}
 float tr=-.10+.05*fbm(vec2(a*14.,5.))+max(uLv,0.)*.3;if(y<tr)c=mix(vec3(.09,.14,.06),vec3(.30,.36,.17),fbm(vec2(a*60.,d.y*60.)))*k0;}
 O=fin(c*(uOut>.5||uLv<0.?.85*mix(.5/uExp,1.,uDay):.46/max(uExp,.6)),.0);})";
static const char*VS_G=HDR "layout(location=0)in vec3 aP;uniform mat4 uVP;out vec3 P;void main(){P=aP;gl_Position=uVP*vec4(aP,1.);}";
static const char*FS_G=R"(in vec3 P;out vec4 O;void main(){vec3 v=normalize(uEye-P);vec3 n=normalize(cross(dFdx(P),dFdy(P)));if(dot(n,v)<0.)n=-n;float nv=max(dot(n,v),0.);float f=.045+.955*pow(1.-nv,5.);n=normalize(n+vec3(vn(P.xy*.9+P.z)-.5,vn(P.zy*.8)-.5,vn(P.xz*.7)-.5)*.012);vec3 r=envs(P,reflect(-v,n),.02);float sm=smoothstep(.55,.9,fbm(P.xy*3.+P.z*3.))*.02;O=vec4(tone(r*f+vec3(.010,.016,.015))*.95,clamp(f*.85+.045+sm,0.,1.));})";
static const char*VS_B=HDR "layout(location=0)in vec3 aP;layout(location=1)in vec3 aQ;uniform mat4 uVP;out vec3 Q;void main(){Q=aQ;gl_Position=uVP*vec4(aP,1.);}";
static const char*FS_B=HDR "in vec3 Q;out vec4 O;void main(){float d=length(Q.xy);O=vec4(0,0,0,Q.z*pow(max(1.-d,0.),1.6));}";
static const char*FS_BL=HDR "in vec2 V;uniform sampler2D uT;uniform vec4 uD;out vec4 O;void main(){if(uD.z>.5){vec3 s=vec3(0);for(int i=0;i<4;i++){vec4 t=texture(uT,V+uD.xy*vec2(i&1,i>>1)*2.-uD.xy);float l=max(t.r,max(t.g,t.b));s+=t.rgb*max(t.a,smoothstep(.86,1.,l)*.55);}O=vec4(s*.25,1);return;}vec3 s=texture(uT,V).rgb*.227;s+=(texture(uT,V+uD.xy*1.385).rgb+texture(uT,V-uD.xy*1.385).rgb)*.316;s+=(texture(uT,V+uD.xy*3.231).rgb+texture(uT,V-uD.xy*3.231).rgb)*.0703;O=vec4(s,1);}";
static const char*FS_C=HDR "in vec2 V;uniform sampler2D uT,uT2;uniform vec4 uD;out vec4 O;void main(){vec3 c=texture(uT,V).rgb;vec3 b=texture(uT2,V).rgb;c=1.-(1.-c)*(1.-b*.45);vec2 p=V-.5;c*=1.-dot(p,p)*.42;if(uD.x>.5){float l=dot(c,vec3(.3,.6,.1));c=mix(vec3(l),c,.45)*vec3(.92,1.02,.98);c*=.94+.06*sin(V.y*uD.y*1.6);}else{c=mix(c,c*c*(3.-2.*c),.22);}O=vec4(c,1);}";

#ifdef V2
// MakeHuman ağı: 4 kemikli deri
static const char*VS_N=HDR R"(layout(location=0)in vec3 aP;layout(location=1)in vec4 aN;layout(location=2)in vec2 aU;layout(location=3)in vec4 aB;layout(location=4)in vec4 aW;
uniform mat4 uVP;uniform vec4 uB[39];out vec3 P,N;out vec2 U;flat out float M;
void main(){vec4 a=vec4(0),c=a,d=a;for(int i=0;i<4;i++){int b=int(aB[i]+.5)*3;a+=uB[b]*aW[i];c+=uB[b+1]*aW[i];d+=uB[b+2]*aW[i];}vec4 p=vec4(aP,1.);P=vec3(dot(a,p),dot(c,p),dot(d,p));N=vec3(dot(a.xyz,aN.xyz),dot(c.xyz,aN.xyz),dot(d.xyz,aN.xyz));U=vec2(aU.x,1.-aU.y);M=aN.w;gl_Position=uVP*vec4(P,1.);})";
static const char*FS_N=R"(in vec3 P,N;in vec2 U;flat in float M;uniform sampler2D uAl,uNm;uniform vec4 uTint;out vec4 O;
void main(){vec4 t=texture(uAl,U);float m=M*127.;bool hair=m>45.&&m<75.,eye=m>75.,cl=m>15.&&m<45.;if(hair&&t.a<.42)discard;
 vec3 n=normalize(N);if(!gl_FrontFacing)n=-n;vec3 al=pow(t.rgb,vec3(2.2));float ro=.70,f0=.022;
 if(cl){ro=.95;f0=.010;if(t.a<.75&&uTint.w>0.){float l=dot(al,vec3(.3333))/uTint.w;al=uTint.rgb*clamp(l,.15,2.2);}
  vec3 q=texture(uNm,vec2(U.x*2.,U.y)).xyz*2.-1.;vec3 dx=dFdx(P),dy=dFdy(P);vec2 ux=dFdx(U),uy=dFdy(U);vec3 tt=dx*uy.y-dy*ux.y,b=dy*ux.x-dx*uy.x;float s=max(dot(tt,tt),dot(b,b));if(s>1e-16){s=1./sqrt(s);float g=sign(ux.x*uy.y-uy.x*ux.y);n=normalize(n*max(q.z,.3)+(tt*q.x-b*q.y)*s*g*.9);}}
 else if(hair){ro=.85;f0=.018;}else if(eye){ro=.10;f0=.04;}else if(U.x<.66&&U.y>.69){ro=.45;f0=.04;}
 vec3 irr=probe(P,n);if(!cl&&!hair&&!eye)irr=mix(irr,probe(P,normalize(n+uSun*.4))*vec3(1.12,.96,.9),.45);
 O=fin(lit(P,n,al,irr,ro,f0,0.),0.);})";
#endif
