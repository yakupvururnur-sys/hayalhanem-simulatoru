// Hayalhanem Simülatörü - örnek sahne. Kütüphanesiz C++ -> WebAssembly + WebGL2
#include "world.h"
#include "shaders.h"
#define EX extern "C" __attribute__((visibility("default")))
extern "C"{
void uiFlip(int);
float jsin(float);float jcos(float);float jatan2(float,float);float jexp(float);float jpow(float,float);float jrnd();
int glProg(const char*,const char*,const char*,const char*);int glLoc(int,const char*);void glUse(int);
int glBuf();void glBind(int target,int b);void glData(int target,const void*,int size,int usage);
int glVao();void glBindVao(int);void glAttr(int loc,int n,int type,int norm,int stride,int off,int div);
void glU1i(int,int);void glU1f(int,float);void glU3(int,float,float,float);void glU4(int,float,float,float,float);void glU4v(int,const float*,int);void glU3v(int,const float*,int);void glM4(int,const float*);
void glDraw(int mode,int first,int n);void glDrawE(int mode,int n,int type,int off);void glDrawI(int mode,int n,int inst);
void glEn(int);void glDis(int);void glMask(int);void glBlend(int,int);void glClr(int);void glView(int,int,int,int);void glPoly(float,float);void glColMask(int);void glDFunc(int);
int glDepthTex(int);int glFboDepth(int);int glCubeRT(int);int glFboCube(int cube,int face,int size);void glCubeMip(int);
void glFbo(int);void glTex(int unit,int target,int tex);
void glScene(int w,int h);int glSceneFbo();int glSceneTex();void glResolve();int glBloomFbo(int i);int glBloomTex(int i);
int glTvFbo();int glTvTex();int glLM(int i);int glLN(int i);int glProbe();int glAtlas();
void slotRect(int slot,float*out);
void uiSay(const char*who,const char*text);void uiChoice(int i,const char*);void uiEnd();void uiObj(const char*);void uiToast(const char*);void uiMsg(int g,const char*who,const char*text,int mine);void uiReply(int g,int i,const char*);void uiReplyClear(int g);
void uiGroup(int g,const char*name,int members);void uiMember(int g,const char*name,const char*role);void uiStat(int i,float v);void uiAct(const char*);void uiFade(const char*);void uiTask(int i,int on);void uiFinish(const char*,const char*,const char*);void uiClock(int,int);void uiVakit(const char*);void uiPhoto(int g);void shotDone();int glShotFbo();void uiAsk(int g,int k,int i,const char*);void uiTeam(int i,const char*team,const char*name);void uiSave();void uiStudio(int,int);void uiRead(int page,int total);void uiTag(const char*name,const char*tag);void snd(int id,float vol,float pan);
}
extern "C" void*memset(void*d,int c,__SIZE_TYPE__ n){return __builtin_memset(d,c,n);}
extern "C" void*memcpy(void*d,const void*s,__SIZE_TYPE__ n){return __builtin_memcpy(d,s,n);}
enum{TRI=4,U8T=0x1401,U32T=0x1405,FLT=0x1406,AB=0x8892,EB=0x8893,STAT=0x88E4,DYN=0x88E8,DEPTH=0x0B71,CULL=0x0B44,BLEND=0x0BE2,POLY=0x8037,T2=0x0DE1,TC=0x8513,T3=0x806F};
// ---- matris (satır tabanlı 3x4) ----
struct M{float m[12];};
static M operator*(const M&a,const M&b){M r;for(int i=0;i<3;i++)for(int j=0;j<4;j++)r.m[i*4+j]=a.m[i*4]*b.m[j]+a.m[i*4+1]*b.m[4+j]+a.m[i*4+2]*b.m[8+j]+(j==3?a.m[i*4+3]:0);return r;}
static M tr(float x,float y,float z){return{{1,0,0,x,0,1,0,y,0,0,1,z}};}
static M tr(V3 v){return tr(v.x,v.y,v.z);}
static M sc(float x,float y,float z){return{{x,0,0,0,0,y,0,0,0,0,z,0}};}
static M ry(float a){float s=jsin(a),c=jcos(a);return{{c,0,-s,0,0,1,0,0,s,0,c,0}};} // ileri = (sin,0,-cos)
static M rx(float a){float s=jsin(a),c=jcos(a);return{{1,0,0,0,0,c,-s,0,0,s,c,0}};}
static M rz(float a){float s=jsin(a),c=jcos(a);return{{c,-s,0,0,s,c,0,0,0,0,1,0}};}
static V3 mp(const M&a,V3 p){return{a.m[0]*p.x+a.m[1]*p.y+a.m[2]*p.z+a.m[3],a.m[4]*p.x+a.m[5]*p.y+a.m[6]*p.z+a.m[7],a.m[8]*p.x+a.m[9]*p.y+a.m[10]*p.z+a.m[11]};}
struct M4{float m[16];}; // sütun tabanlı
static M4 mul(const M4&a,const M4&b){M4 r;for(int c=0;c<4;c++)for(int i=0;i<4;i++){float s=0;for(int k=0;k<4;k++)s+=a.m[k*4+i]*b.m[c*4+k];r.m[c*4+i]=s;}return r;}
static M4 viewOf(V3 e,V3 r,V3 u,V3 f){return{{r.x,u.x,-f.x,0,r.y,u.y,-f.y,0,r.z,u.z,-f.z,0,-dot(r,e),-dot(u,e),dot(f,e),1}};}
static M4 persp(float fy,float as,float n,float f){float t=jsin(fy/2)/jcos(fy/2);return{{1/(as*t),0,0,0,0,1/t,0,0,0,0,(f+n)/(n-f),-1,0,0,2*f*n/(n-f),0}};}
// ---- programlar ----
struct Prog{int p,VP,Eye,Sun,Time,SM,Shadow,Env,Ba,Bb,Bc,Cube,Fy,Probe,Fl,LMt,LNt,SunC,Day,Out,Lv,Exp,Lamp,Atlas,TV,F,R,U,B,Pal,Tr,Blink,Wx;};
static Prog pW,pI,pH,pS,pG;static int zW,zI,zH,zWv,zIv,zHv,zHb,pB,pBv,pBl,uBlT,uBlD,pC,uCT,uCT2,uCD;
static Prog load(const char*vs,const char*fs){Prog q;q.p=glProg(vs,HDR,COMMON,fs);
#define L(f,n) q.f=glLoc(q.p,n)
 L(VP,"uVP");L(Eye,"uEye");L(Sun,"uSun");L(Time,"uTime");L(SM,"uSM");L(Shadow,"uShadow");L(Env,"uEnv");L(Ba,"uBa");L(Bb,"uBb");L(Bc,"uBc");L(Cube,"uCube");L(Fy,"uFy");L(Probe,"uProbe");L(Fl,"uFl");L(LMt,"uLM");L(LNt,"uLN");L(SunC,"uSunC");L(Day,"uDay");L(Out,"uOut");L(Lv,"uLv");L(Exp,"uExp");L(Lamp,"uLamp");L(Atlas,"uAtlas");L(TV,"uTV");L(F,"uF");L(R,"uR");L(U,"uU");L(B,"uB[0]");L(Pal,"uPal[0]");L(Tr,"uTr");L(Blink,"uBlink");L(Wx,"uWx");
 glUse(q.p);glU1i(q.Shadow,1);glU1i(q.Env,2);glU1i(q.Probe,3);glU1i(q.LMt,0);glU1i(q.LNt,8);glU1i(q.Atlas,4);glU1i(q.TV,5);return q;}
// ---- sabit ağ ----
struct SV{float p[3],n[3],uv[4],c[4];};
static SV sv[640000];static int nsv=0,roomFirst[NR+2];static int vaoW;
struct Slot{float r[4];};static Slot slots[27];
static V3 fnorm(int f){V3 n={0,0,0};ax(n,f/2)=(f&1)?1:-1;return n;}
static void emitBox(const Box&b){float bev=b.bev;V3 s=b.b-b.a;float mn=Min(s.x,Min(s.y,s.z));if(bev>mn*.45f)bev=mn*.45f;if((bev<.0045f&&b.mat!=M_WOOD)||mn<.013f)bev=0;
  auto vert=[&](int f,V3 p){SV&v=sv[nsv++];int a=f/2;V3 n=fnorm(f);float w=b.lw[f],h=b.lh[f],u,t;
    if(a==0){u=(p.z-b.a.z)/s.z;t=(p.y-b.a.y)/s.y;}else if(a==1){u=(p.x-b.a.x)/s.x;t=(p.z-b.a.z)/s.z;}else{u=(p.x-b.a.x)/s.x;t=(p.y-b.a.y)/s.y;}
    v.p[0]=p.x;v.p[1]=p.y;v.p[2]=p.z;v.n[0]=n.x;v.n[1]=n.y;v.n[2]=n.z;v.uv[0]=(b.lx[f]+u*w)/LM;v.uv[1]=(b.ly[f]+t*h)/LM;v.uv[2]=-1;v.uv[3]=-1;
    if(b.tex!=255&&f==b.texFace){float U=u,T=t;if(f==4||f==1)U=1-U;if(f==3)T=1-T;const float full[4]={0,0,1,1};const float*r=b.tex==254?full:slots[b.tex].r;v.uv[2]=r[0]+U*r[2];v.uv[3]=b.tex==254?T:r[1]+(1-T)*r[3];}
    v.c[0]=b.col.x;v.c[1]=b.col.y;v.c[2]=b.col.z;v.c[3]=b.mat;};
  auto tri=[&](int f0,V3 a,int f1,V3 c,int f2,V3 d){V3 g=cross(c-a,d-a),n=fnorm(f0)+fnorm(f1)+fnorm(f2);if(dot(g,n)<0){V3 t=c;c=d;d=t;int k=f1;f1=f2;f2=k;}vert(f0,a);vert(f1,c);vert(f2,d);};
  auto pt=[&](int f,int sx,int sy,int sz){V3 p;int q[3]={sx,sy,sz};for(int i=0;i<3;i++){float in=(i==f/2)?0:bev;ax(p,i)=q[i]?ax(b.b,i)-in:ax(b.a,i)+in;}return p;};
  for(int f=0;f<6;f++){if(b.skip>>f&1)continue;int a=f/2,k=f&1;V3 q[4];for(int i=0;i<4;i++){int s[3];s[a]=k;s[(a+1)%3]=i&1;s[(a+2)%3]=i>>1;q[i]=pt(f,s[0],s[1],s[2]);}tri(f,q[0],f,q[1],f,q[2]);tri(f,q[1],f,q[3],f,q[2]);}
  if(bev<=0)return;
  for(int c=0;c<3;c++)for(int i=0;i<4;i++){int a=(c+1)%3,d=(c+2)%3;int s0[3],s1[3];s0[a]=s1[a]=i&1;s0[d]=s1[d]=i>>1;s0[c]=0;s1[c]=1;int fa=a*2+(i&1),fd=d*2+(i>>1);V3 p0=pt(fa,s0[0],s0[1],s0[2]),p1=pt(fa,s1[0],s1[1],s1[2]),q0=pt(fd,s0[0],s0[1],s0[2]),q1=pt(fd,s1[0],s1[1],s1[2]);
    // kenar: normaller yumuşak, ışık koordinatı tek yüzden
    int st=nsv;tri(fa,p0,fa,p1,fd,q0);tri(fa,p1,fd,q1,fd,q0);for(int k=st;k<nsv;k++){V3 p={sv[k].p[0],sv[k].p[1],sv[k].p[2]};V3 n={sv[k].n[0],sv[k].n[1],sv[k].n[2]};bool isD=ax(n,d)!=0;V3 e=p;if(isD)ax(e,a)=(i&1)?ax(b.b,a):ax(b.a,a);int save=nsv;vert(fa,e);sv[k].uv[0]=sv[save].uv[0];sv[k].uv[1]=sv[save].uv[1];sv[k].uv[2]=-1;nsv=save;}}
  for(int i=0;i<8;i++){int x=i&1,y=i>>1&1,z=i>>2;int st=nsv;tri(x,pt(x,x,y,z),2+y,pt(2+y,x,y,z),4+z,pt(4+z,x,y,z));for(int k=st+1;k<nsv;k++){sv[k].uv[0]=sv[st].uv[0];sv[k].uv[1]=sv[st].uv[1];}for(int k=st;k<nsv;k++)sv[k].uv[2]=-1;}}
// ---- şekiller ----
struct IV{float p[3],n[3];};static IV iv[60000];static int niv;struct Shape{int vao,n,ib;};static Shape shp[15];
struct Inst{float r[12];float c[4];};static Inst ins[15][NF][2300];static int nin[15][NF]; // [şekil][kat]
enum{CYL,SPH,LEAF,CUP,PINE,TUFT,CAR,CARG,VAN,VANG,BOX,SBOX,SCYL,SSPH,BISC,NSH};
#ifdef V2
#include "v2.h"
#define V2ON true
#else
#define V2ON false
#endif
static void put(int fl,int s,const M&m,V3 c,int mat){
#ifdef V2
  if(v2init&&fl==0&&m.m[3]>-7&&m.m[3]<(m.m[7]>2.6f?7.5f:7.f)&&m.m[11]<6.05f)return;
#endif
  Inst&i=ins[s][fl][nin[s][fl]<2299?nin[s][fl]++:2299];for(int k=0;k<12;k++)i.r[k]=m.m[k];i.c[0]=c.x;i.c[1]=c.y;i.c[2]=c.z;i.c[3]=mat;}
static void lathe(const float*r,const float*y,int n,int seg){for(int i=0;i<n-1;i++){float dr=r[i+1]-r[i],dy=y[i+1]-y[i],l=Sqrt(dr*dr+dy*dy)+1e-6f;for(int s=0;s<seg;s++){float a=6.28319f*s/seg,b=6.28319f*(s+1)/seg;float ca=jcos(a),sa=jsin(a),cb=jcos(b),sb=jsin(b);
    IV v[4]={{{r[i]*ca,y[i],r[i]*sa},{ca*dy/l,-dr/l,sa*dy/l}},{{r[i]*cb,y[i],r[i]*sb},{cb*dy/l,-dr/l,sb*dy/l}},{{r[i+1]*ca,y[i+1],r[i+1]*sa},{ca*dy/l,-dr/l,sa*dy/l}},{{r[i+1]*cb,y[i+1],r[i+1]*sb},{cb*dy/l,-dr/l,sb*dy/l}}};
    int o[6]={0,2,1,1,2,3};for(int k:o)iv[niv++]=v[k];}}}
static void mkShape(int s){Shape&q=shp[s];q.n=niv;q.vao=glVao();glBindVao(q.vao);int b=glBuf();glBind(AB,b);glData(AB,iv,niv*sizeof(IV),STAT);glAttr(0,3,FLT,0,24,0,0);glAttr(1,3,FLT,0,24,12,0);q.ib=glBuf();glBind(AB,q.ib);for(int i=0;i<4;i++)glAttr(2+i,4,FLT,0,64,i*16,1);niv=0;}
static float carB(V3);static float carG(V3);static float vanB(V3);static float vanG(V3);static void surf2(V3,float,int,int,int,float(*)(V3),int);
static void shapes(){{float r[]={0,.5f,.5f,0},y[]={0,0,1,1};lathe(r,y,4,24);mkShape(CYL);}
  {float r[15],y[15];for(int i=0;i<15;i++){float a=3.14159f*i/14;r[i]=.5f*jsin(a);y[i]=-.5f*jcos(a);}for(int i=0;i<14;i++)lathe(r+i,y+i,2,16);for(int i=0;i<niv;i++)for(int k=0;k<3;k++)iv[i].n[k]=iv[i].p[k]*2;mkShape(SPH);}
  {for(int i=0;i<6;i++){float a=i/6.f,b=(i+1)/6.f;auto w=[](float t){return .5f*jsin(3.14159f*jpow(t,.7f));};auto h=[](float t){return t*.9f-t*t*.5f;};V3 p[4]={{-w(a),h(a),-a},{w(a),h(a),-a},{-w(b),h(b),-b},{w(b),h(b),-b}};int o[6]={0,1,2,1,3,2};V3 n=norm(cross(p[1]-p[0],p[2]-p[0]));for(int k:o)iv[niv++]={{p[k].x,p[k].y,p[k].z},{n.x,n.y,n.z}};}mkShape(LEAF);}
  {float r[]={0,.30f,.42f,.36f,.34f,.46f,.50f},y[]={0,0,.18f,.45f,.6f,.88f,1};lathe(r,y,7,16);mkShape(CUP);}
  {const int sg=22;for(int s=0;s<sg;s++){float a=6.28319f*s/sg,b=6.28319f*(s+1)/sg;auto R=[](int i){return i%2?.40f:.5f;};auto Y=[](int i){return i%2?.10f:0.f;};V3 A={R(s)*jcos(a),Y(s),R(s)*jsin(a)},B={R((s+1)%sg)*jcos(b),Y((s+1)%sg),R((s+1)%sg)*jsin(b)},T={0,1,0},M0={.12f*jcos(a),.52f,.12f*jsin(a)},M1={.12f*jcos(b),.52f,.12f*jsin(b)};auto t3=[](V3 a,V3 b,V3 c){V3 n=norm(cross(b-a,c-a));if(n.y<0){n=n*-1;V3 t=b;b=c;c=t;}V3 v[3]={a,b,c};for(auto&q:v){V3 m=norm(n+norm({q.x,.2f,q.z})*.8f);iv[niv++]={{q.x,q.y,q.z},{m.x,m.y,m.z}};}};t3(A,M0,B);t3(B,M0,M1);t3(M0,T,M1);t3(A,B,{0,.18f,0});}mkShape(PINE);}
  {for(int i=0;i<9;i++){float a=i*2.4f,t=.55f+.45f*((i*7%9)/9.f);V3 d={jcos(a),0,jsin(a)},sd={-d.z*.035f,0,d.x*.035f},b0=d*.12f,m=d*.24f+V3{0,.6f*t,0},e=d*.5f+V3{0,1.0f*t,0};V3 v[9]={b0+sd,b0-sd,m+sd*.8f,b0-sd,m-sd*.8f,m+sd*.8f,m+sd*.8f,m-sd*.8f,e};for(auto&q:v)iv[niv++]={{q.x,q.y,q.z},{d.x*.4f,.9f,d.z*.4f}};}mkShape(TUFT);}
  {for(int f=0;f<6;f++){int a=f/2,b=(a+1)%3,c=(a+2)%3;float g=(f&1)?.5f:-.5f;V3 n={0,0,0};ax(n,a)=g*2;auto P=[&](float u,float v){V3 p;ax(p,a)=g;ax(p,b)=u;ax(p,c)=v;iv[niv++]={{p.x,p.y,p.z},{n.x,n.y,n.z}};};if(f&1){P(-.5f,-.5f);P(.5f,-.5f);P(.5f,.5f);P(-.5f,-.5f);P(.5f,.5f);P(-.5f,.5f);}else{P(-.5f,-.5f);P(.5f,.5f);P(.5f,-.5f);P(-.5f,-.5f);P(-.5f,.5f);P(.5f,.5f);}}mkShape(BOX);}
  {for(int f=0;f<6;f++){int a=f/2,b=(a+1)%3,c=(a+2)%3;float g=(f&1)?.5f:-.5f;V3 n={0,0,0};ax(n,a)=g*2;auto P=[&](float u,float v){V3 p;ax(p,a)=g;ax(p,b)=u;ax(p,c)=v;iv[niv++]={{p.x,p.y,p.z},{n.x,n.y,n.z}};};if(f&1){P(-.5f,-.5f);P(.5f,-.5f);P(.5f,.5f);P(-.5f,-.5f);P(.5f,.5f);P(-.5f,.5f);}else{P(-.5f,-.5f);P(.5f,.5f);P(.5f,-.5f);P(-.5f,-.5f);P(-.5f,.5f);P(.5f,.5f);}}mkShape(SBOX);}
  {float r[]={0,.47f,.5f,.5f,.47f,0},y[]={0,0,.04f,.96f,1,1};lathe(r,y,6,10);mkShape(SCYL);}
  {float r[8],y[8];for(int i=0;i<8;i++){float a=3.14159f*i/7;r[i]=.5f*jsin(a);y[i]=-.5f*jcos(a);}for(int i=0;i<7;i++)lathe(r+i,y+i,2,10);for(int i=0;i<niv;i++)for(int k=0;k<3;k++)iv[i].n[k]=iv[i].p[k]*2;mkShape(SSPH);}
  {const int sg=36;auto R=[](int i){return .5f-.035f*(i%2);};for(int i=0;i<sg;i++){float a=6.28319f*i/sg,b=6.28319f*(i+1)/sg;V3 A={R(i)*jcos(a),0,R(i)*jsin(a)},B={R(i+1)*jcos(b),0,R(i+1)*jsin(b)},up={0,1,0};V3 A1=A*.96f+up*.85f,B1=B*.96f+up*.85f,A2=A*.82f+up,B2=B*.82f+up,C={0,.92f,0};auto q=[&](V3 a,V3 b,V3 c){V3 n=norm(cross(b-a,c-a));if(n.y<0||dot(n,a)<-.01f){n=n*-1;V3 t=b;b=c;c=t;}V3 v[3]={a,b,c};for(auto&z:v)iv[niv++]={{z.x,z.y,z.z},{n.x,n.y,n.z}};};q(A,A1,B);q(B,A1,B1);q(A1,A2,B1);q(B1,A2,B2);q(A2,C,B2);}mkShape(BISC);}
  surf2({-1.0f,.1f,-2.25f},.075f,28,20,61,carB,CAR);surf2({-1.0f,.72f,-2.0f},.032f,63,24,126,carG,CARG);surf2({-1.1f,.2f,-2.7f},.085f,27,26,66,vanB,VAN);surf2({-1.1f,1.0f,-2.7f},.055f,41,22,101,vanG,VANG);}
static bool decor=false;static void teaExtras(int f,V3 p);
static void tea(int f,V3 p,float s=1){V3 pc={.80f,.79f,.76f};put(f,CYL,tr(p)*sc(.062f*s,.005f,.062f*s),pc,2);put(f,CYL,tr(p+V3{0,.004f,0})*sc(.108f*s,.004f,.108f*s),pc,2);put(f,CYL,tr(p+V3{0,.0078f,0})*sc(.085f*s,.0012f,.085f*s),{.45f,.05f,.03f},2);
  put(f,CUP,tr(p+V3{0,.008f,0})*sc(.056f*s,.076f*s,.056f*s),{.36f,.055f,.010f},2);put(f,CYL,tr(p+V3{0,.0805f*s,0})*sc(.0565f*s,.0035f*s,.0565f*s),{.74f,.78f,.80f},2);put(f,CYL,tr(p+V3{0,.0815f*s,0})*sc(.049f*s,.0028f*s,.049f*s),{.30f,.040f,.006f},2);if(decor&&p.y-FYof(f)<.95f)teaExtras(f,p);}
static void plant(int f,float x,float z,float s,u32 sd,float y0=-999){float y=y0>-900?y0:FYof(f);{int o=curRoom;curRoom=R0[f];reg(K_PLANT,{x,y+.6f,z});curRoom=o;}float r[]={0};(void)r;put(f,CYL,tr(x,y,z)*sc(.36f*s,.34f*s,.36f*s),{.70f,.68f,.63f},0);put(f,CYL,tr(x,y+.33f*s,z)*sc(.32f*s,.012f,.32f*s),{.05f,.03f,.02f},5);
  for(int i=0;i<22;i++){sd=sd*1664525u+1013904223u;float a=i*2.399f,t=(sd>>8&255)/255.f,l=(.55f+.45f*t)*s;float tilt=.35f+(i/22.f)*.9f;put(f,LEAF,tr(x,y+(.36f+.35f*(1-i/22.f))*s,z)*ry(a)*rx(1.35f-tilt)*sc(.17f*s,l*.9f,l),{.05f+.05f*t,.17f+.09f*t,.045f},4);}}
static void props(){plant(0,6.4f,.75f,1.1f,5);plant(0,.55f,5.4f,.9f,77);plant(0,-.5f,.6f,1,9);plant(0,6.5f,7.3f,1.1f,21);plant(1,-6.4f,1.0f,1.25f,3);plant(1,.35f,8.5f,1,14);plant(1,6.5f,.7f,1.1f,55);
  tea(0,{3.75f,.75f,1.95f});put(0,CYL,tr(5.05f,.75f,1.5f)*sc(.08f,.11f,.08f),{.05f,.05f,.055f},0);for(int i=0;i<4;i++)put(0,CYL,tr(5.03f+.012f*i,.80f,1.49f+.01f*(i&1))*rz(.12f*(i-1.5f))*sc(.008f,.16f,.008f),i&1?V3{.5f,.08f,.05f}:V3{.05f,.12f,.4f},0);
  // stüdyo: ışık ve kamera
  {M b=tr(-4.95f,0,1.05f);put(0,CYL,b*sc(.03f,1.9f,.03f),BLACK,0);for(int i=0;i<3;i++)put(0,CYL,b*ry(i*2.094f)*tr(0,.45f,0)*rx(2.5f)*sc(.02f,.56f,.02f),BLACK,0);put(0,CYL,b*tr(0,1.85f,0)*ry(-.9f)*rx(-1.9f)*sc(.62f,.03f,.62f),{1,.93f,.82f},3);
   M c=tr(-4.95f,0,4.55f);for(int i=0;i<3;i++)put(0,CYL,c*ry(i*2.094f)*tr(0,1.2f,0)*rx(2.82f)*sc(.025f,1.26f,.025f),BLACK,0);put(0,SPH,c*tr(0,1.3f,0)*sc(.16f,.15f,.2f),BLACK,0);put(0,CYL,c*tr(0,1.3f,0)*ry(-1.0f)*rx(-1.5708f)*sc(.08f,.2f,.08f),{.05f,.05f,.06f},2);}
  // çay tarafı
  {V3 s={5.9f,F3+1.03f,7.35f};V3 k={.05f,.052f,.056f};put(1,CYL,tr(s)*sc(.42f,.03f,.34f),k,0);for(int i=0;i<2;i++){V3 q=s+V3{i?.13f:-.13f,.03f,.02f};put(1,CYL,tr(q)*sc(.19f,.42f,.19f),{.66f,.67f,.69f},1);put(1,CYL,tr(q+V3{0,.42f,0})*sc(.20f,.03f,.20f),k,0);put(1,CYL,tr(q+V3{0,.10f,-.09f})*rx(-1.5708f)*sc(.03f,.07f,.03f),k,0);put(1,SPH,tr(q+V3{0,.30f,-.095f})*sc(.03f,.03f,.01f),{.1f,.95f,.78f},3);}}
  for(int i=0;i<9;i++)tea(1,{4.0f+(i%5)*.13f,F3+1.03f,7.25f+(i/5)*.15f});
  for(int r=0;r<2;r++)for(int i=0;i<14;i++){float x=3.65f+i*.2f;if(r)put(1,CUP,tr(x,F3+1.45f+.40f,8.8f)*sc(.075f,.10f,.075f),{.66f,.66f,.63f},2);else put(1,CYL,tr(x,F3+1.45f,8.8f)*sc(.11f,.14f+.03f*(i%3),.11f),i%3?V3{.09f,.095f,.10f}:V3{.10f,.32f,.30f},0);}
  tea(1,{-3.85f,F3+.40f,2.8f});tea(1,{-3.3f,F3+.40f,2.75f});tea(1,{-3.6f,F3+.40f,3.05f});tea(1,{3.25f,F3+.74f,4.55f});tea(1,{3.6f,F3+.74f,4.7f});
  put(1,CYL,tr(-3.0f,F3+1.07f,7.45f)*sc(.12f,.2f,.12f),{.13f,.26f,.21f},2);for(int i=0;i<7;i++)put(1,SPH,tr(-3.0f+.07f*jcos(i*2.4f),F3+1.36f+.03f*(i%3),7.45f+.07f*jsin(i*2.4f))*sc(.08f,.07f,.08f),i%2?V3{.7f,.62f,.5f}:V3{.55f,.12f,.12f},5);}
static int baseIn[NSH][NF];
// ---- insan ağı: SDF -> yüzey ağı ----
struct HV{float p[3],n[3],b[4],x[4];};static HV hv[90000];static u32 hi[520000];static int nhv,nhi,vaoH,lodI[4];
enum{PEL,CHE,HEA,UL,UR,FL_,FR_,TL,TR_,SL,SR,OL,OR,NB=14};
static const V3 J[13]={{0,.95f,0},{0,1.10f,0},{0,1.47f,.005f},{-.175f,1.41f,.01f},{.175f,1.41f,.01f},{-.235f,1.135f,.015f},{.235f,1.135f,.015f},{-.09f,.92f,0},{.09f,.92f,0},{-.10f,.50f,-.005f},{.10f,.50f,-.005f},{-.105f,.09f,.02f},{.105f,.09f,.02f}};
static const int PAR[13]={-1,0,1,1,1,3,4,0,0,7,8,9,10};
static const V3 ENDP[13]={{0,1.05f,0},{0,1.40f,0},{0,1.7f,0},J[5],J[6],{-.285f,.80f,-.015f},{.285f,.80f,-.015f},J[9],J[10],J[11],J[12],{-.11f,.04f,-.15f},{.11f,.04f,-.15f}};
static float smin(float a,float b,float k){float h=Max(k-Abs(a-b),0)/k;return Min(a,b)-h*h*k*.25f;}
static float smax(float a,float b,float k){return -smin(-a,-b,k);}
static float cone(V3 p,V3 a,V3 b,float ra,float rb){V3 d=b-a;float t=Clamp(dot(p-a,d)/dot(d,d),0,1);return len(p-a-d*t)-Mix(ra,rb,t);}
static float ell(V3 p,V3 c,V3 r){V3 q=p-c;float k0=len({q.x/r.x,q.y/r.y,q.z/r.z}),k1=len({q.x/(r.x*r.x),q.y/(r.y*r.y),q.z/(r.z*r.z)});return k0*(k0-1)/Max(k1,1e-4f);}
static float armSDF(V3 p){V3 a={Abs(p.x),p.y,p.z};return smin(cone(a,J[4],J[6],.062f,.049f),cone(a,J[6],{.272f,.885f,0},.049f,.040f),.02f);}
static float handSDF(V3 p){V3 a={Abs(p.x),p.y,p.z};float d=cone(a,{.270f,.90f,0},{.274f,.865f,-.003f},.025f,.026f);d=smin(d,ell(a,{.282f,.825f,-.010f},{.019f,.046f,.038f}),.02f);
  for(int i=0;i<4;i++){float z=-.040f+i*.0185f;d=smin(d,cone(a,{.284f,.80f,z},{.283f-.006f,.735f+(i==3?.018f:i==0?.008f:0),z-.004f},.0092f,.0072f),.007f);}
  return smin(d,smin(cone(a,{.272f,.85f,-.03f},{.262f,.805f,-.058f},.012f,.010f),cone(a,{.262f,.805f,-.058f},{.256f,.775f,-.062f},.010f,.008f),.006f),.012f);}
static float torso(V3 p){V3 q={p.x,p.y,p.z};float d=ell(q,{0,1.27f,.005f},{.172f,.215f,.112f});d=smin(d,ell(q,{0,1.06f,-.006f},{.152f,.18f,.108f}),.10f);d=smin(d,cone({Abs(p.x),p.y,p.z},{.03f,1.425f,.012f},{.155f,1.405f,.01f},.055f,.056f),.05f);return d;}
static float legs(V3 p){V3 a={Abs(p.x),p.y,p.z};float d=ell(a,{.02f,.95f,.008f},{.150f,.115f,.112f});d=smin(d,smin(cone(a,J[8],J[10],.088f,.062f),cone(a,J[10],{.105f,.085f,.012f},.062f,.052f),.03f),.05f);return d;}
static float shoes(V3 p){V3 a={Abs(p.x),p.y,p.z};float d=cone(a,{.107f,.048f,.035f},{.112f,.040f,-.125f},.044f,.040f);d=smin(d,cone(a,{.106f,.09f,.02f},{.107f,.05f,-.02f},.040f,.044f),.03f);return smax(d,-(p.y-.002f),.008f);}
static float bodySDF(V3 p){float t=torso(p),a=armSDF(p);float shirt=smin(t,a,.028f);if(p.y<.93f)shirt=Max(shirt,.93f-p.y);
  shirt=Min(shirt,handSDF(p));float d=Min(smin(shirt,legs(p),.012f),shoes(p));
  V3 q=p-V3{0,1.462f,.004f};float yy=q.y-q.z*-.25f;float r=Sqrt(q.x*q.x+q.z*q.z);float col=Max(Abs(r-.064f+yy*.12f)-.0045f,Abs(yy)-.022f);d=smin(d,col,.008f);return d;}
static float skull(V3 p){float d=ell(p,{0,1.668f,.012f},{.0755f,.098f,.094f});d=smin(d,ell(p,{0,1.60f,-.022f},{.062f,.076f,.070f}),.045f);d=smin(d,ell(p,{0,1.543f,-.052f},{.034f,.024f,.036f}),.035f);return d;}
static float hairF(V3 p){ // <0: saç bölgesi (z'ye göre değişen saç çizgisi)
  static const float zs[7]={-.12f,-.055f,-.03f,.008f,.028f,.05f,.2f},ys[7]={1.704f,1.698f,1.668f,1.652f,1.60f,1.556f,1.55f};float y=ys[6];for(int k=0;k<6;k++)if(p.z<zs[k+1]){float t=Clamp((p.z-zs[k])/(zs[k+1]-zs[k]),0,1);y=Mix(ys[k],ys[k+1],t);break;}
  if(p.z<-.03f)y-=Max(0.f,Abs(p.x)-.03f)*.25f;return (y-p.y)*.7f;}
static float beardF(V3 p){float ax=Abs(p.x);float top=1.546f+ax*ax*9.f+(p.z>-.055f?(p.z+.055f)*.95f:0);float a=p.y-top;a=Max(a,p.z+.002f);a=Max(a,(1.53f-p.y)-(-p.z-.03f)*.35f);float m=Max(Abs(p.y-1.5755f)-.0065f,ax-.034f);float lipc=len({(ax)/.024f,(p.y-1.5605f)/.0095f,0})-1;a=Min(a,m);a=Max(a,-lipc*.01f);a=Max(a,1.512f-p.y);return a;}
static float headSDF(V3 p,float*hr=0,float*br=0){V3 a={Abs(p.x),p.y,p.z};float s=skull(p),d=s;
  d=smin(d,cone(a,{.012f,1.6535f,-.078f},{.042f,1.652f,-.063f},.010f,.009f),.018f);
  d=smin(d,ell(a,{.043f,1.603f,-.058f},{.020f,.016f,.018f}),.03f);
  d=smax(d,-ell(a,{.0325f,1.634f,-.094f},{.017f,.011f,.018f}),.014f);
  d=Min(d,len(a-V3{.0315f,1.632f,-.0685f})-.0142f);
  d=smin(d,cone(a,{.030f,1.6405f,-.0725f},{.040f,1.6385f,-.068f},.0105f,.0085f),.006f)+0;
  d=smin(d,cone(a,{0,1.640f,-.082f},{0,1.600f,-.107f},.0075f,.0105f),.014f);d=smin(d,len(a-V3{.011f,1.5975f,-.095f})-.0085f,.007f);
  d=smin(d,ell(a,{0,1.5645f,-.0905f},{.024f,.0055f,.010f}),.007f);d=smin(d,ell(a,{0,1.5558f,-.0885f},{.020f,.0062f,.010f}),.007f);d=smax(d,-ell(a,{0,1.5605f,-.101f},{.026f,.0012f,.012f}),.003f);
  float ear=ell(a,{.0795f,1.622f,.012f},{.009f,.030f,.018f});ear=smax(ear,-ell(a,{.089f,1.624f,.006f},{.008f,.019f,.010f}),.006f);d=smin(d,ear,.008f);
  d=smin(d,cone(p,{0,1.43f,.012f},{0,1.56f,.012f},.055f,.052f),.03f);
  float h=hairF(p),b=beardF(p);if(hr)*hr=h;if(br)*br=b;
  float hs=smax(s-Mix(.0035f,.0105f,Clamp((p.y-1.60f)/.10f,0,1))-.017f*Clamp((p.y-1.70f)/.06f,0,1)*Clamp((-p.z+.03f)/.10f,0,1)*(.8f+.2f*jsin(p.x*260+p.z*90)),h,.010f);d=smin(d,hs,.004f);float bs=smax(s-.0065f,b,.008f);d=smin(d,bs,.004f);return d;}
static float fld[2000000];static int vid[2000000];
template<class F>static void surf(V3 o,float c,int nx,int ny,int nz,F f,bool head){int sy=nx,sz=nx*ny;for(int z=0;z<nz;z++)for(int y=0;y<ny;y++)for(int x=0;x<nx;x++)fld[z*sz+y*sy+x]=f(V3{o.x+x*c,o.y+y*c,o.z+z*c});
  static const int E[12][2]={{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};
  for(int z=0;z<nz-1;z++)for(int y=0;y<ny-1;y++)for(int x=0;x<nx-1;x++){int i=z*sz+y*sy+x;vid[i]=-1;float v[8];int m=0;for(int k=0;k<8;k++){v[k]=fld[i+(k&1)+(k>>1&1)*sy+(k>>2)*sz];if(v[k]<0)m|=1<<k;}if(m==0||m==255)continue;
    V3 s={0,0,0};int n=0;for(auto&e:E){float a=v[e[0]],b=v[e[1]];if((a<0)==(b<0))continue;float t=a/(a-b);V3 p={Mix(e[0]&1,e[1]&1,t),Mix(e[0]>>1&1,e[1]>>1&1,t),Mix(e[0]>>2,e[1]>>2,t)};s=s+p;n++;}
    V3 p=V3{o.x+x*c,o.y+y*c,o.z+z*c}+s*(c/n);float h=c*.35f;V3 g=norm({f({p.x+h,p.y,p.z})-f({p.x-h,p.y,p.z}),f({p.x,p.y+h,p.z})-f({p.x,p.y-h,p.z}),f({p.x,p.y,p.z+h})-f({p.x,p.y,p.z-h})});
    p=p-g*f(p);if(nhv>=89999)return;HV&q=hv[nhv];vid[i]=nhv++;q={{p.x,p.y,p.z},{g.x,g.y,g.z},{2,2,1,0},{0,0,0,1}};
    if(head){headSDF(p,&q.x[0],&q.x[1]);if(p.y<1.49f){float t=Clamp((p.y-1.44f)/.05f,0,1);q.b[0]=2;q.b[1]=1;q.b[2]=t;q.b[3]=1-t;}}
    else{float w[13];int a=0,b=0;static const float rad[13]={.12f,.13f,9,.055f,.055f,.04f,.04f,.08f,.08f,.055f,.055f,.04f,.04f};for(int k=0;k<13;k++){if(k==2){w[k]=0;continue;}if(k>2&&((k&1)==(p.x>0))){w[k]=0;continue;}float d=Max(cone(p,J[k],ENDP[k],rad[k],rad[k]),-.02f)+.032f;w[k]=1/(d*d*d*d);}
      float ha=armSDF(p),ht=torso(p);if(p.y<1.02f)ht=Min(ht,legs(p));bool arm=Min(ha,handSDF(p))<ht;if(p.y<.72f)arm=false;for(int k=0;k<13;k++){bool ak=k>=3&&k<=6;if(ak!=arm&&!(p.y>1.33f&&(k==1||k==3||k==4)))w[k]=0;}
      for(int k=1;k<13;k++)if(w[k]>w[a])a=k;b=a?0:1;for(int k=0;k<13;k++)if(k!=a&&w[k]>w[b])b=k;float t=w[a]+w[b];q.b[0]=a;q.b[1]=b;q.b[2]=w[a]/t;q.b[3]=w[b]/t;q.x[0]=handSDF(p)<ha?1:-1;q.x[2]=arm?1:0;if(p.y>1.30f&&ht<.03f)q.x[2]=Clamp((ht-ha)*25+.5f,0,1);q.x[3]=0;}}
  for(int z=1;z<nz-1;z++)for(int y=1;y<ny-1;y++)for(int x=1;x<nx-1;x++){int i=z*sz+y*sy+x;bool a=fld[i]<0;int d[3]={1,sy,sz};for(int k=0;k<3;k++){if((fld[i+d[k]]<0)==a)continue;int u=d[(k+1)%3],v=d[(k+2)%3];int q[4]={vid[i],vid[i-u],vid[i-u-v],vid[i-v]};if(q[0]<0||q[1]<0||q[2]<0||q[3]<0||nhi>519990)continue;int o[6]={0,1,2,0,2,3};for(int t=0;t<6;t++)hi[nhi++]=q[a?o[t]:o[5-t]];}}}
static float carB(V3 p){V3 q={Abs(p.x),p.y,p.z};auto bx=[](V3 p,V3 c,V3 h,float r){V3 d={Abs(p.x-c.x)-h.x+r,Abs(p.y-c.y)-h.y+r,Abs(p.z-c.z)-h.z+r};V3 m={Max(d.x,0),Max(d.y,0),Max(d.z,0)};return len(m)+Min(Max(d.x,Max(d.y,d.z)),0)-r;};
  float d=bx(q,{0,.56f,0},{.84f,.30f,2.05f},.20f);float zz=p.z-.25f,sl=(p.y-.8f)*.75f;V3 c={q.x+Max(0.f,p.y-.8f)*.28f,p.y,zz};d=smin(d,bx(c,{0,.98f,0},{.74f,.44f,1.42f-Clamp(sl,0,.6f)},.20f),.10f);
  for(int k=-1;k<2;k+=2){V3 w={Max(0.f,.62f-q.x),p.y-.33f,p.z-k*1.28f};d=smax(d,-(len(w)-.39f),.04f);}return d;}
static float carG(V3 p){V3 q={Abs(p.x),p.y,p.z};float in=carB(p);float band=Max(Abs(p.y-1.08f)-.17f,-1.f);float pil=Min(Abs(p.z-.32f)-.03f,q.x>.55f?Min(Abs(p.z+.72f)-.05f,Abs(p.z-1.22f)-.05f):9.f);pil=q.x>.60f?pil:9.f;float cor=Abs(q.x-.62f)<.035f&&(p.z<-.85f||p.z>1.4f)?-1.f:9.f;(void)cor;return Max(Max(in-.006f,band),-pil);}
static float vanB(V3 p){V3 q={Abs(p.x),p.y,p.z};auto bx=[](V3 p,V3 c,V3 h,float r){V3 d={Abs(p.x-c.x)-h.x+r,Abs(p.y-c.y)-h.y+r,Abs(p.z-c.z)-h.z+r};V3 m={Max(d.x,0),Max(d.y,0),Max(d.z,0)};return len(m)+Min(Max(d.x,Max(d.y,d.z)),0)-r;};
  float fr=Max(0.f,p.y-1.05f)*.55f;V3 c={q.x+Max(0.f,p.y-1.1f)*.08f,p.y,p.z<0?p.z-Min(fr,.7f):p.z};float d=bx(c,{0,1.25f,.1f},{.95f,.92f,2.5f},.22f);for(int k=-1;k<2;k+=2){V3 w={Max(0.f,.70f-q.x),p.y-.36f,p.z-(k>0?1.6f:-1.45f)};d=smax(d,-(len(w)-.43f),.04f);}return d;}
static float vanG(V3 p){V3 q={Abs(p.x),p.y,p.z};float in=vanB(p);float pil=9;if(q.x>.72f){float f=(p.z+1.6f)/.95f;f=Abs(f-(int)(f+(f>0?.5f:-.5f)))*.95f;pil=f-.045f;}return Max(Max(in-.007f,Abs(p.y-1.55f)-.27f),-pil);}
static void surf2(V3 o,float c,int nx,int ny,int nz,float(*f)(V3),int sh);
static void mkHuman(){static const float cb[3]={.0095f,.0165f,.030f},ch[3]={.0036f,.0075f,.0140f};for(int l=0;l<3;l++){lodI[l]=nhi;surf({-.36f,-.01f,-.20f},cb[l],(int)(.73f/cb[l]),(int)(1.54f/cb[l]),(int)(.36f/cb[l])+1,bodySDF,false);surf({-.108f,1.425f,-.132f},ch[l],(int)(.217f/ch[l])+1,(int)(.362f/ch[l])+1,(int)(.262f/ch[l])+1,[](V3 p){return headSDF(p);},true);}lodI[3]=nhi;
  vaoH=glVao();glBindVao(vaoH);int b=glBuf();glBind(AB,b);glData(AB,hv,nhv*sizeof(HV),STAT);glAttr(0,3,FLT,0,56,0,0);glAttr(1,3,FLT,0,56,12,0);glAttr(2,4,FLT,0,56,24,0);glAttr(3,4,FLT,0,56,40,0);int e=glBuf();glBind(EB,e);glData(EB,hi,nhi*4,STAT);}
static void surf2(V3 o,float c,int nx,int ny,int nz,float(*f)(V3),int sh){int v0=nhv,i0=nhi;surf(o,c,nx,ny,nz,f,true);niv=0;for(int i=i0;i<nhi&&niv<59999;i++){HV&h=hv[hi[i]];iv[niv++]={{h.p[0],h.p[1],h.p[2]},{h.n[0],h.n[1],h.n[2]}};}nhv=v0;nhi=i0;mkShape(sh);}
// ---- yayla arazisi ----
static float hash2(int x,int y){u32 h=x*374761393u+y*668265263u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffff)/65535.f;}
static float noise2(float x,float y){int ix=(int)__builtin_floorf(x),iy=(int)__builtin_floorf(y);float fx=x-ix,fy=y-iy;fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);return Mix(Mix(hash2(ix,iy),hash2(ix+1,iy),fx),Mix(hash2(ix,iy+1),hash2(ix+1,iy+1),fx),fy);}
static float terr(float x,float z){float r=Sqrt(x*x+z*z);float k=Clamp((r-12)/30,0,1);float h=k*k*(3+13*noise2(x*.045f+7,z*.045f+3))+k*1.6f*noise2(x*.17f,z*.17f);if(z>8)h*=Clamp(1.f-(6-Abs(x-2.5f))*.25f,.12f,1);return h-140;}
static int vmk[5];static float exS=1;static void extr(const float(*p)[2],int n,float z0,float z1,V3 c,int m){auto V=[&](float x,float y,float z,V3 nn){sv[nsv++]={{x,y*exS-120,z},{nn.x,nn.y,nn.z},{0,0,-1,-1},{c.x,c.y,c.z,(float)m}};};float ar=0;for(int i=0;i<n;i++){int j=(i+1)%n;ar+=p[i][0]*p[j][1]-p[j][0]*p[i][1];}
  for(int s=0;s<2;s++)for(int i=1;i<n-1;i++){int a=i,b=i+1;if((s==1)!=(ar>0)){int t=a;a=b;b=t;}float z=s?z1:z0;V3 nn={0,0,s?1.f:-1.f};V(p[0][0],p[0][1],z,nn);V(p[a][0],p[a][1],z,nn);V(p[b][0],p[b][1],z,nn);}
  for(int i=0;i<n;i++){int j=(i+1)%n;float dx=p[j][0]-p[i][0],dy=p[j][1]-p[i][1];V3 nn=norm({dy,-dx,0});if(ar<0)nn=nn*-1;int a=i,b=j;if(ar<0){a=j;b=i;}V(p[a][0],p[a][1],z1,nn);V(p[a][0],p[a][1],z0,nn);V(p[b][0],p[b][1],z0,nn);V(p[a][0],p[a][1],z1,nn);V(p[b][0],p[b][1],z0,nn);V(p[b][0],p[b][1],z1,nn);}}
static void mtMesh();static void ground(){const int NX=64,NZ=72;auto V=[&](int i,int j){float x=-64+i*2.f,z=-58+j*2.f;float r=Max(0.f,Abs(x)-27)*.05f;auto hh=[&](float X,float Z){float r2=Max(0.f,Abs(X)-28);if(V2ON&&X<-20)r2*=Clamp((Z-25)/10,0,1);return outH(Z)+(r2>0?noise2(X*.08f,Z*.08f)*Min(r2*.12f,3.f):0)+(Z>53?noise2(X*.07f,Z*.09f+5)*Min((Z-53)*.14f,4.f):0);};(void)r;V3 n=norm({hh(x-.5f,z)-hh(x+.5f,z),1,hh(x,z-.5f)-hh(x,z+.5f)});sv[nsv++]={{x,hh(x,z)-120-.004f,z},{n.x,n.y,n.z},{0,0,-1,-1},{.15f,.2f,.06f,M_GROUND}};};for(int j=0;j<NZ;j++)for(int i=0;i<NX;i++){V(i,j);V(i,j+1);V(i+1,j);V(i+1,j);V(i,j+1);V(i+1,j+1);}
  if(V2ON){auto Q=[&](float x,float z){sv[nsv++]={{x,-120.004f,z},{0,1,0},{0,0,-1,-1},{.15f,.2f,.06f,M_GROUND}};};for(int i=0;i<30;i++)for(int j=0;j<4;j++){float x1=-64-i*20.f,x0=x1-20,z0=-58+j*29.f,z1=z0+29;Q(x0,z0);Q(x0,z1);Q(x1,z0);Q(x1,z0);Q(x0,z1);Q(x1,z1);}mtMesh();}}
static void facade(){if(bmk[3]>=nBox)vmk[3]=nsv;ground();vmk[4]=nsv;exS=BSC;V3 w={.70f,.70f,.69f},nv={.022f,.038f,.056f},L={1.f,.96f,.88f};
  {const float p[][2]={{.75f,10.7f},{14.6f,8.35f},{14.9f,8.95f},{2.3f,11.45f},{.75f,11.45f}};extr(p,5,11.9f,15,w,M_METAL);}
  {const float p[][2]={{.75f,11.4f},{2.35f,11.4f},{2.0f,3.1f},{1.05f,3.1f}};extr(p,4,11.9f,15,w,M_METAL);}
  {const float p[][2]={{1.05f,3.1f},{2.0f,3.1f},{1.3f,0},{.95f,0}};extr(p,4,13.6f,15,w,M_METAL);}
  {const float p[][2]={{-11.9f,0},{-13.6f,0},{-16.8f,9.9f},{-11.9f,10.9f}};extr(p,4,13.0f,BZ-1,nv,M_PANEL);}
  {const float p[][2]={{13,0},{14.2f,8.4f},{13,8.6f}};extr(p,3,15,BZ,nv,M_PANEL);}
  auto ln=[&](float x0,float y0,float x1,float y1,float z){float dx=x1-x0,dy=y1-y0,l=Sqrt(dx*dx+dy*dy);dx*=.045f/l;dy*=.045f/l;const float p[][2]={{x0-dy,y0+dx},{x0+dy,y0-dx},{x1+dy,y1-dx},{x1-dy,y1+dx}};extr(p,4,z-.05f,z,L,M_LEDN);};
  ln(2.3f,11.45f,14.9f,8.95f,11.92f);ln(.75f,11.45f,2.3f,11.45f,11.92f);ln(.75f,11.4f,1.05f,3.1f,11.92f);ln(1.05f,3.1f,.95f,0,13.6f);ln(-13.6f,0,-16.8f,9.9f,13.0f);ln(-16.8f,9.9f,-11.9f,10.9f,13.0f);exS=1;ln(-5.0f,0,-5.0f,3.9f,13.4f);ln(-5.0f,3.9f,-1.0f,3.9f,13.4f);ln(-1.0f,3.9f,-1.0f,0,13.4f);}
static void rod(int fl,V3 a,V3 b,float r,V3 c,int m){V3 d=b-a;float l=len(d);V3 y=d*(1/l),x=norm(Abs(y.y)<.9f?cross(y,{0,1,0}):cross(y,{1,0,0})),z=cross(x,y);M q={{x.x*r,y.x*l,z.x*r,a.x,x.y*r,y.y*l,z.y*r,a.y,x.z*r,y.z*l,z.z*r,a.z}};put(fl,CYL,q,c,m);}
static const V3 CHR_={.55f,.56f,.58f};
static float trI[60][3];static int nTr=0;static float pcI[16][8];static int nPcI=0;static void carAt(float x,float z,float yw,V3 c,bool van,float y=-120){if(V2ON&&!van){if(x==6.75f&&z==-3.9f)return;float*q=pcI[nPcI++];q[0]=x;q[1]=y;q[2]=z;q[3]=yw;q[4]=c.x;q[5]=c.y;q[6]=c.z;int o=curRoom;curRoom=22;reg(K_CAR,{x,y+.9f,z});curRoom=o;return;}{int o=curRoom;curRoom=22;reg(K_CAR,{x,y+.9f,z});curRoom=o;}M b=tr(x,y,z)*ry(yw);put(6,van?VAN:CAR,b,c,6);put(6,van?VANG:CARG,b,{.012f,.014f,.016f},2);for(int k=0;k<4;k++){M w=van?b*tr((k&1)?.70f:-.93f,.36f,(k&2)?1.6f:-1.45f)*rz(-1.5708f):b*tr((k&1)?.64f:-.83f,.33f,(k&2)?1.28f:-1.28f)*rz(-1.5708f);float r=van?.70f:.64f;put(6,CYL,w*sc(r,.21f,r),{.02f,.02f,.022f},5);put(6,CYL,w*tr(0,(k&1)?.02f:-.005f,0)*sc(r*.66f,.20f,r*.66f),{.55f,.55f,.56f},1);}
  {auto d=[&](float x,float y,float z,float w,float h,float dd,V3 c,int m){put(6,SBOX,b*tr(x,y,z)*sc(w,h,dd),c,m);};float X=van?.955f:.845f,F=van?-2.42f:-2.06f,R=van?2.62f:2.06f;V3 bl={.02f,.02f,.022f};for(int k=-1;k<2;k+=2){d(k*(X+(van?.07f:-.035f)),van?1.32f:.93f,van?-1.75f:-.78f,.16f,.11f,.08f,c,6);d(k*(X+(van?.075f:-.03f)),van?1.32f:.93f,(van?-1.75f:-.78f)+.042f,.13f,.085f,.004f,{.6f,.65f,.7f},1);for(int q=0;q<2;q++){float z=van?(q?.55f:-.95f):(q?.62f:-.32f);d(k*(X+.008f),van?1.02f:.78f,z+.28f,.018f,.022f,.13f,q?c:c,1);d(k*(X-.002f),van?1.0f:.66f,z+.42f,.008f,van?1.1f:.44f,.008f,bl,0);}d(k*(X-.02f),.24f,.0f,.05f,.05f,van?2.3f:1.8f,bl,0);}
   for(int e=0;e<2;e++){float z=e?R:F;d(0,van?.62f:.47f,z,.52f,.115f,.012f,{.86f,.86f,.85f},2);d(-.235f,van?.62f:.47f,z+(e?.003f:-.003f),.045f,.108f,.012f,{.03f,.10f,.45f},2);for(int q=0;q<6;q++)d(-.16f+q*.075f,van?.62f:.47f,z+(e?.004f:-.004f),.034f,.062f,.012f,bl,0);}for(int q=0;q<4;q++)d(0,(van?.80f:.60f)+q*.045f,F+.012f,van?1.0f:.78f,.016f,.02f,q%2?CHR_:bl,1);}
  float L=van?-2.38f:-2.0f;for(int k=0;k<2;k++){put(6,SPH,b*tr(k?.6f:-.6f,van?.85f:.66f,L)*sc(.34f,.15f,.12f),{.75f,.77f,.8f},2);put(6,SPH,b*tr(k?.62f:-.62f,van?1.0f:.70f,van?2.58f:2.02f)*sc(.24f,.16f,.08f),{.35f,.01f,.01f},2);}}
static void outside(){V3 cc[7]={{.55f,.55f,.54f},{.05f,.08f,.16f},{.70f,.70f,.70f},{.36f,.04f,.035f},{.03f,.03f,.033f},{.25f,.26f,.28f},{.62f,.62f,.60f}};static const float cp[7][2]={{-12.15f,-3.9f},{-9.45f,-3.9f},{-4.05f,-3.9f},{6.75f,-3.9f},{9.45f,-13.1f},{-6.75f,-13.1f},{-1.35f,-13.1f}};for(int i=0;i<7;i++)carAt(cp[i][0],cp[i][1],i&1?3.14159f:0,cc[i],false);carAt(9.6f,5.35f,1.5708f,{.012f,.012f,.014f},true);carAt(-8,42.2f,1.5708f,{.62f,.62f,.60f},false,-120+SLP);carAt(-1.5f,42.2f,-1.5708f,{.05f,.08f,.16f},false,-120+SLP);carAt(9.5f,42.2f,1.5708f,{.25f,.26f,.28f},false,-120+SLP);
  for(int k=0;k<3;k++)for(int j=0;j<11;j++)put(6,LEAF,tr(6.4f+k*1.4f,-119.5f+SLP,39.35f)*ry(j*.571f)*rx(.95f-.03f*(j%3))*sc(.16f,.9f,1.05f),{.16f,.28f,.05f},4);for(int s=-1;s<2;s+=2){rod(6,{s*13.f,-120+SLP,43.7f},{s*13.f,-113.5f+SLP,43.7f},.12f,{.2f,.21f,.22f},0);rod(6,{s*13.f,-113.5f+SLP,43.7f},{s*13.f,-113.3f+SLP,45.6f},.09f,{.2f,.21f,.22f},0);put(6,SPH,tr(s*13.f,-113.42f+SLP,45.5f)*sc(.24f,.08f,.7f),{1.f,.8f,.5f},3);}
  // selvi çiti
  for(int i=0;i<30;i++){float x=-18.3f+i*1.27f;if(x>-6&&x<0)continue;float s=1.0f+.35f*hash2(i,31);for(int k=0;k<3;k++)put(6,PINE,tr(x,-119.9f+k*.75f*s,9.1f+.3f*(i&1))*ry(i*2+k)*sc((1.35f-.32f*k)*s,1.55f*s,(1.35f-.32f*k)*s),{.13f+.03f*k,.25f+.05f*k,.035f},7);}
  for(int k=0;k<4;k++){float x=k<2?-6.5f-k*1.5f:.5f+(k-2)*1.5f;for(int j=0;j<11;j++)put(6,LEAF,tr(x,-119.5f,7.4f)*ry(j*.571f)*rx(.95f-.03f*(j%3))*sc(.16f,.9f,1.05f),{.16f,.28f,.05f},4);}
  // kamera direği
  rod(6,{-6.0f,-120,7.3f},{-6.0f,-115.6f,7.3f},.12f,{.055f,.08f,.10f},0);rod(6,{-6.0f,-115.65f,7.3f},{-6.0f,-115.65f,5.9f},.10f,{.055f,.08f,.10f},0);put(6,SPH,tr(-6.0f,-115.85f,5.95f)*sc(.26f,.26f,.26f),{.8f,.8f,.8f},0);rod(6,{-5.8f,-115.8f,6.3f},{-5.7f,-115.9f,5.8f},.13f,{.8f,.8f,.8f},0);
  for(int s=-1;s<2;s+=2){rod(6,{s*13.f,-120,-.4f},{s*13.f,-113.5f,-.4f},.12f,{.2f,.21f,.22f},0);rod(6,{s*13.f,-113.5f,-.4f},{s*13.f,-113.3f,1.6f},.09f,{.2f,.21f,.22f},0);put(6,SPH,tr(s*13.f,-113.42f,1.5f)*sc(.24f,.08f,.7f),{1.f,.8f,.5f},3);}
  // verici kulesi
  {float cx=-34,cz=30;V3 g={.34f,.36f,.38f};auto P=[&](int k,float h){float w=2.4f*(1-h/38)+.35f;return V3{cx+((k==0||k==3)?-w:w),-118+h,cz+(k<2?-w:w)};};for(int s=0;s<9;s++){float a=s*3.5f,b=a+3.5f;for(int k=0;k<4;k++){rod(6,P(k,a),P(k,b),.16f,g,0);rod(6,P(k,a),P((k+1)&3,b),.08f,g,0);rod(6,P((k+1)&3,a),P(k,b),.08f,g,0);rod(6,P(k,b),P((k+1)&3,b),.09f,g,0);}}for(int k=0;k<5;k++)put(6,CYL,tr(cx+1.1f*jcos(k*1.3f),-93+k*1.1f,cz-1.0f+.3f*k)*sc(.35f,1.5f,.35f),{.7f,.7f,.7f},0);}
  // çevre ağaçları
  for(int i=0;i<52;i++){float a=hash2(i,41),b=hash2(i,42);float x=-46+92*a,z=i<20?-21-20*b:55+18*b;if(i>=34){x=(i&1?1:-1)*(28+20*a);z=-14+66*b;if(z>-1.5f&&z<8)z=9+b*20;}float gy=outH(z);float s=.8f+hash2(i,43)*.8f;if(V2ON){if(!(x<-24&&z<26&&z>7)&&nTr<60){float*q=trI[nTr++];q[0]=x;q[1]=z;q[2]=s;}continue;}put(6,CYL,tr(x,-120.1f+gy,z)*sc(.28f*s,1.8f*s,.28f*s),{.14f,.09f,.06f},0);for(int k=0;k<3;k++)put(6,SPH,tr(x+.7f*s*jcos(k*2.1f+i),-120+gy+(2.3f+.45f*k)*s,z+.7f*s*jsin(k*2.1f+i))*sc(2.5f*s,2.0f*s,2.5f*s),{.09f+.03f*a,.18f+.05f*b,.045f},4);}
  tea(6,{3.4f,-119.25f,-8.8f});}
static void terrain(){const int N=96;const float S=170,c=S/N;auto V=[&](int i,int j){float x=-S/2+i*c,z=-S/2+j*c;float e=.6f;V3 n=norm({terr(x-e,z)-terr(x+e,z),2*e,terr(x,z-e)-terr(x,z+e)});SV&v=sv[nsv++];v={{x,terr(x,z),z},{n.x,n.y,n.z},{0,0,-1,-1},{.15f,.2f,.06f,M_GRASS}};};
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){V(i,j);V(i,j+1);V(i+1,j);V(i+1,j);V(i,j+1);V(i+1,j+1);}}
static void nature(){const int F=7;for(int i=0;i<150;i++){float a=hash2(i,1)*6.283f,r=13.5f+hash2(i,2)*42;float x=jsin(a)*r,z=jcos(a)*r;if(z>6&&Abs(x-2.5f)<3.2f)continue;float s=.75f+hash2(i,3)*.8f,y=terr(x,z);put(F,CYL,tr(x,y-.2f,z)*sc(.34f*s,2.6f*s,.34f*s),{.16f,.10f,.065f},0);int L=r<32?5:3;for(int k=0;k<L;k++){float t=k/(float)L;put(F,PINE,tr(x,y+(1.1f+t*5.4f)*s,z)*ry(a*5+k*1.3f)*sc((3.5f-2.5f*t)*s,(6.2f/L+.9f)*s,(3.5f-2.5f*t)*s),{.035f+.02f*t,.10f+.05f*hash2(i,5),.035f},7);}}
  for(int i=0;i<850;i++){float a=hash2(i,11)*6.283f,r=2.5f+hash2(i,12)*15;float x=jsin(a)*r,z=jcos(a)*r;if(Abs(x)<2.2f&&Abs(z+1.2f)<1.7f)continue;if(Abs(x+3.6f)<1.7f&&Abs(z-1.4f)<1.3f)continue;if(z>5&&Abs(x-2.5f)<1.2f)continue;float s=.5f+hash2(i,13)*.7f;put(F,TUFT,tr(x,terr(x,z)-.02f,z)*ry(a*9)*sc(.45f*s,.30f*s,.45f*s),i%17==0?V3{.65f,.55f,.12f}:V3{.13f+.09f*hash2(i,14),.21f,.045f},4);}
  for(int i=0;i<40;i++){float a=hash2(i,21)*6.283f,r=9+hash2(i,22)*22;float x=jsin(a)*r,z=jcos(a)*r,s=.25f+hash2(i,23)*.9f;put(F,SPH,tr(x,terr(x,z)+.05f,z)*ry(a)*rz(.4f)*sc(1.3f*s,.7f*s,s),{.30f,.29f,.27f},5);}
  // ateş yeri
  for(int i=0;i<10;i++){float a=i*.6283f;put(F,SPH,tr(1.2f+.5f*jcos(a),-139.93f,1.7f+.5f*jsin(a))*ry(a)*sc(.26f,.2f,.2f),{.24f,.23f,.22f},5);}
  for(int i=0;i<5;i++)put(F,CYL,tr(1.2f,-139.9f,1.7f)*ry(i*1.257f)*rx(1.25f)*tr(0,-.32f,0)*sc(.09f,.62f,.09f),{.10f,.06f,.04f},5);
  put(F,VAN,tr(5.6f,-140,7.4f)*ry(-.5f),{.012f,.012f,.014f},6);put(F,VANG,tr(5.6f,-140,7.4f)*ry(-.5f),{.015f,.018f,.02f},2);for(int k=0;k<4;k++)put(F,CYL,tr(5.6f,-140,7.4f)*ry(-.5f)*tr((k&1)?.70f:-.93f,.36f,(k&2)?1.6f:-1.45f)*rz(-1.5708f)*sc(.72f,.23f,.72f),{.02f,.02f,.022f},5);
  {V3 s={3.75f,-139.25f,2.55f};V3 br={.72f,.45f,.16f};put(F,CYL,tr(s)*sc(.24f,.04f,.24f),br,1);put(F,CYL,tr(s+V3{0,.04f,0})*sc(.10f,.10f,.10f),br,1);put(F,SPH,tr(s+V3{0,.32f,0})*sc(.30f,.42f,.30f),br,1);put(F,CYL,tr(s+V3{0,.50f,0})*sc(.16f,.05f,.16f),br,1);put(F,SPH,tr(s+V3{0,.63f,0})*sc(.19f,.16f,.19f),{.8f,.78f,.74f},2);put(F,CYL,tr(s+V3{0,.24f,-.13f})*rx(-1.5708f)*sc(.025f,.09f,.025f),br,1);for(int i=0;i<6;i++)tea(F,{2.75f+(i%3)*.15f,-139.25f,2.45f+(i/3)*.18f});}}
static void moreProps(){
  // 1. kat mutfak
  {float y=-60;V3 al={.55f,.56f,.58f};for(int i=0;i<3;i++){float z=2.15f+i*.57f;put(3,CYL,tr(6.66f,y+.93f,z)*sc(.40f-.05f*i,.30f-.05f*i,.40f-.05f*i),al,1);put(3,CYL,tr(6.66f,y+1.23f-.05f*i,z)*sc(.41f-.05f*i,.02f,.41f-.05f*i),al,1);put(3,SPH,tr(6.66f,y+1.27f-.05f*i,z)*sc(.05f,.05f,.05f),BLACK,0);}
   for(int i=0;i<7;i++)put(3,SPH,tr(2.6f+(i%4)*.11f,y+.95f+(i>3?.07f:0),2.75f+(i%3)*.10f)*sc(.11f,.10f,.11f),i%3==0?V3{.55f,.06f,.04f}:i%3==1?V3{.16f,.30f,.06f}:V3{.62f,.42f,.08f},0);
   put(3,CYL,tr(3.7f,y+.90f,2.95f)*sc(.42f,.12f,.42f),al,1);for(int i=0;i<4;i++)put(3,CYL,tr(4.15f,y+.90f+i*.02f,2.8f)*sc(.26f,.015f,.26f),{.72f,.72f,.70f},2);for(int i=0;i<8;i++){float x=.8f+(i%4)*1.2f,z=i<4?6.45f:6.95f;put(3,CYL,tr(x,y+.765f,z)*sc(.25f,.015f,.25f),{.74f,.73f,.70f},2);put(3,CYL,tr(x+.2f,y+.765f,z)*sc(.07f,.11f,.07f),{.5f,.55f,.56f},2);}
   put(3,CYL,tr(2.6f,y+.765f,6.7f)*sc(.30f,.10f,.30f),{.45f,.30f,.16f},5);plant(3,-6.5f,.8f,1.1f,8);}
  {float y=-40;tea(2,{14.2f,y+1.06f,8.0f});rod(2,{15.55f,y+.3f,4.75f},{15.5f,y+2.35f,4.75f},.09f,{.10f,.07f,.04f},0);for(int i=0;i<230;i++){float a=hash2(i,51)*6.283f,r=Sqrt(hash2(i,52))*.72f,h=1.0f+1.25f*hash2(i,53);float x=Min(15.84f,15.45f+r*.55f*jcos(a)),z=4.75f+r*jsin(a);put(2,LEAF,tr(x,y+2.62f-.45f*r-.1f*hash2(i,54),z)*ry(a+hash2(i,55)*2)*rx(-1.5f+.10f*hash2(i,56))*sc(.055f,.06f,h),{.03f,.30f+.15f*hash2(i,57),.05f},9);}
   rod(2,{15.5f,y+.3f,10.3f},{15.55f,y+1.4f,10.3f},.06f,{.10f,.05f,.03f},0);put(2,CYL,tr(15.5f,y+.3f,10.3f)*sc(.34f,.3f,.34f),BLACK,0);for(int i=0;i<150;i++){float a=hash2(i,61)*6.283f,b=hash2(i,62)*2-1,r=.55f*(.5f+.5f*hash2(i,63)),q=Sqrt(1-b*b);put(2,LEAF,tr(Min(15.84f,15.5f+.6f*r*q*jcos(a)),y+1.55f+r*1.25f*b,10.3f+r*q*jsin(a))*ry(a)*rx(.6f*b-.3f)*sc(.06f,.12f,.24f),{.42f+.15f*hash2(i,64),.045f+.05f*hash2(i,65),.02f},9);}
   put(2,PINE,tr(13.6f,y+2.42f,7.5f)*rz(.25f)*sc(1.5f,.42f,1.5f),{.02f,.02f,.022f},4);rod(2,{13.6f,y+2.7f,7.5f},{13.7f,y+3,7.5f},.04f,BLACK,0);
   auto cam=[&](float x,float z,float yw){M b=tr(x,y,z)*ry(yw);for(int i=0;i<3;i++)put(2,CYL,b*ry(i*2.094f)*tr(0,1.25f,0)*rx(2.80f)*sc(.03f,1.32f,.03f),BLACK,0);put(2,CYL,b*tr(0,1.2f,0)*sc(.07f,.16f,.07f),BLACK,0);put(2,SPH,b*tr(0,1.46f,.06f)*sc(.17f,.17f,.34f),{.025f,.025f,.028f},0);put(2,CYL,b*tr(0,1.46f,-.08f)*rx(-1.5708f)*sc(.11f,.22f,.11f),{.04f,.04f,.045f},2);put(2,CYL,b*tr(.14f,1.56f,.1f)*sc(.02f,.02f,.1f),NEON,3);};cam(12.2f,6.0f,1.35f);cam(12.2f,9.1f,1.8f);cam(6.0f,14.2f,1.2f);
   plant(2,-6.5f,.7f,1.2f,33);plant(2,6.6f,8.5f,1.1f,34);plant(2,17.0f,.6f,1.f,35);plant(0,2.75f,16.3f,1.7f,36);plant(0,20.4f,16.3f,1.5f,37);plant(0,20.4f,7.3f,1.1f,38);plant(0,13.4f,.7f,1.1f,39);plant(0,20.3f,.7f,1.0f,40);plant(1,20.5f,.7f,1.2f,43);plant(1,11.2f,8.5f,1.1f,44);plant(1,15.2f,8.5f,1.1f,45);plant(1,-2.6f,14.9f,1.1f,46);plant(2,-6.4f,14.4f,1.2f,47);plant(2,14.6f,14.4f,1.2f,48);plant(3,20.5f,.7f,1.2f,49);plant(3,7.8f,.7f,1.1f,50);plant(4,20.5f,7.3f,1.1f,54);plant(5,20.5f,.5f,1.3f,55);
   tea(0,{4.15f,.64f,15.5f});tea(0,{6.65f,.64f,15.5f});tea(0,{10.2f,.64f,15.5f});for(int i=0;i<4;i++)tea(1,{12.75f+(i&1)*.3f,F3+.74f,2.45f+(i>>1)*.3f});for(int i=0;i<3;i++){tea(1,{9.35f+i*.25f,F3+.40f,2.95f});tea(1,{16.35f+i*.25f,F3+.40f,2.95f});}
   for(int a=0;a<2;a++)for(int b=0;b<2;b++)for(int k=0;k<10;k++){float x=10.9f+a*5.8f-1.8f+(k%5)*.9f,z=2.7f+b*3.5f+(k<5?-.25f:.25f);put(3,CYL,tr(x,-59.235f,z)*sc(.23f,.015f,.23f),{.74f,.73f,.70f},2);put(3,CYL,tr(x+.18f,-59.235f,z)*sc(.065f,.10f,.065f),{.5f,.55f,.56f},2);}
   {V3 k={.05f,.052f,.056f};for(int i=0;i<2;i++)put(3,CYL,tr(20.2f+i*.35f,-59.05f,8.4f)*sc(.20f,.42f,.20f),{.66f,.67f,.69f},1);(void)k;}
   for(int i=0;i<4;i++){float z=2.2f+(i&1)*1.4f,x=i<2?18.3f:18.95f;put(0,CYL,tr(x,.765f,z)*sc(.12f,.02f,.12f),BLACK,0);put(0,CYL,tr(x,.78f,z)*sc(.02f,.24f,.02f),BLACK,0);put(0,CYL,tr(x,1.0f,z)*sc(.06f,.15f,.06f),{.04f,.04f,.045f},0);}
   {M b=tr(16.5f,0,1.2f);for(int i=0;i<3;i++)put(0,CYL,b*ry(i*2.094f)*tr(0,1.25f,0)*rx(2.80f)*sc(.03f,1.32f,.03f),BLACK,0);put(0,SPH,b*tr(0,1.46f,0)*sc(.17f,.17f,.34f),{.025f,.025f,.028f},0);}}
  {plant(4,-6.6f,5.6f,.0f+.9f,41);plant(4,6.5f,7.3f,1.1f,42);tea(4,{3.2f,-79.25f,.75f});}
  {float y=-100;for(int i=0;i<4;i++)for(int k=0;k<5;k++){float x=-5.6f+i*1.75f-.5f+k*.25f;for(int j=0;j<5;j++)put(5,LEAF,tr(x,y+.45f,.35f)*ry(j*1.257f+k)*rx(.75f)*sc(.12f,.4f,.42f),{.07f,.20f+.04f*(k&1),.05f},4);if((i+k)%2)put(5,SPH,tr(x,y+.75f,.33f)*sc(.09f,.08f,.09f),i%2?V3{.6f,.08f,.07f}:V3{.65f,.45f,.1f},5);}
   for(int k=0;k<26;k++){float t=k/25.f;put(5,SPH,tr(1.2f+4.4f*t,y+2.42f-.35f*4*t*(1-t),1.6f)*sc(.06f,.07f,.06f),{1,.75f,.4f},3);put(5,SPH,tr(1.2f+4.4f*t,y+2.42f-.35f*4*t*(1-t),5.2f)*sc(.06f,.07f,.06f),{1,.75f,.4f},3);}
   plant(5,6.6f,.5f,1.3f,51);plant(5,6.6f,8.4f,1.3f,52);plant(5,-6.6f,8.7f+.0f,1.1f,53);for(int i=0;i<4;i++)tea(5,{3.05f+i*.24f,y+.40f,3.3f+(i&1)*.2f});tea(5,{-3.2f,y+.75f,2.5f});}
  outside();nature();}
static float gT=0;static float tod=450;
#include "detail.h"
// ---- kişiler ----
enum Pose{STAND,SIT,TYPE,WALK,FLOOR,NAMAZ,SELFIE,HELD,FLY,EAT};static float namT=0;static V3 leanOf(int i);static bool cbHit(float x,float z,float r,float y);static bool playChoose(int);static void playReset();static bool drv=false;
struct Person{const char*name;int fl;V3 p;float yaw;int pose;float h;V3 skin,shirt,pants,hair;float beard;int cap,vest;float vestc;float ph,walk,look;bool on;V3 path[8];int np,ip;int endPose;float endYaw;float seat;float B[56*3];int greet;};
const int MAXP=230;static Person ppl[MAXP];static char nameBuf[MAXP][32];static int nP=0;
static const char*NAMES[]={"Yusuf Karaca","Emir Taşkın","Halil Sönmez","Bera Aydın","Mert Özgül","İsa Korkut","Talha Demirel","Furkan Yalçın","Hamza Uysal","Enes Bozdağ","Kerem Altun","Salih Ergin","Ömer Tuna","Yasin Kaplan","Bilal Çetin","Harun Şimşek"};
static float rf(){return jrnd();}
static int add(int fl,float x,float z,float yaw,int pose,float seat=.46f){Person&q=ppl[nP];q=Person{};q.name=NAMES[nP%16];if(nP>=16){static const char*A[]={"Ahmet","Burak","Cihan","Davut","Ensar","Fatih","Gökhan","Hüseyin","İlyas","Kadir","Levent","Muhammed"},*S[]={"Akın","Bilgin","Coşkun","Duman","Erdem","Güneş","Işık"};int n=0;for(const char*c=A[nP*5%12];*c;)nameBuf[nP][n++]=*c++;nameBuf[nP][n++]=' ';for(const char*c=S[nP*3%7];*c;)nameBuf[nP][n++]=*c++;nameBuf[nP][n]=0;q.name=nameBuf[nP];}q.fl=fl;q.p={x,FYof(fl),z};q.yaw=yaw;q.pose=pose;q.seat=seat;q.on=true;q.h=.96f+.08f*rf();
  static const V3 sk[4]={{.62f,.39f,.27f},{.54f,.32f,.21f},{.68f,.45f,.33f},{.47f,.27f,.17f}},sh[8]={{.025f,.026f,.03f},{.05f,.07f,.12f},{.17f,.18f,.19f},{.60f,.57f,.52f},{.035f,.037f,.042f},{.42f,.35f,.27f},{.16f,.22f,.36f},{.03f,.03f,.034f}},pa[4]={{.045f,.075f,.15f},{.26f,.23f,.18f},{.025f,.026f,.03f},{.09f,.13f,.21f}},ha[3]={{.022f,.014f,.010f},{.06f,.034f,.018f},{.012f,.011f,.011f}};
  q.skin=sk[nP*7%4];q.shirt=sh[nP*3%8];q.pants=pa[nP*5%4];q.hair=ha[nP%3];{static const float bd[7]={0,.45f,.9f,0,.3f,.95f,.15f};q.beard=bd[nP*4%7];}q.cap=(nP*5%3!=1?1:0)+(nP*7%5==2?2:0);q.vest=nP%5==1?1:nP%5==3?2:0;q.vestc=(nP*3%5)*.22f;q.ph=rf()*9;return nP++;}
static void pose(Person&q){float t=gT+q.ph;V3 r[13]={};float br=jsin(t*1.5f)*.012f;V3 root={0,0,0};int ps=q.pose;
  r[HEA].x=jsin(t*.43f)*.04f;r[HEA].y=q.look+jsin(t*.31f)*.10f;r[CHE].x=br;float in=.10f;
  if(ps==STAND){r[UL].z=in*.75f;r[UR].z=-in*.75f;r[FL_].x=.22f;r[FR_].x=.22f;r[UL].x=-.04f+br;r[UR].x=-.04f+br;r[TL].z=-.03f;r[TR_].z=.03f;r[PEL].y=jsin(t*.3f)*.04f;}
  if(ps==SIT||ps==TYPE){root.y=q.seat+.085f-.95f*1.f;r[TL].x=r[TR_].x=1.48f;r[SL].x=r[SR].x=-1.46f;r[TL].z=-.07f;r[TR_].z=.07f;r[PEL].x=-.0f;
    if(ps==TYPE){r[CHE].x=-.10f+br;float k=jsin(t*9)*.02f,l=jsin(t*7.3f+1)*.02f;r[UL].x=r[UR].x=.62f;r[UL].z=.16f;r[UR].z=-.16f;r[FL_].x=.86f+k;r[FR_].x=.86f+l;r[FL_].z=.22f;r[FR_].z=-.22f;r[HEA].x-=.02f;}
    else{r[CHE].x=.05f+br;r[UL].x=r[UR].x=.38f;r[UL].z=.10f;r[UR].z=-.10f;r[FL_].x=.80f;r[FR_].x=.80f;r[FL_].z=.28f;r[FR_].z=-.28f;}}
  if(ps==FLOOR){root.y=.125f-.95f;for(int k=0;k<2;k++){float g=k?1:-1;r[TL+k].x=1.40f;r[TL+k].y=g*.78f;r[SL+k].z=-g*2.15f;r[SL+k].x=-.12f;r[UL+k].x=.42f;r[UL+k].z=-g*.12f;r[FL_+k].x=.70f;r[FL_+k].z=-g*.30f;}r[CHE].x=-.06f+br;r[PEL].x=.03f;}
  if(ps==NAMAZ){ // kıyam, rükû, secde, oturuş, selam
    static const float K[4][10]={{.95f,0,0,-.30f,0,0,.22f,1.30f,1.05f,0},{.93f,-1.32f,-.16f,.30f,1.32f,0,1.28f,.10f,0,-.05f},{.47f,-1.62f,-.42f,-.05f,1.70f,-1.60f,1.55f,1.35f,.10f,-.28f},{.29f,-.02f,-.06f,-.28f,1.50f,-2.95f,.52f,.62f,.30f,.0f}};
    static const float T[11]={0,.95f,1.3f,1.85f,2.15f,2.4f,2.85f,3.5f,3.85f,4.2f,9};static const int S[11]={0,0,1,1,0,0,2,2,3,3,3};float x=5-namT+q.ph*.012f;int k=0;while(k<9&&x>T[k+1])k++;float u=Clamp((x-T[k])/(T[k+1]-T[k]),0,1);u=u*u*(3-2*u);float v[10];for(int i=0;i<10;i++)v[i]=Mix(K[S[k]][i],K[S[k+1]][i],u);
    root.y=v[0]-.95f;root.z=v[9];r[PEL].x=v[1];r[CHE].x=v[2];r[HEA].x=v[3];r[HEA].y=0;for(int i=0;i<2;i++){float g=i?-1:1;r[TL+i].x=v[4];r[SL+i].x=v[5];r[UL+i].x=v[6];r[UL+i].z=g*.15f;r[FL_+i].x=v[7];r[FL_+i].y=g*v[8];}if(x>4.15f)r[HEA].y=(x<4.6f?1:-1)*.95f*Min(1,(x<4.6f?(x-4.15f):(x-4.6f))*5);}
  if(ps==SELFIE){r[UR].x=1.25f;r[UR].z=-.10f;r[FR_].x=.35f;r[UL].z=.08f;r[FL_].x=.2f;r[HEA].x=.06f;r[HEA].z=-.09f;r[HEA].y=-.10f;}
  if(ps==WALK){float a=q.walk*6.28f,s=jsin(a);r[TL].x=s*.50f;r[TR_].x=-s*.50f;r[SL].x=-Max(0,jsin(a+1.9f)*-1)*.95f-.08f;r[SR].x=-Max(0,jsin(a+1.9f))*.95f-.08f;r[UL].x=-s*.38f;r[UR].x=s*.38f;r[FL_].x=.32f;r[FR_].x=.32f;r[UL].z=.06f;r[UR].z=-.06f;r[CHE].y=s*.07f;r[PEL].y=-s*.05f;r[CHE].x=-.05f;root.y=-.022f+Abs(jcos(a))*.022f;}
  if(ps==HELD||ps==FLY){float w=ps==FLY?15:10;r[TL].x=.45f+.55f*jsin(t*w);r[TR_].x=.45f-.55f*jsin(t*w);r[SL].x=-.6f-.4f*jsin(t*w+1);r[SR].x=-.6f+.4f*jsin(t*w+1);r[UL].z=1.15f+.45f*jsin(t*w*.9f);r[UR].z=-1.15f+.45f*jsin(t*w*.9f+1.3f);r[UL].x=.35f*jsin(t*7);r[UR].x=.35f*jsin(t*7+2);r[FL_].x=.5f;r[FR_].x=.5f;r[HEA].z=.16f*jsin(t*6);r[HEA].x=.10f;r[CHE].z=.06f*jsin(t*5);}
  if(ps==EAT){root.y=(q.seat+.085f)/q.h-.95f;r[TL].x=r[TR_].x=1.48f;r[SL].x=r[SR].x=-1.46f;r[TL].z=-.07f;r[TR_].z=.07f;float u=t*.23f;u-=(int)u;float k=u<.3f?0:u<.5f?(u-.3f)*5:u<.7f?1:u<.85f?1-(u-.7f)/.15f:0;k=k*k*(3-2*k);r[CHE].x=-.12f+.05f*k;r[UR].x=.50f+.42f*k;r[UR].z=-.12f;r[FR_].x=.95f+1.10f*k;r[FR_].z=-.25f-.25f*k;r[UL].x=.50f;r[UL].z=.12f;r[FL_].x=.95f;r[FL_].z=.25f;r[HEA].x=-.12f+.10f*k;}
  M g[13];M base=tr(q.p)*ry(q.yaw)*sc(q.h,q.h,q.h);
#ifdef V2
  {int i=(int)(&q-ppl);if(i>=0&&i<MAXP){V3 l=leanOf(i);if(l.x||l.z)base=tr(q.p)*rz(-l.x)*rx(l.z)*ry(q.yaw)*sc(q.h,q.h,q.h);}}
#endif
  if(ps==SIT||ps==TYPE)root.y=(q.seat+.085f)/q.h-.95f;
  for(int i=0;i<13;i++){M l=(PAR[i]<0?tr(J[i]+root):tr(J[i]-J[PAR[i]]))*rz(r[i].z)*ry(r[i].y)*rx(r[i].x);
#ifdef V2
    if(i==FL_||i==FR_)l=l*ry((i==FL_?1:-1)*(ps==TYPE?.95f:ps==STAND||ps==WALK?0.f:.35f));
#endif
    g[i]=PAR[i]<0?base*l:g[PAR[i]]*l;M s=g[i]*tr(J[i]*-1);for(int k=0;k<12;k++)q.B[i*12+k]=s.m[k];}}
static void go(Person&q,const V3*p,int n,int endPose,float endYaw){q.np=n;q.ip=0;for(int i=0;i<n;i++)q.path[i]=p[i];q.pose=WALK;q.endPose=endPose;q.endYaw=endYaw;}
static float adiff(float a,float b){float d=a-b;while(d>3.14159f)d-=6.28318f;while(d<-3.14159f)d+=6.28318f;return d;}
// ---- oyuncu ve durum ----
static const V3 OFF0={1.4f,-60,14.925f},OFF1={-10,-120+SLP+20,28.975f}; // iç -> dış konum farkı (1. kat ön kapı, 3. kat arka kapı)
static V3 pl={1.7f,0,4.6f};static int pf=0;static float yaw=.75f,pitch=-.07f,mvx,mvy,bob,stepAcc,vx,vz;static int camMode=0;static float camT=0;
static float W=1280,Ht=800;
static int phase=-1,pages=0,guest=0,ceza=0;static float pT=0,wT=0;static int leader,recep,lonely,seatIka,server,smLead,talking=-1,dlg=0;static bool camSeen=false,comforted=false,tabOpen=false,leaderBusy=false;
static double subs=5500000;static float st[4]={.68f,.62f,.55f,.71f};static int near=-1,sitI=-1,tvF=1,cupT=0;static float eyeH=1.62f,vis=0;static bool lampOn[NF]={true,true,true,true,true,true,true,true},waterOn=false;static float waterT=0;static V3 waterP;static const int CF[8]={0,2,1,4,3,5,6,6};
static float eleT=0;
static int srvStage=0;static float srvT=0;static bool trayCup=true;
static bool hitB(float x,float z,float r){float fy=pl.y;
#ifdef V2
  if(pf==6&&cbHit(x,z,r,fy))return true;
#endif
  for(int i=0;i<nBox;i++){Box&b=boxes[i];if(!b.solid||rooms[b.room].floor!=pf)continue;if(b.a.y-fy>1.5f||b.b.y-fy<.22f)continue;if(x+r>b.a.x&&x-r<b.b.x&&z+r>b.a.z&&z-r<b.b.z)return true;}
  for(int i=0;i<nHg;i++){Hinge&h=hg[i];if(!h.block||h.t>.35f)continue;V3 o=h.h;if(h.fl!=pf){if(pf!=6||h.kind!=K_DOOR||(h.mat!=20))continue;o=o+(h.fl==3?OFF0:OFF1);}V3 d={jcos(h.yaw)*h.w,0,jsin(h.yaw)*h.w};float px=x-o.x,pz=z-o.z;float t=Clamp((px*d.x+pz*d.z)/(h.w*h.w),0,1);px-=d.x*t;pz-=d.z*t;if(px*px+pz*pz<(r+.02f)*(r+.02f))return true;}return false;}
static void stats();
static void bump(int i,float d){st[i]=Clamp(st[i]+d,0,1);stats();}
enum{G_ANA,G_IKA,G_SM,G_IL,G_IC,G_KA};
static float dOpen=0,rideT=-1;static int rideTo=0,rideFrom=0;static const int BTN[6]={3,4,1,2,0,5};
static int floorNo(int fl){for(int i=0;i<6;i++)if(BTN[i]==fl)return i+1;return 0;}
static V3 btnPos(int i){return{-8.47f,1.33f+(i/2)*.165f,7.3f+((i&1)?-.085f:.085f)};}
static bool inCab(){return pf<6&&pl.x<-7.0f;}
static float ndx=0,ndy=0;static bool wantTap=false,tapWorld=false;
static float doorEase(float t){return t*t*(3-2*t);}
#include "life.h"
static void stats(){uiStat(1,st[0]);uiStat(2,st[1]);uiStat(3,para);uiStat(4,st[3]);uiStat(0,subs);}
static void story(){ // sahne kurulumu
  nP=0;recep=add(1,-2.4f,8.25f,0,STAND);
  seatIka=add(1,-3.0f,1.42f,3.14159f,SIT,.43f);
  add(1,-4.15f,4.32f,0,SIT,.43f);add(1,-3.5f,4.32f,0,SIT,.43f);add(1,-4.15f,1.42f,3.14159f,SIT,.43f); // 3 misafir
  lonely=add(1,6.22f,1.9f,-1.5708f,SIT,.45f);ppl[lonely].look=-.5f;ppl[lonely].beard=0;ppl[lonely].vest=0;ppl[lonely].cap=1;ppl[lonely].shirt={.28f,.30f,.33f};
  leader=add(1,-.3f,4.6f,-1.2f,STAND);ppl[leader].vest=1;ppl[leader].cap=0;ppl[leader].vestc=.3f;ppl[leader].shirt={.66f,.67f,.68f};
  server=add(1,4.6f,7.98f,0,STAND);ppl[server].shirt={.035f,.037f,.042f};ppl[server].vest=2;ppl[server].cap=1;
  smLead=add(0,-1.9f,2.10f,3.14159f,TYPE,.50f);add(0,-3.5f,2.10f,3.14159f,TYPE,.50f);add(0,-3.5f,4.32f,0,TYPE,.50f);populate();
  static const char*gn[]={"Ana Grup","İKA Ekibi","Sosyal Medya","İletişim","İçeri Ekibi","Kampüs Grubu"};static const int gc[]={7,4,5,4,8,5};for(int i=0;i<6;i++)uiGroup(i,gn[i],gc[i]);
  uiMsg(G_IC,"Harun Şimşek","Yatsıdan sonra 2. katın çarşafları değişecek abi.",0);uiMsg(G_IL,"Ömer Tuna","Bugün 34 arama yapıldı, 6 yeni düzenli destekçi var.",0);uiMsg(G_KA,"Bilal Çetin","Üniversitedeki stant izni çıktı elhamdülillah.",0);uiMsg(G_SM,ppl[smLead].name,"Yeni video kurguda, akşama hazır olur inşallah.",0);uiMsg(G_IKA,ppl[recep].name,"3. kat açık, çay demlendi.",0);
  stats();}
static void talkTo(int i){talking=i;dlg=0;Person&q=ppl[i];
  if(lifeTalk(i))return;if(i==leader&&phase==4){uiSay(q.name,"Selamün aleyküm abi, beni çağırmışsın. Buyur?");uiChoice(0,"Köşedeki genç malumatta yoktu, neden?");uiChoice(1,"Üç kişi yazdın, kamerada dört kişi gördüm.");uiEnd();}
  else if(i==lonely&&!comforted&&day==1){uiSay(q.name,"Selamün aleyküm abi... Ben videolardan gördüm geldim. Kimseyi tanımıyorum, rahatsız etmek istemedim.");uiChoice(0,"Hoş geldin kardeşim. Bir çay içelim, derdini dinleyeyim.");uiChoice(1,"Seni ekibimizle tanıştırayım, yalnız kalma.");uiEnd();}
  else if(i==lonely){uiSay(q.name,"Allah razı olsun abi, iyi ki gelmişim.");uiChoice(9,"Eyvallah kardeşim");uiEnd();}
  else if(i==smLead){uiSay(q.name,phase>=6?"Abi mesajımı gördün mü? Kerem hakkında Ana Grup'a yazdım.":"Kapak hazır abi. Asosyal üç kısa video çıkardı, akşam yayına giriyoruz inşallah.");uiChoice(9,"Allah kolaylık versin");uiEnd();}
  else if(i==server){uiSay(q.name,"Çay taze abi, misafirlere yetiştiriyorum.");uiChoice(9,"Eline sağlık");uiEnd();}
  else{static const char*l[]={"Aleyküm selam abi, buyur.","Hoş geldin abi, seni görmek güzel.","Her şey yolunda elhamdülillah abi."};uiSay(q.name,l[i%3]);uiChoice(9,"Kolay gelsin");uiEnd();}}
static void sendLeaderBack(){Person&q=ppl[leader];V3 p[]={{1.2f,0,5.2f},{1.2f,0,7.2f},{-6.3f,0,7.3f}};go(q,p,3,STAND,-1.57f);leaderBusy=true;}
EX void choose(int c){
#ifdef V2
  if(playChoose(c))return;
#endif
  if(lifeChoose(c)||talking<0)return;int i=talking;Person&q=ppl[i];
  if(c>=30){talking=-1;uiSay("","");if(c==30){bump(0,.01f);}if(c>=100&&c<200){if(vS==3&&i==vI){talking=i;visAns(c);}return;}if(c>=70&&c<70+PN(P_ANS)){bool f=q.greet!=day;q.greet=day;if(f)bump(0,.004f);talking=i;uiSay(q.name,P_END[pick(12,PN(P_END))]);uiChoice(9,"Selametle");uiEnd();return;}if(c==31&&parkI==i){fromPark(true);uiTag(q.name,"Affedildi");bump(0,.025f);bump(1,-.02f);uiToast("Yüzü güldü, yukarı çıktı");}if(c==32&&!q.greet){q.greet=day;bump(0,.004f);}return;}
  if(c==9){talking=-1;uiSay("","");return;}
  if(i==leader&&phase==4){
    if(dlg==0){dlg=1;uiSay(q.name,"Haklısın abi, gözden kaçırmışız. Kalabalık ona bakınca yalnız geleni fark etmedik. Nasıl yapalım?");uiChoice(0,"Bundan sonra her gelen yazılsın, yalnız gelene ilk siz gidin.");uiChoice(1,"Gruptan herkese uyarı yazacağım.");uiChoice(2,"Bu görevi bir süre başkasına vereceğim.");uiEnd();return;}
    if(dlg==1){dlg=2;if(c==0){bump(0,.06f);bump(1,.05f);uiSay(q.name,"Baş üstüne abi. Hemen iniyorum, yanına ben oturacağım.");}
      if(c==1){bump(0,-.06f);bump(1,.07f);uiMsg(G_IKA,"Ofis 1","Arkadaşlar, gelen her misafir malumata yazılacak. Yalnız oturan kimse kalmasın.",1);uiMsg(G_IKA,q.name,"Tamam abi.",0);uiSay(q.name,"Tamam abi... Keşke önce bana söyleseydin, ama haklısın.");}
      if(c==2){bump(0,-.10f);bump(1,.03f);uiMsg(G_IKA,"Ofis 1","İKA sorumluluğuna bir süre Yusuf bakacak.",1);uiMsg(G_IKA,NAMES[0],"Allah mahcup etmesin abi.",0);uiSay(q.name,"Sen nasıl uygun görürsen abi. Yusuf'a devrederim.");}
      uiChoice(8,"Allah razı olsun, selametle");uiEnd();return;}
    talking=-1;uiSay("","");phase=5;pT=0;sendLeaderBack();uiTask(2,1);uiObj("Sorumlu 3. kata iniyor, kameradan takip edebilirsin");return;}
  if(i==lonely&&!comforted&&day==1){if(dlg==0){dlg=1;uiSay(q.name,c==0?"Uzun zamandır içim daralıyor abi. Burada oturmak bile iyi geldi. Yine gelebilir miyim?":"Olur abi, sevinirim. Tek başıma çekinmiştim.");uiChoice(0,"Kapımız her zaman açık. Cumartesi sohbetine de bekleriz.");uiEnd();return;}
    comforted=true;bump(0,.05f);bump(3,.02f);talking=-1;uiSay("","");uiToast("Muhabbet arttı");return;}
  talking=-1;uiSay("","");}
// Sabah okuması: 20 sayfa bitmeden işlere geçilmez
EX void readPage(){if(phase!=-1)return;pages++;uiRead(pages,20);if(pages>=20){bump(0,.02f);bump(1,.02f);uiToast("Okuma bitti, Allah kabul etsin. İşlere geçebilirsin.");afterRead();}}
static void askGuest(){static const char*t[3]={"hizmet planını konuşuyorduk, konuyu dönüp dolaşıp sağ elle yemek yemeye getirdi. Sanki bütün mesele oymuş gibi yarım saat bırakmadı.","stüdyoyu görünce hayran kaldı, 'abi efsanesiniz' deyip durdu. Ne anlattıysak başka yere çekti, alakasız şeyler söyledi.","Risale okumak istiyor. Ders videolarının hepsini dinlemiş, not bile tutmuş. Sorduğu sorular yerindeydi."};
  static char b[400];int n=0;auto a=[&](const char*q){while(*q&&n<398)b[n++]=*q++;b[n]=0;};a(guest==0?"Abi misafirleri listeye yazıyoruz. ":"Sıradaki: ");a(ppl[2+guest].name);a(": ");a(t[guest]);a(" Nasıl yazalım?");
  uiMsg(G_IKA,ppl[seatIka].name,b,0);for(int i=0;i<3;i++)uiReply(G_IKA,i,TAGS[i]);snd(0,.7f,0);uiObj("İKA Ekibi: misafiri nasıl yazacaklarını söyle");}
EX void reply(int g,int c){if(lifeReply(g,c))return;
  if(g==G_IKA&&phase==71){uiReplyClear(g);uiMsg(g,"Ofis 1",TAGS[c],1);uiTag(ppl[2+guest].name,TAGS[c]);
    static const char*ok[3]={"Aynen abi, çok mübarek. Büyük meseleyi yavaş yavaş anlatırız.","Lütfü bu ya. Tamam abi, çayını içirir uğurlarız.","Ben de öyle düşündüm abi. Derslere yazıyorum, yanına birini veriyorum."};
    if(c==guest){bump(1,.02f);uiMsg(g,ppl[seatIka].name,ok[c],0);}else{bump(1,-.01f);uiMsg(g,ppl[seatIka].name,"Emin misin abi? Bana öyle gelmedi ama sen bilirsin, yazıyorum.",0);}
    phase=72;pT=0;return;}
  if(g==G_ANA&&phase==74){uiReplyClear(g);static const char*r[]={"Otopark cezası. Ödevini bitirmeden Hayalhanem'e girmeyecek.","Bir gün daha süre verin. Yapmazsa otopark.","Bana gelsin, önce bir konuşalım."};uiMsg(g,"Ofis 1",r[c],1);ceza=c;
    if(c==0){toPark(9);parkT=20;uiTag(ppl[9].name,"Otoparkta");bump(1,.03f);bump(0,-.02f);uiMsg(g,ppl[smLead].name,"Tamam abi, defterini alıp karşıdaki otoparka gitti.",0);}
    if(c==1){uiTag(ppl[9].name,"Son şans");bump(0,.02f);bump(1,-.02f);uiMsg(g,ppl[smLead].name,"Tamam abi, yarına kadar vakti var dedim.",0);}
    if(c==2){uiTag(ppl[9].name,"Görüşülecek");bump(0,.04f);uiMsg(g,ppl[smLead].name,"İyi olur abi. Bir derdi var gibi, bana söylemedi.",0);}
    uiObj(c==0?"İstersen 1. kattan çıkıp karşıdaki otoparkta halini sor":"Kararın iletildi");phase=75;pT=0;return;}
  if(g==G_ANA&&phase==1){static const char*r[]={"Allah razı olsun. Tam olarak kaç kişiler?","Hoş gelmişler. İkramda kusur etmeyin.","👍"};uiReplyClear(g);uiMsg(g,"Ofis 1",r[c],1);phase=2;pT=0;uiTask(0,1);if(c==1)bump(0,.02f);}
  else if(g==G_ANA&&phase==6){uiReplyClear(g);static const char*r[]={"Uygundur, Kerem'i ekliyorum.","Biraz daha izleyelim, istikrarına bakalım.","Önce bir de İKA'da görev alsın, sonra konuşalım."};uiMsg(g,"Ofis 1",r[c],1);if(c==0){uiMember(g,"Kerem Altun","Asosyal");uiMsg(g,"Kerem Altun","Selamün aleyküm, Allah mahcup etmesin.",0);bump(1,.05f);bump(0,.02f);}else bump(0,.01f);phase=7;pT=0;uiTask(3,1);}}
EX void callTeam(int);
EX void callLeader(){if(phase==3&&day==1){phase=35;pT=0;ppl[leader].on=false;uiToast("Sorumlu yukarı çağrıldı");uiObj("Ofis 1'de sorumluyu bekle");uiReplyClear(G_IKA);}else if(day>1||phase>=100)callTeam(0);else uiToast(phase<3?"Önce malumatı ve kamerayı kontrol et":"Sorumlu şu an misafirlerle ilgileniyor");}
EX void setCam(int c){camMode=c;camT=0;}
EX void setTab(int o){tabOpen=o;}
static void itemAct(int);static void playAct(int);
EX void act(){if(talking!=-1||eleT>0)return;
#ifdef V2
  if(near>=160&&near<200){playAct(near);return;}
#endif
  if(near==106){endDay();return;}if(near>=102&&near<200){lifeAct(near);return;}if(near==101){uiRead(pages,20);return;}if(near>=1000)itemAct(near-1000);else if(near>=200)talkTo(near-200);}
EX void move(float x,float y){mvx=x;mvy=y;}
EX void look(float dx,float dy){yaw+=dx;pitch=Clamp(pitch-dy,-1.35f,1.35f);}
EX void debugAt(float x,float z,float y,float p,int f){pl={x,FYof(f),z};yaw=y;pitch=p;pf=f;}
static void upd(float);EX void sim(float dt){upd(dt);}
EX void debugDay(int d,float t){day=d;tod=t;if(phase!=-1&&t>450)phase=100;}
static int playInfo(int);EX int info(int k){
#ifdef V2
  if(k>=40)return playInfo(k);
#endif
  if(k==6)return pf;if(k==7)return day;if(k==8)return (int)tod;if(k==9)return parkI;if(k==13)return (int)(dOpen*100);if(k==15)return (int)(ppl[9].p.x*100)*10000+(int)(ppl[9].p.z*100);if(k==16)return ppl[9].fl;if(k==14)return (int)(pl.x*100);if(k==10)return nP;if(k==11)return nsv;if(k==12)return nhi;return k==0?phase:k==1?near:k==2?talking:k==3?nhv:k==4?nBox:(int)(ppl[leader].p.x*100);}
static float spdOf(int i);static void updPeople(float dt){
  for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on)continue;if(q.pose==WALK){V3 d=q.path[q.ip]-q.p;d.y=0;float l=len(d);float sp=1.35f;
#ifdef V2
    if(spdOf(i)>0)sp=spdOf(i);
#endif
    if(l<.06f){if(++q.ip>=q.np){q.pose=q.endPose;q.yaw=q.endYaw;continue;}}else{float ty=jatan2(d.x,-d.z);q.yaw+=Clamp(adiff(ty,q.yaw),-dt*5,dt*5);float s=Min(sp*dt,l);q.p=q.p+d*(s/l);q.walk+=s/1.38f;}}
    if(q.fl==6&&q.pose!=HELD&&q.pose!=FLY)q.p.y=-120+(V2ON&&q.p.x<-60?0:outH(q.p.z));
    // oyuncuya bakış
    float tl=0;if(q.fl==pf&&!camMode){V3 d=pl-q.p;d.y=0;if(len(d)<2.6f&&q.pose!=TYPE){float a=adiff(jatan2(d.x,-d.z),q.yaw);if(Abs(a)<1.5f)tl=Clamp(a,-1.0f,1.0f);}if(i==talking)tl=Clamp(adiff(jatan2(d.x,-d.z),q.yaw),-1.1f,1.1f);}
    if(i==lonely&&tl==0)tl=-.45f;q.look+=(tl-q.look)*Min(1,dt*4);
    if(i==talking&&q.pose==STAND){V3 d=pl-q.p;q.yaw+=adiff(jatan2(d.x,-d.z),q.yaw)*Min(1,dt*3);}}
  // çaycı: tezgah <-> misafirler
  Person&s=ppl[server];if(s.pose!=WALK&&talking!=server){srvT+=dt;if(srvT>(srvStage==0?5:4)){srvT=0;bool toL=phase>=5&&(srvStage==0)&&((int)(gT/20)&1);if(srvStage==0){if(toL){V3 p[]={{2.9f,F3,8.0f},{2.8f,F3,5.8f},{4.6f,F3,3.4f},{5.2f,F3,2.75f}};go(s,p,4,STAND,.7f);}else{V3 p[]={{2.9f,F3,8.0f},{2.5f,F3,6.0f},{.3f,F3,3.4f},{-2.2f,F3,2.9f}};go(s,p,4,STAND,-1.57f);}srvStage=toL?2:1;}
      else{if(srvStage==2){V3 p[]={{4.6f,F3,3.4f},{2.8f,F3,5.8f},{2.9f,F3,8.0f},{4.6f,F3,7.98f}};go(s,p,4,STAND,0);}else{V3 p[]={{.3f,F3,3.4f},{2.5f,F3,6.0f},{2.9f,F3,8.0f},{4.6f,F3,7.98f}};go(s,p,4,STAND,0);}srvStage=0;}}}}
static void updStory(float dt){pT+=dt;Person&L=ppl[leader];
  if(phase==0&&pT>5){photoMsg(G_ANA,leader,"Selamün aleyküm abi. 3. kata Konya'dan 3 misafir geldi, ilgileniyoruz. Halleri iyi, akşam kalmak isterler.",2,3);uiReply(G_ANA,0,"Allah razı olsun. Tam olarak kaç kişiler?");uiReply(G_ANA,1,"Hoş gelmişler. İkramda kusur etmeyin.");uiReply(G_ANA,2,"👍");uiObj("Ana Grup'taki malumata cevap ver");snd(0,.7f,0);phase=1;pT=0;}
  if(phase==2&&pT>2.2f){uiMsg(G_ANA,L.name,"3 kişi abi, çayları içiliyor.",0);snd(0,.7f,0);uiObj("Malumat doğru mu? Tabletten 3. kat kamerasına bak");phase=25;pT=0;}
  if(phase==25&&((camMode==3&&camT>4)||(pf==1&&pl.x>2&&pl.z<5))){uiTask(1,1);uiToast("Köşede tek başına oturan biri var. Malumatta yazmıyordu.");uiObj("Tablette Ekip'ten İKA sorumlusunu ofise çağır");phase=3;pT=0;}
  if(phase==35&&pT>4){L.on=true;L.fl=0;L.p={-6.3f,0,7.3f};L.yaw=1.57f;V3 p[]={{1.2f,0,7.2f},{1.2f,0,5.2f},{2.6f,0,4.6f}};go(L,p,3,STAND,.6f);snd(3,.5f,-.4f);phase=36;}
  if(phase==36&&L.pose!=WALK){phase=4;uiObj("Sorumluyla konuş");}
  if(phase==5&&leaderBusy&&L.pose!=WALK){L.on=false;if(wT==0)wT=.01f;}
  if(wT>0){wT+=dt;if(wT>4){wT=0;leaderBusy=false;L.on=true;L.fl=1;L.p={-6.2f,F3,7.3f};V3 p[]={{-4.6f,F3,6.2f},{.5f,F3,4.4f},{3.9f,F3,3.0f},{4.98f,F3,2.35f}};go(L,p,4,STAND,.0f);L.endYaw=1.3f;pT=0;}}
  if(phase==5&&!leaderBusy&&L.pose!=WALK&&L.fl==1){phase=55;pT=0;uiMsg(G_ANA,L.name,comforted?"Abi yanına oturdum. Sen de konuşmuşsun, çok memnun. Bu akşam bizimle kalıyor.":"Abi köşedeki kardeşin yanındayım. Videolardan gelmiş, uzun zamandır içi daralıyormuş. Bu akşam bizimle kalıyor.",0);snd(0,.7f,0);bump(0,.04f);uiToast("Ana Grup: yeni malumat");}
  if(phase==55&&pT>6){phase=6;pT=0;uiMsg(G_ANA,ppl[smLead].name,"Abi bir tavsiyem var: Asosyal'den Kerem altı aydır görevini hiç aksatmadı. Ana Grup'a alınmasını uygun görür müsün?",0);uiReply(G_ANA,0,"Uygundur, Kerem'i ekliyorum.");uiReply(G_ANA,1,"Biraz daha izleyelim, istikrarına bakalım.");uiReply(G_ANA,2,"Önce bir de İKA'da görev alsın, sonra konuşalım.");uiObj("Ana Grup: Kerem için kararını ver");snd(0,.7f,0);}
  if((phase==7&&pT>4)||(phase==72&&pT>3&&guest<2)){if(phase==72)guest++;phase=71;askGuest();}
  if(phase==72&&pT>4&&guest>=2){phase=74;pT=0;static char b[200];int n=0;auto a=[&](const char*q){while(*q&&n<198)b[n++]=*q++;b[n]=0;};a("Abi ");a(ppl[9].name);a(" patladı valla. Ödevi üst üste yapmadı. Ne yapalım?");uiMsg(G_ANA,ppl[smLead].name,b,0);uiReply(G_ANA,0,"Otopark cezası. Ödevini bitirmeden Hayalhanem'e girmeyecek.");uiReply(G_ANA,1,"Bir gün daha süre verin. Yapmazsa otopark.");uiReply(G_ANA,2,"Bana gelsin, önce bir konuşalım.");uiObj("Ana Grup: ödevini yapmayan için karar ver");snd(0,.7f,0);}
  if(phase==75&&pT>5){phase=100;evT=20;uiToast("Örnek hikâye bitti, artık günler senin");uiObj("Katları dolaş, malumatları takip et");}
  updLife(dt);}
EX void elev(int n){if(!inCab()||rideT>=0||n<1||n>6||talking!=-1)return;int t=BTN[n-1];snd(4,.8f,0);if(t==pf)return;rideTo=t;rideFrom=pf;rideT=0;}
EX void tap(float x,float y){ndx=x;ndy=y;wantTap=true;}
static float g_tx=1,g_ty=1;
static void cabin(float dt){
  if(rideT>=0){float o=rideT;rideT+=dt;dOpen=Max(0,dOpen-dt*1.3f);if(o<1.9f&&rideT>=1.9f){pf=rideTo;pl.y=FYof(pf);}if(rideT>=2.9f){rideT=-1;snd(3,.5f,0);}vx=vz=0;}
  else{V3 L=ppl[leader].p;bool nl=ppl[leader].on&&ppl[leader].fl==pf&&L.x<-5.0f&&(phase>=35&&phase<=55)&&pf<2;bool w=pf<6&&((pl.x<-5.5f&&Abs(pl.z-7.3f)<1.25f)||nl);float od=dOpen;dOpen=Clamp(dOpen+(w?dt:-dt)*1.4f,0,1);if(od==0&&dOpen>0)snd(4,.4f,0);}
  if(wantTap){wantTap=false;if(!inCab()||rideT>=0)tapWorld=true;else{V3 f=V3{jsin(yaw)*jcos(pitch),jsin(pitch),-jcos(yaw)*jcos(pitch)},r={jcos(yaw),0,jsin(yaw)},u=cross(r,f);V3 d=f+r*(ndx*g_tx)+u*(ndy*g_ty);V3 e={pl.x,1.62f,pl.z};if(d.x<-.05f){float t=(-8.46f-e.x)/d.x;V3 h=e+d*t;int b=-1;float bd=.105f;for(int i=0;i<6;i++){V3 q=btnPos(i);float l=Sqrt((q.y-h.y)*(q.y-h.y)+(q.z-h.z)*(q.z-h.z));if(l<bd){bd=l;b=i;}}if(b>=0)elev(b+1);}}}}
struct Cam{V3 e;float yaw,pitch,fov,as;};
#include "items.h"
static bool evHide(int i);
#ifdef V2
#include "play.h"
#include "ev.h"
static float spdOf(int i){return spd[i];}
#endif

#ifdef V2
static bool evHide(int i){return evPer(i)||(ev&&ev!=14&&ev!=15&&ev!=17);}
#else
static bool evHide(int){return false;}
#endif
static void upd(float dt){gT+=dt;cabin(dt);if(namT>0){namT-=dt;if(namT<=0){namT=0;namSet(false);uiToast("Allah kabul etsin. Muhabbet arttı.");}}if(camMode)camT+=dt;
  if(eleT>0){float o=eleT;eleT-=dt;if(o>.8f&&eleT<=.8f){pf=tf;pl={-6.05f,FYof(pf),7.3f};yaw=1.57f;pitch=0;vx=vz=0;}}
  float sp=2.6f;
#ifdef V2
  sp*=spM;if((ev==16&&eS==1)||ev==12||(ev==9&&eS==0)||ev==13||(ev==4&&eS==1))sp=0;
#endif
  float mx=mvx,my=mvy;if(talking!=-1||camMode||tabOpen||eleT>0||seatT>0||phase==300||rideT>=0||namT>0||drv)mx=my=0;int hI=-1;if(sitI>=0){if(mx*mx+my*my>.1f)standUp();mx=my=0;}float s=jsin(yaw),c=jcos(yaw);float tx=(s*my+c*mx)*sp,tz=(-c*my+s*mx)*sp;float k=Min(1,dt*9);vx+=(tx-vx)*k;vz+=(tz-vz)*k;
  float nx=pl.x+vx*dt,nz=pl.z+vz*dt;auto pp=[&](float x,float z){for(int i=0;i<nP;i++)if(ppl[i].on&&ppl[i].fl==pf){float a=x-ppl[i].p.x,b=z-ppl[i].p.z;float c0=pl.x-ppl[i].p.x,d0=pl.z-ppl[i].p.z;if(a*a+b*b<.2f&&a*a+b*b<c0*c0+d0*d0){hI=i;return true;}}return false;};float v0_=Sqrt(vx*vx+vz*vz);if(!drv){
  bool stuck=hitB(pl.x,pl.z,.24f)||(pf<6&&pl.x<-6.65f);if(stuck||(!hitB(nx,pl.z,.24f)&&!pp(nx,pl.z)))pl.x=nx;else vx=0;if(stuck||(!hitB(pl.x,nz,.24f)&&!pp(pl.x,nz)))pl.z=nz;else vz=0;}
#ifdef V2
  if(hI>=0&&v0_>.7f)bumpP(hI,v0_);if(pf==6&&!drv)playClamp();
#endif
  if(drv);else if(pf==6){pl.x=Clamp(pl.x,V2ON?-600.f:-25.2f,25.2f);pl.z=Clamp(pl.z,V2ON&&pl.x<-30?-32.4f:-15.6f,V2ON&&pl.x<-450?56.f:50.4f);pl.y=-120+(V2ON&&pl.x<-60?0:outH(pl.z));}else if(pf!=7){bool dz=Abs(pl.z-7.3f)<.40f;pl.x=Clamp(pl.x,(dz&&dOpen>.75f)||rideT>=0||pl.x<-7.0f?-7.62f:-6.62f,24.4f);if(pf<6&&pl.x<-6.70f&&pl.x>-7.35f)pl.z=Clamp(pl.z,6.98f,7.62f);else if(pf<6&&pl.x<=-7.35f)pl.z=Clamp(pl.z,6.84f,7.76f);pl.z=Clamp(pl.z,-1.2f,16.8f);}else{float r=Sqrt(pl.x*pl.x+pl.z*pl.z);if(r>12){pl.x*=12/r;pl.z*=12/r;}float a=pl.x-1.2f,b=pl.z-1.7f,q=Sqrt(a*a+b*b);if(q<.8f){pl.x=1.2f+a*.8f/Max(q,.01f);pl.z=1.7f+b*.8f/Max(q,.01f);}a=pl.x-5.6f;b=pl.z-7.4f;q=Sqrt(a*a+b*b);if(q<2.2f){pl.x=5.6f+a*2.2f/q;pl.z=7.4f+b*2.2f/q;}}
  float v=Sqrt(vx*vx+vz*vz);bob+=v*dt;if((stepAcc+=v*dt)>.72f){stepAcc=0;snd(1,.25f,0);}
  // dışarı/içeri kesintisiz geçiş
  if(drv);else if(pf==3&&pl.z<-.55f){pl=pl+OFF0;pf=6;pl.y=-120+outH(pl.z);}else if(pf==6&&pl.z>14.5f&&pl.z<16&&Abs(pl.x+3)<.82f){pl.x-=OFF0.x;pl.z-=OFF0.z;pl.y=-60;pf=3;}
  if(pf==1&&pl.z>9.62f&&pl.x>11.9f){pl=pl+OFF1;pf=6;pl.y=-120+outH(pl.z);}else if(pf==6&&pl.z<38.42f&&pl.z>37&&Abs(pl.x-3.2f)<1.25f){pl.x-=OFF1.x;pl.z-=OFF1.z;pl.y=-20;pf=1;}
  updPeople(dt);updHinges(dt);updItems(dt);updStory(dt);
#ifdef V2
  updPlay(dt);updEv(dt);
#endif
  // etkileşim
  int nr=-1;float best=2.1f;V3 f={jsin(yaw),0,-jcos(yaw)};if(talking==-1&&!camMode&&!tabOpen&&eleT<=0&&seatT<=0){for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=pf||q.pose==WALK||q.pose==NAMAZ||evHide(i))continue;V3 d=q.p-pl;d.y=0;float l=len(d);if(l<best&&dot(d,f)>l*.75f){best=l;nr=i+200;}}}
  if(talking==-1&&!camMode&&!tabOpen&&eleT<=0){int q=lifeNear();if(q>=0)nr=q;}if(phase==-1&&nr!=100&&talking==-1&&!tabOpen&&pf==0){float a=pl.x-4.3f,b=pl.z-2.0f;if(a*a+b*b<2.9f)nr=101;}
  if(talking==-1&&!camMode&&!tabOpen&&eleT<=0&&seatT<=0&&(nr<0||nr>=200)){int q=nearItem(nr>=200?gazeP(nr-200):-1);if(q>=0)nr=1000+q;}if(sitI>=0&&nr<0)nr=150;
#ifdef V2
  if(talking==-1&&!camMode&&!tabOpen&&eleT<=0){int q=playNear();if(q==-2)nr=-1;else if(q>=0)nr=q;}
#endif
 
  static int lst=0;int st_=nr>=1000?itemState(nr-1000):0;
#ifdef V2
  if(nr==170)st_=(int)(__SIZE_TYPE__)evTx(0);
#endif
 if(nr!=near||st_!=lst){lst=st_;near=nr;uiAct(nr<0?"":nr>=1000?itemTxt(nr-1000):nr==101?"Okumaya başla":nr>=200?"Konuş":
#ifdef V2
    nr>=160?playTxt(nr):
#endif
    nearTxt(nr));}
  if(talking>=0){V3 d=ppl[talking].p-pl;float a=adiff(jatan2(d.x,-d.z),yaw);yaw+=a*Min(1,dt*4);float hy=(ppl[talking].pose==STAND?1.6f*ppl[talking].h:ppl[talking].pose==FLOOR?.85f:1.2f)-1.62f;d.y=0;pitch+=(jatan2(hy,len(d))-pitch)*Min(1,dt*4);if(len(d)>3.2f){talking=-1;uiSay("","");}}}
// ---- çizim ----
static int shTex[4],shFbo[4],cubeT[NR+1],vaoG,vaoB,vbB;static M4 SM[NF];static const float LV[NF]={0,.05f,.03f,.08f,.065f,-.01f,-.01f,0},EXD[NR+1]={1.35f,1.3f,1.5f,1.35f,1.5f,2.1f,1.5f, 1.35f,1.35f, 1.7f,1.9f, 1.5f,1.8f,1.45f, 1.45f,1.45f,1.45f,1.45f,1.5f,1.25f,1.25f, .31f,.31f,.43f},EXN[NR+1]={2.f,2.f,2.1f,2.f,2.2f,3.f,2.2f, 1.9f,2.f, 2.2f,2.6f, 1.9f,2.3f,2.f, 2.1f,2.1f,2.1f,2.1f,2.1f,1.7f,1.7f, 3.f,1.7f,1};static float expo=1;static int slotN=0;static V3 roomC(int k){V3 c=(rooms[k].a+rooms[k].b)*.5f;if(k==22)c.z=4;if(k==21)c={7,0,4.5f};if(k==23)c={0,0,0};c.y=FYof(rooms[k].floor)+1.5f;return c;}static int roomAt(int fl,V3 e){for(int k=R0[fl];k<R0[fl+1];k++){const Room&r=rooms[k];if(e.x>r.a.x-.12f&&e.x<r.b.x+.12f&&e.z>r.a.z-.12f&&e.z<r.b.z+.12f)return k;}static const int df[8]={2,7,9,12,18,21,22,23};return df[fl];}static V3 SD;static const int SHS=2048,CUBE=V2ON?512:256;
struct CamM{M4 vp;V3 r,u,f;float tx,ty;};
static CamM camOf(const Cam&c){M m=ry(c.yaw)*rx(c.pitch);CamM o;o.r={m.m[0],m.m[4],m.m[8]};o.u={m.m[1],m.m[5],m.m[9]};o.f={-m.m[2],-m.m[6],-m.m[10]};o.vp=mul(persp(c.fov,c.as,.06f,180),viewOf(c.e,o.r,o.u,o.f));o.ty=jsin(c.fov/2)/jcos(c.fov/2);o.tx=o.ty*c.as;return o;}
static M4 sunM(int fl,V3 at={7,0,5}){V3 f=SD*-1;V3 r=norm(cross(f,V3{0,1,0})),u=cross(r,f);V3 c={at.x,FYof(fl)+1.5f,at.z};float h=15,d=40;if(fl==7){c={1,-139,1};h=17;d=45;}if(fl==6){c={V2ON&&(at.x<-20||at.x>60)?at.x:Clamp(at.x,-14,14),V2ON&&at.x>380?at.y:-117.f,at.z>24?34.f:at.z+4};h=26;d=80;}{float px=2*h/2048;float a=dot(c,r),b=dot(c,u);c=c+r*((int)(a/px)*px-a)+u*((int)(b/px)*px-b);}M4 v=viewOf(c,r,u,f);M4 o={{1/h,0,0,0,0,1/h,0,0,0,0,-1/d,0,0,0,0,1}};return mul(o,v);}
static void drawInst(int fl,int prog){for(int s=0;s<(prog?SBOX:NSH);s++){int n=nin[s][fl];if(!n)continue;bool two=s==LEAF||s==TUFT||s==PINE||s==BISC;if(two)glDis(CULL);glBindVao(shp[s].vao);glBind(AB,shp[s].ib);glData(AB,ins[s][fl],n*sizeof(Inst),DYN);glDrawI(TRI,shp[s].n,n);if(two)glEn(CULL);}(void)prog;}

#ifdef V2
static float lumC(V3 c){return c.x*.3f+c.y*.6f+c.z*.1f;}
static void manOf(Person&q,int i,int&ch,V3&c,bool&f){static const u8 A[14]={1,0,2,6,3,7,1,4,0,6,2,3,7,1};static const V3 T[8]={{.035f,.037f,.042f},{.05f,.09f,.17f},{.42f,.40f,.36f},{.10f,.12f,.10f},{.22f,.045f,.04f},{.13f,.14f,.16f},{.035f,.037f,.042f},{.05f,.13f,.10f}};static const u8 S[4]={1,0,6,7};bool ex=evPer(i);ch=A[(i*5+i/7)%14];if(ex)ch=S[(i*3+i/5)%4];if(q.vest==1&&!ex)ch=i%3?3:4;if(lumC(q.hair)>.16f&&!ex)ch=5;float l=lumC(q.shirt);bool pl_=ch<2||ch>5;f=pl_||l>.09f;c=q.shirt;if(!ex&&pl_&&l<.09f)c=T[(i*7+i/3)%8];if(i<0){ch=1;f=true;c=me.shirt;}}
static void drawMan(Person&q,int i,int lod,bool z){int ch;V3 c;bool f;manOf(q,i,ch,c,f);glU4v(z?zNb:pN.B,q.B,39);v2man(z?zN:pN.p,ch,lod,z,c.x,c.y,c.z,f?1.f:0.f);}
#endif
static void drawPeople(int fl,bool z,V3 eye,V3 fw){glBindVao(vaoH);for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=fl)continue;V3 dd=q.p+V3{0,1,0}-eye;float ds=len(dd);if(!z&&dot(dd,fw)<-1.2f)continue;int lod=z?(ds<4?1:2):ds<2.6f?0:ds<6.5f?1:2;
#ifdef V2
  if(v2ready()){if(ds>60)continue;drawMan(q,i,z?(ds<4?1:2):ds<2.8f?0:ds<9?1:2,z);continue;}
#endif
 glU4v(z?zHb:pH.B,q.B,39);if(!z){float pal[18]={q.skin.x,q.skin.y,q.skin.z,q.shirt.x,q.shirt.y,q.shirt.z,q.pants.x,q.pants.y,q.pants.z,fl>=6&&i%3?.70f:.03f,fl>=6&&i%3?.70f:.03f,fl>=6&&i%3?.68f:.034f,q.hair.x,q.hair.y,q.hair.z,.07f,.035f,.018f};glU3v(pH.Pal,pal,6);glU4(pH.Tr,q.beard,q.cap,q.vest,q.vestc);float b=gT*.27f+q.ph;b-=(int)b;glU1f(pH.Blink,b<.035f?1:0);}glDrawE(TRI,lodI[lod+1]-lodI[lod],U32T,lodI[lod]*4);}}
static void shadowPass(int fl,V3 eye,int slot=0){
#ifdef V2
  static float key=0;(void)key;
#endif
 SM[fl]=sunM(fl,eye);glFbo(shFbo[slot]);glDis(CULL);glView(0,0,SHS,SHS);glColMask(0);glMask(1);glClr(0x100);glEn(DEPTH);glEn(POLY);glPoly(1.5f,3);glUse(zW);glM4(zWv,SM[fl].m);glBindVao(vaoW);SM[fl]=SM[fl];if(fl!=7&&slot!=3)glDraw(TRI,roomFirst[R0[fl]],roomFirst[R0[fl+1]]-roomFirst[R0[fl]]);
  glUse(zI);glM4(zIv,SM[fl].m);if(slot!=3)drawInst(fl,zI);glUse(zH);glM4(zHv,SM[fl].m);
#ifdef V2
  if(v2ready()){glUse(zN);glM4(zNv,SM[fl].m);}
#endif
  drawPeople(fl,true,eye,{0,0,0});
#ifdef V2
  if(v2ready()&&(slot==0||slot==3)){glUse(zV);glM4(zVv,SM[fl].m);if(fl==6&&slot==0&&eye.x<-200){v2area(zV,1);v2draw(zV,2);}drawPlay(fl,zV,2,eye,{0,0,1});}
#endif
  glDis(POLY);glColMask(1);}
static void setP(Prog&p,const Cam&c,const CamM&m,int fl,float cube,int room){glUse(p.p);glM4(p.VP,m.vp.m);glU3(p.Eye,c.e.x,c.e.y,c.e.z);glU3(p.Sun,SD.x,SD.y,SD.z);glU1f(p.Time,gT);glM4(p.SM,SM[fl].m);glU1f(p.Cube,cube);glU1f(p.Fy,FYof(fl));glU1i(p.Fl,fl);
  glU1f(p.Day,cube>.5f?1:dayK);glU1f(p.Out,fl>=6);glU1f(p.Lv,LV[fl]);glU1f(p.Exp,expo);glU1f(p.Lamp,lampOn[fl]?1:0);
#ifdef V2
  glU1f(p.Wx,fl>=5?(float)wxNow():0.f);
#endif
 {float k=cube>.5f?1:Clamp((dayK-.35f)/.65f,0,1);
#ifdef V2
    if(fl>=5&&cube<.5f)k*=wxNow()==1?.10f:wxNow()==2?.35f:1.f;
#endif
    glU3(p.SunC,9.5f*k,7.4f*k*(.45f+.55f*k),4.9f*k*(.2f+.8f*k));}auto R=rooms[room];V3 a=R.a,b=R.b;V3 mc=roomC(room);if(V2ON&&fl==6&&Abs(c.e.x)>60){a.x+=c.e.x;b.x+=c.e.x;mc.x+=c.e.x;}glU3(p.Ba,a.x,a.y,a.z);glU3(p.Bb,b.x,b.y,b.z);glU3(p.Bc,mc.x,mc.y,mc.z);glTex(2,TC,cubeT[room]);}
static float bl[MAXP*6*6];static float gb[160*18];static int vbG;
static int glassGeo(int fl){int n=0;auto quad=[&](V3 a,V3 b,float h){float v[18]={a.x,a.y,a.z,b.x,b.y,b.z,b.x,b.y+h,b.z,a.x,a.y,a.z,b.x,b.y+h,b.z,a.x,a.y+h,a.z};if(n<155*6){for(int i=0;i<18;i++)gb[n*3+i]=v[i];n+=6;}};if(fl==0)quad({0,0,0},{0,0,6},3);
  for(int i=0;i<nHg;i++){Hinge&h=hg[i];if(h.kind!=K_DOOR)continue;V3 o=h.h;if(h.fl!=fl){if(fl!=6||h.mat!=20)continue;o=o+(h.fl==3?OFF0:OFF1);}V3 d={jcos(h.yaw),0,jsin(h.yaw)};o=o-d*(doorEase(h.t)*h.w*.965f);quad(o+d*.045f+V3{0,.07f,0},o+d*(h.w-.045f)+V3{0,.07f,0},h.hh-.12f);}return n;}
static void world(const Cam&c,int fl,float cube,int slot=0,int flags=0){CamM m=camOf(c);int er=roomAt(fl,c.e);float keep=expo;{float t=Mix(EXN[er],EXD[er],dayK);
#ifdef V2
    if(fl==6&&!cube&&kafeIn(c.e))t=1.05f;else if(fl==6&&drv&&!chase)t*=1.12f;
#endif
   static int lf=-1;if(flags&1)expo=fl==6?t*1.35f:t;else if(flags&4)expo=t;else{if(fl!=lf||Abs(t-expo)>1.8f)expo=t;else expo+=(t-expo)*.05f;lf=fl;keep=expo;}}glTex(1,T2,shTex[slot]);glTex(0,T2,glLM(fl));glTex(8,T2,glLN(fl));glTex(3,T3,glProbe());glTex(4,T2,glAtlas());glEn(DEPTH);glEn(CULL);glMask(1);
  int r0=R0[fl]+(V2ON&&fl==0?2:0),r1=R0[fl+1];for(int r=r0;r<r1;r++){setP(pW,c,m,fl,cube,r);glBindVao(vaoW);if((flags&1)&&fl==6){glDraw(TRI,roomFirst[r],vmk[0]-roomFirst[r]);glDraw(TRI,vmk[1],vmk[2]-vmk[1]);glDraw(TRI,vmk[3],vmk[4]-vmk[3]);}else glDraw(TRI,roomFirst[r],roomFirst[r+1]-roomFirst[r]);}
#ifdef V2
  auto v2=[&](int pass){if(!v2ready()||(slot&&fl&&fl!=6))return;glTex(1,T2,shTex[slot?slot:3]);glTex(5,T2,slot==1?glAtlas():glTvTex());setP(pV,c,m,fl,cube,er);glU1f(uPSl,slot==0&&(fl==0||fl==6)?1:0);if(fl==0||(fl==6&&c.e.x<-150)){v2area(pV.p,fl==6);v2draw(pV.p,pass);}glTex(1,T2,shTex[slot]);drawPlay(fl,pV.p,pass,c.e,m.f);if(slot==0&&!pass)forkMe(pV.p,0);glTex(1,T2,shTex[slot]);};v2(0);
#endif
  setP(pI,c,m,fl,cube,er);drawInst(fl,0);
  if(cube<.5f){setP(
#ifdef V2
  v2ready()?pN:
#endif
  pH,c,m,fl,cube,er);drawPeople(fl,false,c.e,m.f);
#ifdef V2
    if(meOn&&slot==0&&fl==pf&&v2ready())drawMan(me,-1,0,false);else if(meOn&&slot==0&&fl==pf){glBindVao(vaoH);glU4v(pH.B,me.B,39);float pal[18]={me.skin.x,me.skin.y,me.skin.z,me.shirt.x,me.shirt.y,me.shirt.z,me.pants.x,me.pants.y,me.pants.z,.03f,.03f,.034f,me.hair.x,me.hair.y,me.hair.z,.07f,.035f,.018f};glU3v(pH.Pal,pal,6);glU4(pH.Tr,0,0,0,0);glU1f(pH.Blink,0);glDrawE(TRI,lodI[1]-lodI[0],U32T,lodI[0]*4);}
#endif
  }
  setP(pS,c,m,fl,cube,er);V3 a=m.r*m.tx,b=m.u*m.ty;glU3(pS.F,m.f.x,m.f.y,m.f.z);glU3(pS.R,a.x,a.y,a.z);glU3(pS.U,b.x,b.y,b.z);
#ifdef V2
  v2sky(pS.p,fl==0&&v2ready());
#endif
  glDFunc(0x203);glMask(0);if(!(flags&2))glDraw(TRI,0,3);glDFunc(0x201);
  if(cube<.5f){ // temas gölgeleri
    int n=0;for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=fl||q.pose==HELD||q.pose==FLY)continue;float y=q.p.y+.016f,rr=q.pose==STAND||q.pose==WALK?.36f:.45f,k=.6f;static const float cx[6]={-1,1,1,-1,1,-1},cz[6]={1,1,-1,1,-1,-1};for(int v=0;v<6;v++){float*o=bl+n*6;n++;o[0]=q.p.x+cx[v]*rr;o[1]=y;o[2]=q.p.z+cz[v]*rr;o[3]=cx[v];o[4]=cz[v];o[5]=k;}}
    glEn(BLEND);glBlend(0x302,0x303);glUse(pB);glM4(pBv,m.vp.m);glBindVao(vaoB);glBind(AB,vbB);glData(AB,bl,n*24,DYN);glDraw(TRI,0,n);
    {int n=glassGeo(fl);if(n){glDis(CULL);setP(pG,c,m,fl,cube,er);glBindVao(vaoG);glBind(AB,vbG);glData(AB,gb,n*12,DYN);glDraw(TRI,0,n);glEn(CULL);}}
#ifdef V2
    v2(1);
#endif
    glDis(BLEND);}
  glMask(1);expo=keep;}
static Cam secCam(int k,float as){static const float C[8][5]={{-.35f,2.75f,5.65f,-.95f,-.40f},{-6.7f,2.35f,9.6f,1.46f,-.22f},{6.75f,2.28f,8.2f,-.54f,-.30f},{20.7f,2.6f,7.35f,-1.57f,-.20f},{6.7f,2.8f,8.8f,-.75f,-.42f},{20.7f,3.3f,8.8f,-1.12f,-.24f},{-11.f,6.5f,-9.f,2.75f,-.12f},{-15.f,6.5f+SLP,49.5f,.85f,-.22f}};const float*q=C[k];return{{q[0],FYof(CF[k])+q[1],q[2]},q[3],q[4],1.22f,as};}
EX void resize(int w,int h){W=w;Ht=h;glScene(w,h);}
EX void init(){
  buildWorld();packLM(LMDENS);for(int i=0;i<27;i++)slotRect(i,slots[i].r);
  int r=-1;for(int k=0;k<=NR;k++){roomFirst[k]=nsv;for(int i=0;i<nBox;i++){for(int q=0;q<4;q++)if(k==22&&i==bmk[q])vmk[q]=nsv;if(boxes[i].room==k&&boxes[i].mat!=M_LEAF&&boxes[i].tex!=253&&nsv<560000)emitBox(boxes[i]);}if(k==NR)terrain();if(k==22)facade();}roomFirst[NR+1]=nsv;(void)r;
  vaoW=glVao();glBindVao(vaoW);int b=glBuf();glBind(AB,b);glData(AB,sv,nsv*sizeof(SV),STAT);glAttr(0,3,FLT,0,56,0,0);glAttr(1,3,FLT,0,56,12,0);glAttr(2,4,FLT,0,56,24,0);glAttr(3,4,FLT,0,56,40,0);
  shapes();decor=true;props();moreProps();decor=false;details();mkHuman();
  vaoG=glVao();glBindVao(vaoG);vbG=glBuf();glBind(AB,vbG);glAttr(0,3,FLT,0,12,0,0);
  vaoB=glVao();glBindVao(vaoB);vbB=glBuf();glBind(AB,vbB);glAttr(0,3,FLT,0,24,0,0);glAttr(1,3,FLT,0,24,12,0);
  pW=load(VS_W,FS_W);pI=load(VS_I,FS_I);pH=load(VS_H,FS_H);pS=load(VS_F,FS_S);pG=load(VS_G,FS_G);
#ifdef V2
  pN=load(VS_N,FS_N);zN=glProg(VS_N,FS_Z,nullptr,nullptr);zNv=glLoc(zN,"uVP");zNb=glLoc(zN,"uB[0]");
#endif
 
  
#ifdef V2
  pV=load(VS_V,FS_V);uPSl=glLoc(pV.p,"uPS");zV=glProg(VS_V,FS_Z,nullptr,nullptr);zVv=glLoc(zV,"uVP");
#endif
  zW=glProg(VS_W,FS_Z,nullptr,nullptr);zWv=glLoc(zW,"uVP");zI=glProg(VS_I,FS_Z,nullptr,nullptr);zIv=glLoc(zI,"uVP");zH=glProg(VS_H,FS_Z,nullptr,nullptr);zHv=glLoc(zH,"uVP");zHb=glLoc(zH,"uB[0]");
  pB=glProg(VS_B,FS_B,nullptr,nullptr);pBv=glLoc(pB,"uVP");pBl=glProg(VS_F,FS_BL,nullptr,nullptr);uBlT=glLoc(pBl,"uT");uBlD=glLoc(pBl,"uD");pC=glProg(VS_F,FS_C,nullptr,nullptr);uCT=glLoc(pC,"uT");uCT2=glLoc(pC,"uT2");uCD=glLoc(pC,"uD");
  SD=norm(SUN);for(int f=0;f<(V2ON?4:3);f++){shTex[f]=glDepthTex(SHS);shFbo[f]=glFboDepth(shTex[f]);}for(int f=0;f<NF;f++)SM[f]=sunM(f);
  story();
#ifdef V2
  playInit();evInit();
#endif
  for(int i=0;i<nP;i++)pose(ppl[i]);
  for(int k=0;k<=NR;k++)cubeT[k]=glCubeRT(CUBE);
  for(int k=0;k<=NR;k++){int fl=rooms[k].floor;V3 c=roomC(k);if(R0[fl]==k)shadowPass(fl,c);
    // yüz yönleri: +x -x +y -y +z -z (GL küp eşleme yönelimi)
    static const V3 F[6]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}},U[6]={{0,-1,0},{0,-1,0},{0,0,1},{0,0,-1},{0,-1,0},{0,-1,0}};
    for(int f=0;f<6;f++){glFbo(glFboCube(cubeT[k],f,CUBE));glView(0,0,CUBE,CUBE);glColMask(1);glMask(1);glClr(0x4100);glTex(2,TC,cubeT[(k+1)%(NR+1)]);
      CamM m;m.f=F[f];m.u=U[f];m.r=cross(F[f],U[f]);m.tx=m.ty=1;m.vp=mul(persp(1.570796f,1,.05f,60),viewOf(c,m.r,m.u,m.f));Cam cc={c,0,0,1.57f,1};
      glTex(1,T2,shTex[0]);glTex(0,T2,glLM(fl));glTex(8,T2,glLN(fl));glTex(3,T3,glProbe());glTex(4,T2,glAtlas());glTex(5,T2,glAtlas());glEn(DEPTH);glDis(CULL);
      auto use=[&](Prog&p){setP(p,cc,m,fl,1,k);glTex(2,TC,cubeT[(k+1)%(NR+1)]);};use(pW);glBindVao(vaoW);int r0=R0[fl]+(V2ON&&fl==0?2:0),r1=R0[fl+1];glDraw(TRI,roomFirst[r0],roomFirst[r1]-roomFirst[r0]);
#ifdef V2
      if(fl==0&&v2ready()){use(pV);v2area(pV.p,0);glU1f(uPSl,0);v2draw(pV.p,0);}
#endif
      use(pI);drawInst(fl,0);
      use(pS);
#ifdef V2
      v2sky(pS.p,fl==0&&v2ready());
#endif
      glU3(pS.F,m.f.x,m.f.y,m.f.z);glU3(pS.R,m.r.x,m.r.y,m.r.z);glU3(pS.U,m.u.x,m.u.y,m.u.z);glDFunc(0x203);glMask(0);glDraw(TRI,0,3);glDFunc(0x201);glMask(1);}
    glCubeMip(cubeT[k]);}
  for(int s=0;s<NSH;s++)for(int f=0;f<NF;f++)baseIn[s][f]=nin[s][f];
#ifdef V2
  v2init=false;
#endif
}
#include "draw.h"
static int fr=0;
static float dbC[6];EX void debugCam(float x,float y,float z,float yw,float p,float f){dbC[0]=x;dbC[1]=y;dbC[2]=z;dbC[3]=yw;dbC[4]=p;dbC[5]=f;} // yakın plan denetimi
EX void frame(float dt){dt=Clamp(dt,0,.05f);upd(dt);fr++;
  for(int s=0;s<NSH;s++)for(int f=0;f<NF;f++)nin[s][f]=baseIn[s][f];
  int vf=namT>0?2:camMode?CF[camMode-1]:pf;bool tv=!camMode&&namT<=0&&pf==0&&pl.x>-1&&pl.x<7.1f&&pl.z<6.3f&&(fr%4==0||fr<3);const int tf_=tvF;
  int pre=-1;V3 off={0,0,0};float dw0=0;for(int i=0;i<nHg;i++)if(hg[i].mat==20&&hg[i].t>dw0&&vf==6&&((hg[i].fl==3)==(pl.z<25)))dw0=hg[i].t;if(!camMode&&namT<=0){if(vf==3){pre=6;off=OFF0;}else if(vf==1){pre=6;off=OFF1;}else if(vf==6&&dw0>.02f){if(pl.z<25&&Abs(pl.x+3)<16&&pl.z>-4){pre=3;off=OFF0*-1;}else if(pl.z>=38){pre=1;off=OFF1*-1;}}}
  for(int i=0;i<nP;i++)if(ppl[i].on&&(ppl[i].fl==vf||ppl[i].fl==pre||(tv&&ppl[i].fl==tf_)))pose(ppl[i]);
  {Person&s=ppl[server];M m=tr(s.p)*ry(s.yaw);if(s.pose==WALK||srvStage){put(1,CYL,m*tr(0,1.06f,-.34f)*sc(.34f,.014f,.34f),{.6f,.6f,.58f},1);V3 q=mp(m,{0,1.074f,-.34f});tea(1,q+V3{.06f,0,.05f});tea(1,q+V3{-.07f,0,0});tea(1,q+V3{.02f,0,-.08f});}
   if(phase>=55||comforted)tea(1,{5.75f,F3+.74f,1.85f});}
  if(server>=0&&(ppl[server].pose==WALK||srvStage)){Person&s=ppl[server];// tepsi için kollar öne
    M b=tr(s.p)*ry(s.yaw)*sc(s.h,s.h,s.h);for(int k=0;k<2;k++){int u=UL+k,f=FL_+k;float sg=k?-1:1;M g=b*tr(J[u])*rz(sg*.08f)*rx(.25f);M h=g*tr(J[f]-J[u])*rz(sg*.25f)*rx(1.25f);M a=g*tr(J[u]*-1),c=h*tr(J[f]*-1);for(int i=0;i<12;i++){s.B[u*12+i]=a.m[i];s.B[f*12+i]=c.m[i];}}}
  if(vf==7&&(task&1)){for(int i=0;i<4;i++){float a=i*1.7f,w=1+.25f*jsin(gT*9+i*2.1f),k=.7f+.3f*jsin(gT*7.3f+i*3);put(7,PINE,tr(1.2f+.12f*jcos(a),-139.92f,1.7f+.12f*jsin(a))*ry(gT*2+i)*sc(.34f*w,.75f*k,.34f*w),{1,.5f,.1f},8);}}
  if(trayN>0&&!camMode){M m=tr(pl.x,pl.y,pl.z)*ry(yaw)*tr(0,1.13f+jsin(bob*8.7f)*.008f,-.52f);put(pf,CYL,m*sc(.52f,.018f,.52f),{.26f,.12f,.05f},0);for(int i=0;i<trayN&&i<14;i++){float a=i*2.4f,r=.055f*Sqrt((float)i);V3 q=mp(m,{r*jcos(a),.018f,r*jsin(a)});put(pf,CUP,tr(q)*sc(.075f,.095f,.075f),{.74f,.74f,.72f},0);put(pf,CYL,tr(q+V3{0,.035f,0})*sc(.066f,.03f,.066f),{.62f,.36f,.03f},0);}}
  for(int i=sohA;i<sohB;i++)if(cupOn[i]&&ppl[i].fl==vf&&ppl[i].on){Person&q=ppl[i];put(vf,CUP,tr(q.p+V3{jsin(q.yaw+.5f)*.42f,.01f,-jcos(q.yaw+.5f)*.42f})*sc(.075f,.095f,.075f),{.74f,.74f,.72f},0);}
  if(vf==7&&(task&2))for(int i=yayA;i<yayB-1;i++){Person&q=ppl[i];tea(7,q.p+V3{jsin(q.yaw)*.62f+.12f,.045f,-jcos(q.yaw)*.62f});}
  for(int pass=0;pass<2;pass++){int f=pass?(pre>=0&&pre<6?pre:tf_):vf;if(f>=6||(pass&&f==vf)||(pass&&!tv&&pre!=f))continue;float y=FYof(f),op=f==pf?dOpen:0;V3 st={.52f,.53f,.55f},dk={.10f,.105f,.115f};auto bx=[&](float x0,float x1,float y0,float y1,float z0,float z1,V3 c,int m){put(f,BOX,tr((x0+x1)/2,y+(y0+y1)/2,(z0+z1)/2)*sc(x1-x0,y1-y0,z1-z0),c,m);};
    for(int k=0;k<2;k++){float s=op*.515f;float a=k?7.3f+s:6.765f-s,b=k?7.835f+s:7.3f-s;bx(-7.22f,-7.17f,0,2.12f,a+.003f,b-.003f,st,1);}
    bx(-8.62f,-7.05f,-.06f,.0f,6.5f,8.1f,{.09f,.095f,.105f},10);bx(-8.62f,-7.25f,2.42f,2.5f,6.5f,8.1f,dk,10);bx(-8.62f,-8.52f,0,2.45f,6.5f,8.1f,{.20f,.205f,.215f},10);bx(-8.6f,-7.25f,0,2.45f,6.45f,6.53f,{.30f,.305f,.315f},10);bx(-8.6f,-7.25f,0,2.45f,8.07f,8.15f,{.30f,.305f,.315f},10);bx(-7.32f,-7.25f,0,2.45f,6.5f,6.72f,{.24f,.245f,.255f},10);bx(-7.32f,-7.25f,0,2.45f,7.88f,8.1f,{.24f,.245f,.255f},10);bx(-7.32f,-7.25f,2.12f,2.45f,6.5f,8.1f,{.24f,.245f,.255f},10);
    for(int k=0;k<2;k++){bx(-8.5f,-7.4f,2.405f,2.42f,k?7.75f:6.80f,k?7.80f:6.85f,{1,.97f,.90f},11);bx(-8.45f,-7.4f,.88f,.92f,k?8.03f:6.53f,k?8.07f:6.57f,{.45f,.46f,.48f},10);}
    if(f==pf&&!pass){bx(-8.52f,-8.495f,1.18f,2.08f,7.08f,7.52f,{.035f,.037f,.042f},10);
      auto dig=[&](int n,float cy,float cz,float w,float h,float x,V3 c){static const u8 M7[7]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d};float t=w*.24f;int m=M7[n];auto S=[&](float u0,float u1,float v0,float v1){bx(x,x+.004f,cy+v0,cy+v1,cz-u1,cz-u0,c,11);};float a=w/2,b=h/2;if(m&1)S(-a,a,b-t,b);if(m&2)S(a-t,a,0,b);if(m&4)S(a-t,a,-b,0);if(m&8)S(-a,a,-b,-b+t);if(m&16)S(-a,-a+t,-b,0);if(m&32)S(-a,-a+t,0,b);if(m&64)S(-a,a,-t/2,t/2);};
      int sh=floorNo(pf);if(rideT>=0){float q=Clamp((rideT-.7f)/1.9f,0,1);sh=(int)(Mix(floorNo(rideFrom),floorNo(rideTo),q)+.5f);}dig(sh,1.92f,7.3f,.085f,.15f,-8.494f,{1,.55f,.05f});
      for(int i=0;i<6;i++){V3 q=btnPos(i);bool on=rideT>=0?BTN[i]==rideTo:BTN[i]==pf;put(f,CYL,tr(-8.496f,y+q.y,q.z)*rz(-1.5708f)*sc(.142f,.012f,.142f),on?V3{1,.55f,.05f}:V3{.35f,.36f,.38f},on?11:10);put(f,CYL,tr(-8.49f,y+q.y,q.z)*rz(-1.5708f)*sc(.120f,.018f,.120f),{.09f,.095f,.105f},10);dig(i+1,q.y,q.z,.036f,.064f,-8.471f,on?V3{1,.60f,.08f}:V3{.9f,.92f,.95f});}}}
  drawHinges();clocks();
#ifdef V2
  meSet();wxDraw();
#endif
  Cam c;if(namT>0){float u=5-namT;c={{-1.6f+u*.16f,-40+1.75f-u*.05f,6.6f+u*.12f},2.50f+u*.012f,-.20f,W>Ht?.95f:1.2f,W/Ht};}
  else if(camMode){c=secCam(camMode-1,W/Ht);if(c.as<1.3f)c.fov=1.35f;c.yaw+=jsin(gT*.25f)*(c.as<1.3f?.45f:camMode==3?.07f:.22f);}else{float fv=W>Ht?1.08f:1.25f;c={{pl.x,pl.y+(seatT>0?.98f:eyeH)+jsin(bob*8.7f)*.012f,pl.z},yaw,pitch,fv,W/Ht};
#ifdef V2
    if(drv){if(chase){V3 f={jsin(yaw),0,-jcos(yaw)};c.e=cp_-f*5.6f+V3{0,2.15f-pitch*2.f,0};c.pitch=pitch-.12f;}else{c.e=carW({-.36f,1.17f+(cShk>0?jsin(cShk*60)*.02f:0)+jsin(gT*23)*.0008f*cv*.1f,.0f});}}
#endif
    if(rideT>.8f&&rideT<2.5f)c.e.y+=jsin(gT*41)*.0016f;g_ty=jsin(fv/2)/jcos(fv/2);g_tx=g_ty*c.as;}
  if(dbC[5]>0){c.e={dbC[0],dbC[1],dbC[2]};c.yaw=dbC[3];c.pitch=dbC[4];c.fov=dbC[5];}

#ifdef V2
  if(!camMode&&namT<=0){if(evCam&&ev){c=evC_;if(W<Ht)c.fov*=1.2f;}else if(drv&&!chase){if(vty==1)c.e=carW({-.50f,1.72f,-1.33f});if(vty==2)c.e=carW({0,1.50f,.18f});c.pitch=pitch+cpit*.8f;}else if(drv&&vty==1)c.e=c.e-V3{jsin(yaw),0,-jcos(yaw)}*2.2f+V3{0,.8f,0};if(shakeT>0)c.yaw+=jsin(gT*37)*.03f*shakeT;static int fo=0;int fn=flipT>0;if(fn!=fo){fo=fn;uiFlip(fn);}}
#endif
  if(shotN>0&&namT<=0){shotI=shotQ[0];shotN--;for(int i=0;i<shotN;i++)shotQ[i]=shotQ[i+1];takeShot();}
  if(tv){int k=0;for(int i=0;i<8;i++)if(CF[i]==tf_){k=i;break;}Cam q=secCam(k,16/9.f);shadowPass(tf_,q.e,1);glTex(5,T2,glAtlas());glFbo(glTvFbo());glView(0,0,640,360);glMask(1);glColMask(1);glClr(0x4100);world(q,tf_,0,1,4);}
  shadowPass(vf,c.e,0);if(V2ON&&(vf==0||vf==6))shadowPass(vf,c.e,3);if(pre>=0){Cam q=c;q.e=q.e+off;shadowPass(pre,q.e,2);}
  glFbo(glSceneFbo());glView(0,0,W,Ht);glColMask(1);glMask(1);glClr(0x4100);glTex(5,T2,glTvTex());if(pre>=0){Cam q=c;q.e=q.e+off;world(q,pre,0,2,1);glMask(1);glClr(0x100);if(vf==6)doorMask(c);}world(c,vf,0,0,pre==6?2:0);glResolve();
  glDis(DEPTH);glDis(CULL);int bw=W/4,bh=Ht/4;glUse(pBl);glU1i(uBlT,6);glView(0,0,bw,bh);auto ps=[&](int dst,int tex,float x,float y,float z){glFbo(glBloomFbo(dst));glTex(6,T2,tex);glU4(uBlD,x,y,z,0);glDraw(TRI,0,3);};
  ps(0,glSceneTex(),1/W,1/Ht,1);for(int i=0;i<3;i++){float k=1+i*1.6f;ps(1,glBloomTex(0),k/bw,0,0);ps(0,glBloomTex(1),0,k/bh,0);}
  glFbo(0);glView(0,0,W,Ht);glUse(pC);glU1i(uCT,6);glU1i(uCT2,7);glU4(uCD,camMode,Ht,0,0);glTex(6,T2,glSceneTex());glTex(7,T2,glBloomTex(0));glDraw(TRI,0,3);}
