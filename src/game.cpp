// Hayalhanem Simülatörü - örnek sahne. Kütüphanesiz C++ -> WebAssembly + WebGL2
#include "world.h"
#include "shaders.h"
#define EX extern "C" __attribute__((visibility("default")))
extern "C"{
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
int glTvFbo();int glTvTex();int glLM(int i);int glProbe();int glAtlas();
void slotRect(int slot,float*out);
void uiSay(const char*who,const char*text);void uiChoice(int i,const char*);void uiEnd();void uiObj(const char*);void uiToast(const char*);void uiMsg(int g,const char*who,const char*text,int mine);void uiReply(int g,int i,const char*);void uiReplyClear(int g);
void uiGroup(int g,const char*name,int members);void uiMember(int g,const char*name,const char*role);void uiStat(int i,float v);void uiAct(const char*);void uiFade(const char*);void uiTask(int i,int on);void uiFinish(const char*);void uiRead(int page,int total);void uiTag(const char*name,const char*tag);void snd(int id,float vol,float pan);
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
struct Prog{int p,VP,Eye,Sun,Time,SM,Shadow,Env,Ba,Bb,Bc,Cube,Fy,Probe,Fl,LMt,Atlas,TV,F,R,U,B,Pal,Tr,Blink;};
static Prog pW,pI,pH,pS,pG;static int zW,zI,zH,zWv,zIv,zHv,zHb,pB,pBv,pBl,uBlT,uBlD,pC,uCT,uCT2,uCD;
static Prog load(const char*vs,const char*fs){Prog q;q.p=glProg(vs,HDR,COMMON,fs);
#define L(f,n) q.f=glLoc(q.p,n)
 L(VP,"uVP");L(Eye,"uEye");L(Sun,"uSun");L(Time,"uTime");L(SM,"uSM");L(Shadow,"uShadow");L(Env,"uEnv");L(Ba,"uBa");L(Bb,"uBb");L(Bc,"uBc");L(Cube,"uCube");L(Fy,"uFy");L(Probe,"uProbe");L(Fl,"uFl");L(LMt,"uLM");L(Atlas,"uAtlas");L(TV,"uTV");L(F,"uF");L(R,"uR");L(U,"uU");L(B,"uB[0]");L(Pal,"uPal[0]");L(Tr,"uTr");L(Blink,"uBlink");
 glUse(q.p);glU1i(q.Shadow,1);glU1i(q.Env,2);glU1i(q.Probe,3);glU1i(q.LMt,0);glU1i(q.Atlas,4);glU1i(q.TV,5);return q;}
// ---- sabit ağ ----
struct SV{float p[3],n[3],uv[4],c[4];};
static SV sv[2200*132];static int nsv=0,roomFirst[5];static int vaoW;
struct Slot{float r[4];};static Slot slots[16];
static V3 fnorm(int f){V3 n={0,0,0};ax(n,f/2)=(f&1)?1:-1;return n;}
static void emitBox(const Box&b){float bev=b.bev;V3 s=b.b-b.a;float mn=Min(s.x,Min(s.y,s.z));if(bev>mn*.45f)bev=mn*.45f;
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
struct IV{float p[3],n[3];};static IV iv[6000];static int niv;struct Shape{int vao,n,ib;};static Shape shp[4];
struct Inst{float r[12];float c[4];};static Inst ins[4][2][400];static int nin[4][2]; // [şekil][kat]
enum{CYL,SPH,LEAF,CUP};
static void put(int fl,int s,const M&m,V3 c,int mat){Inst&i=ins[s][fl][nin[s][fl]<399?nin[s][fl]++:399];for(int k=0;k<12;k++)i.r[k]=m.m[k];i.c[0]=c.x;i.c[1]=c.y;i.c[2]=c.z;i.c[3]=mat;}
static void lathe(const float*r,const float*y,int n,int seg){for(int i=0;i<n-1;i++){float dr=r[i+1]-r[i],dy=y[i+1]-y[i],l=Sqrt(dr*dr+dy*dy)+1e-6f;for(int s=0;s<seg;s++){float a=6.28319f*s/seg,b=6.28319f*(s+1)/seg;float ca=jcos(a),sa=jsin(a),cb=jcos(b),sb=jsin(b);
    IV v[4]={{{r[i]*ca,y[i],r[i]*sa},{ca*dy/l,-dr/l,sa*dy/l}},{{r[i]*cb,y[i],r[i]*sb},{cb*dy/l,-dr/l,sb*dy/l}},{{r[i+1]*ca,y[i+1],r[i+1]*sa},{ca*dy/l,-dr/l,sa*dy/l}},{{r[i+1]*cb,y[i+1],r[i+1]*sb},{cb*dy/l,-dr/l,sb*dy/l}}};
    int o[6]={0,2,1,1,2,3};for(int k:o)iv[niv++]=v[k];}}}
static void mkShape(int s){Shape&q=shp[s];q.n=niv;q.vao=glVao();glBindVao(q.vao);int b=glBuf();glBind(AB,b);glData(AB,iv,niv*sizeof(IV),STAT);glAttr(0,3,FLT,0,24,0,0);glAttr(1,3,FLT,0,24,12,0);q.ib=glBuf();glBind(AB,q.ib);for(int i=0;i<4;i++)glAttr(2+i,4,FLT,0,64,i*16,1);niv=0;}
static void shapes(){{float r[]={0,.5f,.5f,0},y[]={0,0,1,1};lathe(r,y,4,24);mkShape(CYL);}
  {float r[15],y[15];for(int i=0;i<15;i++){float a=3.14159f*i/14;r[i]=.5f*jsin(a);y[i]=-.5f*jcos(a);}for(int i=0;i<14;i++)lathe(r+i,y+i,2,16);for(int i=0;i<niv;i++)for(int k=0;k<3;k++)iv[i].n[k]=iv[i].p[k]*2;mkShape(SPH);}
  {for(int i=0;i<6;i++){float a=i/6.f,b=(i+1)/6.f;auto w=[](float t){return .5f*jsin(3.14159f*jpow(t,.7f));};auto h=[](float t){return t*.9f-t*t*.5f;};V3 p[4]={{-w(a),h(a),-a},{w(a),h(a),-a},{-w(b),h(b),-b},{w(b),h(b),-b}};int o[6]={0,1,2,1,3,2};V3 n=norm(cross(p[1]-p[0],p[2]-p[0]));for(int k:o)iv[niv++]={{p[k].x,p[k].y,p[k].z},{n.x,n.y,n.z}};}mkShape(LEAF);}
  {float r[]={0,.30f,.42f,.36f,.34f,.46f,.50f},y[]={0,0,.18f,.45f,.6f,.88f,1};lathe(r,y,7,16);mkShape(CUP);}}
static void tea(int f,V3 p,float s=1){put(f,CYL,tr(p)*sc(.10f*s,.006f,.10f*s),{.75f,.73f,.70f},2);put(f,CUP,tr(p+V3{0,.006f,0})*sc(.056f*s,.075f*s,.056f*s),{.33f,.045f,.012f},2);put(f,CYL,tr(p+V3{0,.066f*s,0})*sc(.052f*s,.018f*s,.052f*s),{.62f,.60f,.56f},2);}
static void plant(int f,float x,float z,float s,u32 sd){float y=f?F3:0;float r[]={0};(void)r;put(f,CYL,tr(x,y,z)*sc(.36f*s,.34f*s,.36f*s),{.70f,.68f,.63f},0);put(f,CYL,tr(x,y+.33f*s,z)*sc(.32f*s,.012f,.32f*s),{.05f,.03f,.02f},5);
  for(int i=0;i<22;i++){sd=sd*1664525u+1013904223u;float a=i*2.399f,t=(sd>>8&255)/255.f,l=(.55f+.45f*t)*s;float tilt=.35f+(i/22.f)*.9f;put(f,LEAF,tr(x,y+(.36f+.35f*(1-i/22.f))*s,z)*ry(a)*rx(1.35f-tilt)*sc(.17f*s,l*.9f,l),{.05f+.05f*t,.17f+.09f*t,.045f},4);}}
static void props(){plant(0,6.4f,.75f,1.1f,5);plant(0,.55f,5.4f,.9f,77);plant(0,-.5f,.6f,1,9);plant(0,6.5f,7.3f,1.1f,21);plant(1,-6.4f,1.0f,1.25f,3);plant(1,.35f,8.5f,1,14);plant(1,6.5f,.7f,1.1f,55);
  tea(0,{3.75f,.75f,1.95f});put(0,CYL,tr(5.05f,.75f,1.5f)*sc(.08f,.11f,.08f),{.05f,.05f,.055f},0);for(int i=0;i<4;i++)put(0,CYL,tr(5.03f+.012f*i,.80f,1.49f+.01f*(i&1))*rz(.12f*(i-1.5f))*sc(.008f,.16f,.008f),i&1?V3{.5f,.08f,.05f}:V3{.05f,.12f,.4f},0);
  // stüdyo: ışık ve kamera
  {M b=tr(-4.95f,0,1.05f);put(0,CYL,b*sc(.03f,1.9f,.03f),BLACK,0);for(int i=0;i<3;i++)put(0,CYL,b*ry(i*2.094f)*tr(0,.45f,0)*rx(2.5f)*sc(.02f,.56f,.02f),BLACK,0);put(0,CYL,b*tr(0,1.85f,0)*ry(-.9f)*rx(-1.9f)*sc(.62f,.03f,.62f),{1,.93f,.82f},3);
   M c=tr(-4.95f,0,4.55f);for(int i=0;i<3;i++)put(0,CYL,c*ry(i*2.094f)*tr(0,1.2f,0)*rx(2.82f)*sc(.025f,1.26f,.025f),BLACK,0);put(0,SPH,c*tr(0,1.3f,0)*sc(.16f,.15f,.2f),BLACK,0);put(0,CYL,c*tr(0,1.3f,0)*ry(-1.0f)*rx(-1.5708f)*sc(.08f,.2f,.08f),{.05f,.05f,.06f},2);}
  // çay tarafı
  {V3 s={5.9f,F3+1.03f,7.35f};V3 br={.72f,.45f,.16f};put(1,CYL,tr(s)*sc(.24f,.04f,.24f),br,1);put(1,CYL,tr(s+V3{0,.04f,0})*sc(.10f,.10f,.10f),br,1);put(1,SPH,tr(s+V3{0,.32f,0})*sc(.30f,.42f,.30f),br,1);put(1,CYL,tr(s+V3{0,.50f,0})*sc(.16f,.05f,.16f),br,1);put(1,SPH,tr(s+V3{0,.63f,0})*sc(.19f,.16f,.19f),{.8f,.78f,.74f},2);put(1,CYL,tr(s+V3{0,.70f,0})*sc(.03f,.04f,.03f),br,1);put(1,CYL,tr(s+V3{0,.24f,-.13f})*rx(-1.5708f)*sc(.025f,.09f,.025f),br,1);for(int k=-1;k<2;k+=2)put(1,SPH,tr(s+V3{k*.17f,.36f,0})*sc(.03f,.10f,.05f),WAL,0);}
  for(int i=0;i<9;i++)tea(1,{4.0f+(i%5)*.13f,F3+1.03f,7.25f+(i/5)*.15f});
  for(int r=0;r<2;r++)for(int i=0;i<14;i++){float x=3.65f+i*.2f;if(r)put(1,CUP,tr(x,F3+1.45f+.40f,8.8f)*sc(.075f,.10f,.075f),{.66f,.66f,.63f},2);else put(1,CYL,tr(x,F3+1.45f,8.8f)*sc(.11f,.14f+.03f*(i%3),.11f),i%3?V3{.55f,.18f,.08f}:V3{.12f,.24f,.2f},0);}
  tea(1,{-3.85f,F3+.40f,2.8f});tea(1,{-3.3f,F3+.40f,2.75f});tea(1,{-3.6f,F3+.40f,3.05f});tea(1,{3.25f,F3+.74f,4.55f});tea(1,{3.6f,F3+.74f,4.7f});
  put(1,CYL,tr(-3.0f,F3+1.07f,7.45f)*sc(.12f,.2f,.12f),{.13f,.26f,.21f},2);for(int i=0;i<7;i++)put(1,SPH,tr(-3.0f+.07f*jcos(i*2.4f),F3+1.36f+.03f*(i%3),7.45f+.07f*jsin(i*2.4f))*sc(.08f,.07f,.08f),i%2?V3{.7f,.62f,.5f}:V3{.55f,.12f,.12f},5);}
static int baseIn[4][2];
// ---- insan ağı: SDF -> yüzey ağı ----
struct HV{float p[3],n[3],b[4],x[4];};static HV hv[90000];static u32 hi[520000];static int nhv,nhi,vaoH;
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
  float hs=smax(s-Mix(.0035f,.0105f,Clamp((p.y-1.60f)/.10f,0,1)),h,.010f);d=smin(d,hs,.004f);float bs=smax(s-.0065f,b,.008f);d=smin(d,bs,.004f);return d;}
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
static void mkHuman(){surf({-.36f,-.01f,-.20f},.0095f,77,162,37,bodySDF,false);surf({-.105f,1.425f,-.13f},.0036f,59,100,72,[](V3 p){return headSDF(p);},true);
  vaoH=glVao();glBindVao(vaoH);int b=glBuf();glBind(AB,b);glData(AB,hv,nhv*sizeof(HV),STAT);glAttr(0,3,FLT,0,56,0,0);glAttr(1,3,FLT,0,56,12,0);glAttr(2,4,FLT,0,56,24,0);glAttr(3,4,FLT,0,56,40,0);int e=glBuf();glBind(EB,e);glData(EB,hi,nhi*4,STAT);}
// ---- kişiler ----
enum Pose{STAND,SIT,TYPE,WALK};
struct Person{const char*name;int fl;V3 p;float yaw;int pose;float h;V3 skin,shirt,pants,hair;float beard;int cap,vest;float vestc;float ph,walk,look;bool on;V3 path[8];int np,ip;int endPose;float endYaw;float seat;float B[56*3];float blend;};
static Person ppl[16];static int nP=0;
static const char*NAMES[]={"Yusuf Karaca","Emir Taşkın","Halil Sönmez","Bera Aydın","Mert Özgül","İsa Korkut","Talha Demirel","Furkan Yalçın","Hamza Uysal","Enes Bozdağ","Kerem Altun","Salih Ergin","Ömer Tuna","Yasin Kaplan","Bilal Çetin","Harun Şimşek"};
static float rf(){return jrnd();}
static int add(int fl,float x,float z,float yaw,int pose,float seat=.46f){Person&q=ppl[nP];q=Person{};q.name=NAMES[nP];q.fl=fl;q.p={x,fl?F3:0,z};q.yaw=yaw;q.pose=pose;q.seat=seat;q.on=true;q.h=.96f+.08f*rf();
  static const V3 sk[4]={{.62f,.39f,.27f},{.54f,.32f,.21f},{.68f,.45f,.33f},{.47f,.27f,.17f}},sh[8]={{.62f,.64f,.66f},{.10f,.17f,.28f},{.30f,.36f,.30f},{.52f,.46f,.36f},{.07f,.08f,.09f},{.33f,.12f,.10f},{.38f,.46f,.56f},{.20f,.20f,.21f}},pa[4]={{.04f,.05f,.075f},{.16f,.13f,.09f},{.035f,.035f,.04f},{.10f,.11f,.12f}},ha[3]={{.018f,.012f,.009f},{.045f,.025f,.014f},{.012f,.011f,.011f}};
  q.skin=sk[nP*7%4];q.shirt=sh[nP*3%8];q.pants=pa[nP*5%4];q.hair=ha[nP%3];q.beard=(nP%3==1)?.25f:1.f;q.cap=nP%5==2;q.vest=nP%3==0;q.vestc=.035f;q.ph=rf()*9;return nP++;}
static float gT=0;
static void pose(Person&q){float t=gT+q.ph;V3 r[13]={};float br=jsin(t*1.5f)*.012f;V3 root={0,0,0};int ps=q.pose;
  r[HEA].x=jsin(t*.43f)*.04f;r[HEA].y=q.look+jsin(t*.31f)*.10f;r[CHE].x=br;float in=.10f;
  if(ps==STAND){r[UL].z=in*.75f;r[UR].z=-in*.75f;r[FL_].x=.22f;r[FR_].x=.22f;r[UL].x=-.04f+br;r[UR].x=-.04f+br;r[TL].z=-.03f;r[TR_].z=.03f;r[PEL].y=jsin(t*.3f)*.04f;}
  if(ps==SIT||ps==TYPE){root.y=q.seat+.085f-.95f*1.f;r[TL].x=r[TR_].x=1.48f;r[SL].x=r[SR].x=-1.46f;r[TL].z=-.07f;r[TR_].z=.07f;r[PEL].x=-.0f;
    if(ps==TYPE){r[CHE].x=-.10f+br;float k=jsin(t*9)*.02f,l=jsin(t*7.3f+1)*.02f;r[UL].x=r[UR].x=.62f;r[UL].z=.16f;r[UR].z=-.16f;r[FL_].x=.86f+k;r[FR_].x=.86f+l;r[FL_].z=.22f;r[FR_].z=-.22f;r[HEA].x-=.02f;}
    else{r[CHE].x=.05f+br;r[UL].x=r[UR].x=.38f;r[UL].z=.10f;r[UR].z=-.10f;r[FL_].x=.80f;r[FR_].x=.80f;r[FL_].z=.28f;r[FR_].z=-.28f;}}
  if(ps==WALK){float a=q.walk*6.28f,s=jsin(a);r[TL].x=s*.50f;r[TR_].x=-s*.50f;r[SL].x=-Max(0,jsin(a+1.9f)*-1)*.95f-.08f;r[SR].x=-Max(0,jsin(a+1.9f))*.95f-.08f;r[UL].x=-s*.38f;r[UR].x=s*.38f;r[FL_].x=.32f;r[FR_].x=.32f;r[UL].z=.06f;r[UR].z=-.06f;r[CHE].y=s*.07f;r[PEL].y=-s*.05f;r[CHE].x=-.05f;root.y=-.022f+Abs(jcos(a))*.022f;}
  M g[13];M base=tr(q.p)*ry(q.yaw)*sc(q.h,q.h,q.h);if(ps==SIT||ps==TYPE)root.y=(q.seat+.085f)/q.h-.95f;
  for(int i=0;i<13;i++){M l=(PAR[i]<0?tr(J[i]+root):tr(J[i]-J[PAR[i]]))*rz(r[i].z)*ry(r[i].y)*rx(r[i].x);g[i]=PAR[i]<0?base*l:g[PAR[i]]*l;M s=g[i]*tr(J[i]*-1);for(int k=0;k<12;k++)q.B[i*12+k]=s.m[k];}}
static void go(Person&q,const V3*p,int n,int endPose,float endYaw){q.np=n;q.ip=0;for(int i=0;i<n;i++)q.path[i]=p[i];q.pose=WALK;q.endPose=endPose;q.endYaw=endYaw;}
static float adiff(float a,float b){float d=a-b;while(d>3.14159f)d-=6.28318f;while(d<-3.14159f)d+=6.28318f;return d;}
// ---- oyuncu ve durum ----
static V3 pl={1.7f,0,4.6f};static int pf=0;static float yaw=.75f,pitch=-.07f,mvx,mvy,bob,stepAcc,vx,vz;static int camMode=0;static float camT=0;
static float W=1280,Ht=800;
static int phase=-1,pages=0,guest=0,ceza=0;static float pT=0,wT=0;static int leader,recep,lonely,seatIka,server,smLead,talking=-1,dlg=0;static bool camSeen=false,comforted=false,tabOpen=false,leaderBusy=false;
static float subs=5500000,st[4]={.68f,.62f,.55f,.71f};static int near=-1;static float eleT=0;
static int srvStage=0;static float srvT=0;static bool trayCup=true;
static bool hitB(float x,float z,float r){float fy=pf?F3:0;for(int i=0;i<nBox;i++){Box&b=boxes[i];if(!b.solid||(b.room==3)!=(pf==1))continue;if(b.a.y-fy>1.5f)continue;if(x+r>b.a.x&&x-r<b.b.x&&z+r>b.a.z&&z-r<b.b.z)return true;}return false;}
static void stats(){for(int i=0;i<4;i++)uiStat(i+1,st[i]);uiStat(0,subs);}
static void bump(int i,float d){st[i]=Clamp(st[i]+d,0,1);stats();}
enum{G_ANA,G_IKA,G_SM,G_IL,G_IC,G_KA};
static void story(){ // sahne kurulumu
  nP=0;recep=add(1,-2.4f,8.25f,0,STAND);
  seatIka=add(1,-3.0f,1.42f,3.14159f,SIT,.43f);
  add(1,-4.15f,4.32f,0,SIT,.43f);add(1,-3.5f,4.32f,0,SIT,.43f);add(1,-4.15f,1.42f,3.14159f,SIT,.43f); // 3 misafir
  lonely=add(1,6.22f,1.9f,-1.5708f,SIT,.45f);ppl[lonely].look=-.5f;ppl[lonely].beard=0;ppl[lonely].vest=0;ppl[lonely].cap=0;ppl[lonely].shirt={.28f,.30f,.33f};
  leader=add(1,-.3f,4.6f,-1.2f,STAND);ppl[leader].vest=1;ppl[leader].shirt={.62f,.64f,.66f};
  server=add(1,4.6f,7.98f,0,STAND);ppl[server].shirt={.62f,.62f,.60f};ppl[server].vest=1;ppl[server].vestc=.10f;
  smLead=add(0,-1.9f,2.10f,3.14159f,TYPE,.50f);add(0,-3.5f,2.10f,3.14159f,TYPE,.50f);add(0,-3.5f,4.32f,0,TYPE,.50f);
  static const char*gn[]={"Ana Grup","İKA Ekibi","Sosyal Medya","İletişim","İçeri Ekibi","Kampüs Grubu"};static const int gc[]={7,4,5,4,8,5};for(int i=0;i<6;i++)uiGroup(i,gn[i],gc[i]);
  uiMsg(G_IC,"Harun Şimşek","Yatsıdan sonra 2. katın çarşafları değişecek abi.",0);uiMsg(G_IL,"Ömer Tuna","Bugün 34 arama yapıldı, 6 yeni düzenli destekçi var.",0);uiMsg(G_KA,"Bilal Çetin","Üniversitedeki stant izni çıktı elhamdülillah.",0);uiMsg(G_SM,ppl[smLead].name,"Yeni video kurguda, akşama hazır olur inşallah.",0);uiMsg(G_IKA,ppl[recep].name,"3. kat açık, çay demlendi.",0);
  stats();uiObj("Masana geç, sabah okumasını yap (20 sayfa)");}
static void talkTo(int i){talking=i;dlg=0;Person&q=ppl[i];
  if(i==leader&&phase==4){uiSay(q.name,"Selamün aleyküm abi, beni çağırmışsın. Buyur?");uiChoice(0,"Köşedeki genç malumatta yoktu, neden?");uiChoice(1,"Üç kişi yazdın, kamerada dört kişi gördüm.");uiEnd();}
  else if(i==lonely&&!comforted){uiSay(q.name,"Selamün aleyküm abi... Ben videolardan gördüm geldim. Kimseyi tanımıyorum, rahatsız etmek istemedim.");uiChoice(0,"Hoş geldin kardeşim. Bir çay içelim, derdini dinleyeyim.");uiChoice(1,"Seni ekibimizle tanıştırayım, yalnız kalma.");uiEnd();}
  else if(i==lonely){uiSay(q.name,"Allah razı olsun abi, iyi ki gelmişim.");uiChoice(9,"Eyvallah kardeşim");uiEnd();}
  else if(i==smLead){uiSay(q.name,phase>=6?"Abi mesajımı gördün mü? Kerem hakkında Ana Grup'a yazdım.":"Kapak hazır abi. Asosyal üç kısa video çıkardı, akşam yayına giriyoruz inşallah.");uiChoice(9,"Allah kolaylık versin");uiEnd();}
  else if(i==server){uiSay(q.name,"Çay taze abi, misafirlere yetiştiriyorum.");uiChoice(9,"Eline sağlık");uiEnd();}
  else{static const char*l[]={"Aleyküm selam abi, buyur.","Hoş geldin abi, seni görmek güzel.","Her şey yolunda elhamdülillah abi."};uiSay(q.name,l[i%3]);uiChoice(9,"Kolay gelsin");uiEnd();}}
static void sendLeaderBack(){Person&q=ppl[leader];V3 p[]={{1.2f,0,5.2f},{1.2f,0,7.2f},{-6.3f,0,7.3f}};go(q,p,3,STAND,-1.57f);leaderBusy=true;}
EX void choose(int c){if(talking<0)return;int i=talking;Person&q=ppl[i];
  if(c==9){talking=-1;uiSay("","");return;}
  if(i==leader&&phase==4){
    if(dlg==0){dlg=1;uiSay(q.name,"Haklısın abi, gözden kaçırmışız. Kalabalık ona bakınca yalnız geleni fark etmedik. Nasıl yapalım?");uiChoice(0,"Bundan sonra her gelen yazılsın, yalnız gelene ilk siz gidin.");uiChoice(1,"Gruptan herkese uyarı yazacağım.");uiChoice(2,"Bu görevi bir süre başkasına vereceğim.");uiEnd();return;}
    if(dlg==1){dlg=2;if(c==0){bump(0,.06f);bump(1,.05f);uiSay(q.name,"Baş üstüne abi. Hemen iniyorum, yanına ben oturacağım.");}
      if(c==1){bump(0,-.06f);bump(1,.07f);uiMsg(G_IKA,"Ofis 1","Arkadaşlar, gelen her misafir malumata yazılacak. Yalnız oturan kimse kalmasın.",1);uiMsg(G_IKA,q.name,"Tamam abi.",0);uiSay(q.name,"Tamam abi... Keşke önce bana söyleseydin, ama haklısın.");}
      if(c==2){bump(0,-.10f);bump(1,.03f);uiMsg(G_IKA,"Ofis 1","İKA sorumluluğuna bir süre Yusuf bakacak.",1);uiMsg(G_IKA,NAMES[0],"Allah mahcup etmesin abi.",0);uiSay(q.name,"Sen nasıl uygun görürsen abi. Yusuf'a devrederim.");}
      uiChoice(8,"Allah razı olsun, selametle");uiEnd();return;}
    talking=-1;uiSay("","");phase=5;pT=0;sendLeaderBack();uiTask(2,1);uiObj("Sorumlu 3. kata iniyor, kameradan takip edebilirsin");return;}
  if(i==lonely&&!comforted){if(dlg==0){dlg=1;uiSay(q.name,c==0?"Uzun zamandır içim daralıyor abi. Burada oturmak bile iyi geldi. Yine gelebilir miyim?":"Olur abi, sevinirim. Tek başıma çekinmiştim.");uiChoice(0,"Kapımız her zaman açık. Cumartesi sohbetine de bekleriz.");uiEnd();return;}
    comforted=true;bump(0,.05f);bump(3,.02f);talking=-1;uiSay("","");uiToast("Muhabbet arttı");return;}
  talking=-1;uiSay("","");}
// Sabah okuması: 20 sayfa bitmeden işlere geçilmez
EX void readPage(){if(phase!=-1)return;pages++;uiRead(pages,20);if(pages>=20){phase=0;pT=0;bump(0,.02f);bump(1,.02f);uiToast("Okuma bitti, Allah kabul etsin. İşlere geçebilirsin.");uiObj("Tableti aç, Ana Grup'a düşecek malumatı bekle");}}
static const char*TAGS[3]={"Çok mübarek","Lütfü","Gelecek vaad ediyor"};
static void askGuest(){static const char*t[3]={"hizmet planını konuşuyorduk, konuyu dönüp dolaşıp sağ elle yemek yemeye getirdi. Sanki bütün mesele oymuş gibi yarım saat bırakmadı.","stüdyoyu görünce hayran kaldı, 'abi efsanesiniz' deyip durdu. Ne anlattıysak başka yere çekti, alakasız şeyler söyledi.","Risale okumak istiyor. Ders videolarının hepsini dinlemiş, not bile tutmuş. Sorduğu sorular yerindeydi."};
  static char b[400];int n=0;auto a=[&](const char*q){while(*q&&n<398)b[n++]=*q++;b[n]=0;};a(guest==0?"Abi misafirleri listeye yazıyoruz. ":"Sıradaki: ");a(ppl[2+guest].name);a(": ");a(t[guest]);a(" Nasıl yazalım?");
  uiMsg(G_IKA,ppl[seatIka].name,b,0);for(int i=0;i<3;i++)uiReply(G_IKA,i,TAGS[i]);snd(0,.7f,0);uiObj("İKA Ekibi: misafiri nasıl yazacaklarını söyle");}
EX void reply(int g,int c){
  if(g==G_IKA&&phase==71){uiReplyClear(g);uiMsg(g,"Ofis 1",TAGS[c],1);uiTag(ppl[2+guest].name,TAGS[c]);
    static const char*ok[3]={"Aynen abi, çok mübarek. Büyük meseleyi yavaş yavaş anlatırız.","Lütfü bu ya. Tamam abi, çayını içirir uğurlarız.","Ben de öyle düşündüm abi. Derslere yazıyorum, yanına birini veriyorum."};
    if(c==guest){bump(1,.02f);uiMsg(g,ppl[seatIka].name,ok[c],0);}else{bump(1,-.01f);uiMsg(g,ppl[seatIka].name,"Emin misin abi? Bana öyle gelmedi ama sen bilirsin, yazıyorum.",0);}
    phase=72;pT=0;return;}
  if(g==G_ANA&&phase==74){uiReplyClear(g);static const char*r[]={"Otopark cezası. Ödevini bitirmeden Hayalhanem'e girmeyecek.","Bir gün daha süre verin. Yapmazsa otopark.","Bana gelsin, önce bir konuşalım."};uiMsg(g,"Ofis 1",r[c],1);ceza=c;
    if(c==0){ppl[9].on=false;uiTag(ppl[9].name,"Otoparkta");bump(1,.03f);bump(0,-.02f);uiMsg(g,ppl[smLead].name,"Tamam abi, defterini alıp otoparka indi.",0);}
    if(c==1){uiTag(ppl[9].name,"Son şans");bump(0,.02f);bump(1,-.02f);uiMsg(g,ppl[smLead].name,"Tamam abi, yarına kadar vakti var dedim.",0);}
    if(c==2){uiTag(ppl[9].name,"Görüşülecek");bump(0,.04f);uiMsg(g,ppl[smLead].name,"İyi olur abi. Bir derdi var gibi, bana söylemedi.",0);}
    uiObj(c==0?"Sosyal Medya'daki masası boş, bitirince dönecek":"Kararın iletildi");phase=75;pT=0;return;}
  if(g==G_ANA&&phase==1){static const char*r[]={"Allah razı olsun. Tam olarak kaç kişiler?","Hoş gelmişler. İkramda kusur etmeyin.","👍"};uiReplyClear(g);uiMsg(g,"Ofis 1",r[c],1);phase=2;pT=0;uiTask(0,1);if(c==1)bump(0,.02f);}
  else if(g==G_ANA&&phase==6){uiReplyClear(g);static const char*r[]={"Uygundur, Kerem'i ekliyorum.","Biraz daha izleyelim, istikrarına bakalım.","Önce bir de İKA'da görev alsın, sonra konuşalım."};uiMsg(g,"Ofis 1",r[c],1);if(c==0){uiMember(g,"Kerem Altun","Asosyal");uiMsg(g,"Kerem Altun","Selamün aleyküm, Allah mahcup etmesin.",0);bump(1,.05f);bump(0,.02f);}else bump(0,.01f);phase=7;pT=0;uiTask(3,1);}}
EX void callLeader(){if(phase==3){phase=35;pT=0;ppl[leader].on=false;uiToast("Sorumlu yukarı çağrıldı");uiObj("Ofis 1'de sorumluyu bekle");uiReplyClear(G_IKA);}else uiToast(phase<3?"Önce malumatı ve kamerayı kontrol et":"Sorumlu zaten görevde");}
EX void setCam(int c){camMode=c;camT=0;}
EX void setTab(int o){tabOpen=o;}
EX void act(){if(talking>=0||eleT>0)return;if(near==101){uiRead(pages,20);return;}if(near==100){eleT=1.6f;uiFade(pf?"5. Kat":"3. Kat");snd(3,.6f,0);}else if(near>=0)talkTo(near);}
EX void move(float x,float y){mvx=x;mvy=y;}
EX void look(float dx,float dy){yaw+=dx;pitch=Clamp(pitch-dy,-1.35f,1.35f);}
EX void debugAt(float x,float z,float y,float p,int f){pl={x,f?F3:0,z};yaw=y;pitch=p;pf=f;}
static void upd(float);EX void sim(float dt){upd(dt);}
EX int info(int k){return k==0?phase:k==1?near:k==2?talking:k==3?nhv:k==4?nBox:(int)(ppl[leader].p.x*100);}
static void updPeople(float dt){
  for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on)continue;if(q.pose==WALK){V3 d=q.path[q.ip]-q.p;d.y=0;float l=len(d);float sp=1.35f;if(l<.06f){if(++q.ip>=q.np){q.pose=q.endPose;q.yaw=q.endYaw;continue;}}else{float ty=jatan2(d.x,-d.z);q.yaw+=Clamp(adiff(ty,q.yaw),-dt*5,dt*5);float s=Min(sp*dt,l);q.p=q.p+d*(s/l);q.walk+=s/1.38f;}}
    // oyuncuya bakış
    float tl=0;if(q.fl==pf&&!camMode){V3 d=pl-q.p;d.y=0;if(len(d)<2.6f&&q.pose!=TYPE){float a=adiff(jatan2(d.x,-d.z),q.yaw);if(Abs(a)<1.5f)tl=Clamp(a,-1.0f,1.0f);}if(i==talking)tl=Clamp(adiff(jatan2(d.x,-d.z),q.yaw),-1.1f,1.1f);}
    if(i==lonely&&tl==0)tl=-.45f;q.look+=(tl-q.look)*Min(1,dt*4);
    if(i==talking&&q.pose==STAND){V3 d=pl-q.p;q.yaw+=adiff(jatan2(d.x,-d.z),q.yaw)*Min(1,dt*3);}}
  // çaycı: tezgah <-> misafirler
  Person&s=ppl[server];if(s.pose!=WALK&&talking!=server){srvT+=dt;if(srvT>(srvStage==0?5:4)){srvT=0;bool toL=phase>=5&&(srvStage==0)&&((int)(gT/20)&1);if(srvStage==0){if(toL){V3 p[]={{2.9f,F3,8.0f},{2.8f,F3,5.8f},{4.6f,F3,3.4f},{5.2f,F3,2.75f}};go(s,p,4,STAND,.7f);}else{V3 p[]={{2.9f,F3,8.0f},{2.5f,F3,6.0f},{.3f,F3,3.4f},{-2.2f,F3,2.9f}};go(s,p,4,STAND,-1.57f);}srvStage=toL?2:1;}
      else{if(srvStage==2){V3 p[]={{4.6f,F3,3.4f},{2.8f,F3,5.8f},{2.9f,F3,8.0f},{4.6f,F3,7.98f}};go(s,p,4,STAND,0);}else{V3 p[]={{.3f,F3,3.4f},{2.5f,F3,6.0f},{2.9f,F3,8.0f},{4.6f,F3,7.98f}};go(s,p,4,STAND,0);}srvStage=0;}}}}
static void updStory(float dt){pT+=dt;Person&L=ppl[leader];
  if(phase==0&&pT>5){uiMsg(G_ANA,L.name,"Selamün aleyküm abi. 3. kata Konya'dan 3 misafir geldi, ilgileniyoruz. Halleri iyi, akşam kalmak isterler.",0);uiReply(G_ANA,0,"Allah razı olsun. Tam olarak kaç kişiler?");uiReply(G_ANA,1,"Hoş gelmişler. İkramda kusur etmeyin.");uiReply(G_ANA,2,"👍");uiObj("Ana Grup'taki malumata cevap ver");snd(0,.7f,0);phase=1;pT=0;}
  if(phase==2&&pT>2.2f){uiMsg(G_ANA,L.name,"3 kişi abi, çayları içiliyor.",0);snd(0,.7f,0);uiObj("Malumat doğru mu? Tabletten 3. kat kamerasına bak");phase=25;pT=0;}
  if(phase==25&&((camMode&&camT>5)||(pf==1&&pl.x>2&&pl.z<5))){uiTask(1,1);uiToast("Köşede tek başına oturan biri var. Malumatta yazmıyordu.");uiObj("Tablette Ekip'ten İKA sorumlusunu ofise çağır");phase=3;pT=0;}
  if(phase==35&&pT>4){L.on=true;L.fl=0;L.p={-6.3f,0,7.3f};L.yaw=1.57f;V3 p[]={{1.2f,0,7.2f},{1.2f,0,5.2f},{2.6f,0,4.6f}};go(L,p,3,STAND,.6f);snd(3,.5f,-.4f);phase=36;}
  if(phase==36&&L.pose!=WALK){phase=4;uiObj("Sorumluyla konuş");}
  if(phase==5&&leaderBusy&&L.pose!=WALK){L.on=false;if(wT==0)wT=.01f;}
  if(wT>0){wT+=dt;if(wT>4){wT=0;leaderBusy=false;L.on=true;L.fl=1;L.p={-6.2f,F3,7.3f};V3 p[]={{-4.6f,F3,6.2f},{.5f,F3,4.4f},{3.9f,F3,3.0f},{4.98f,F3,2.35f}};go(L,p,4,STAND,.0f);L.endYaw=1.3f;pT=0;}}
  if(phase==5&&!leaderBusy&&L.pose!=WALK&&L.fl==1){phase=55;pT=0;uiMsg(G_ANA,L.name,comforted?"Abi yanına oturdum. Sen de konuşmuşsun, çok memnun. Bu akşam bizimle kalıyor.":"Abi köşedeki kardeşin yanındayım. Videolardan gelmiş, uzun zamandır içi daralıyormuş. Bu akşam bizimle kalıyor.",0);snd(0,.7f,0);bump(0,.04f);uiToast("Ana Grup: yeni malumat");}
  if(phase==55&&pT>6){phase=6;pT=0;uiMsg(G_ANA,ppl[smLead].name,"Abi bir tavsiyem var: Asosyal'den Kerem altı aydır görevini hiç aksatmadı. Ana Grup'a alınmasını uygun görür müsün?",0);uiReply(G_ANA,0,"Uygundur, Kerem'i ekliyorum.");uiReply(G_ANA,1,"Biraz daha izleyelim, istikrarına bakalım.");uiReply(G_ANA,2,"Önce bir de İKA'da görev alsın, sonra konuşalım.");uiObj("Ana Grup: Kerem için kararını ver");snd(0,.7f,0);}
  if((phase==7&&pT>4)||(phase==72&&pT>3&&guest<2)){if(phase==72)guest++;phase=71;askGuest();}
  if(phase==72&&pT>4&&guest>=2){phase=74;pT=0;static char b[200];int n=0;auto a=[&](const char*q){while(*q&&n<198)b[n++]=*q++;b[n]=0;};a("Abi ");a(ppl[9].name);a(" patladı valla. Ödevi üst üste yapmadı. Ne yapalım?");uiMsg(G_ANA,ppl[smLead].name,b,0);uiReply(G_ANA,0,"Otopark cezası. Ödevini bitirmeden Hayalhanem'e girmeyecek.");uiReply(G_ANA,1,"Bir gün daha süre verin. Yapmazsa otopark.");uiReply(G_ANA,2,"Bana gelsin, önce bir konuşalım.");uiObj("Ana Grup: ödevini yapmayan için karar ver");snd(0,.7f,0);}
  if(phase==75&&pT>(ceza==0?14:6)){if(ceza==0){ppl[9].on=true;uiTag(ppl[9].name,"Ödevini bitirdi");uiMsg(G_ANA,ppl[9].name,"Abi ödevi bitirdim, otoparktan çıktım. Hakkını helal et, bir daha aksatmam.",0);snd(0,.7f,0);}phase=8;uiObj("Serbestsin: katları gez, kişilerle konuş");uiFinish("");}
  float o=subs;subs+=dt*(5+st[1]*6);if((int)(o/10)!=(int)(subs/10))uiStat(0,subs);}
static void upd(float dt){gT+=dt;if(camMode)camT+=dt;
  if(eleT>0){float o=eleT;eleT-=dt;if(o>.8f&&eleT<=.8f){pf^=1;pl={-6.05f,pf?F3:0,7.3f};yaw=1.57f;pitch=0;vx=vz=0;}}
  float sp=2.6f;float mx=mvx,my=mvy;if(talking>=0||camMode||tabOpen||eleT>0)mx=my=0;float s=jsin(yaw),c=jcos(yaw);float tx=(s*my+c*mx)*sp,tz=(-c*my+s*mx)*sp;float k=Min(1,dt*9);vx+=(tx-vx)*k;vz+=(tz-vz)*k;
  float nx=pl.x+vx*dt,nz=pl.z+vz*dt;auto pp=[&](float x,float z){for(int i=0;i<nP;i++)if(ppl[i].on&&ppl[i].fl==pf){float a=x-ppl[i].p.x,b=z-ppl[i].p.z;float c0=pl.x-ppl[i].p.x,d0=pl.z-ppl[i].p.z;if(a*a+b*b<.2f&&a*a+b*b<c0*c0+d0*d0)return true;}return false;};
  bool stuck=hitB(pl.x,pl.z,.24f);if(stuck||(!hitB(nx,pl.z,.24f)&&!pp(nx,pl.z)))pl.x=nx;else vx=0;if(stuck||(!hitB(pl.x,nz,.24f)&&!pp(pl.x,nz)))pl.z=nz;else vz=0;pl.x=Clamp(pl.x,-6.7f,6.7f);pl.z=Clamp(pl.z,.3f,pf?8.7f:8.1f);
  float v=Sqrt(vx*vx+vz*vz);bob+=v*dt;if((stepAcc+=v*dt)>.72f){stepAcc=0;snd(1,.25f,0);}
  updPeople(dt);updStory(dt);
  // etkileşim
  int nr=-1;float best=2.1f;V3 f={jsin(yaw),0,-jcos(yaw)};if(talking<0&&!camMode&&!tabOpen&&eleT<=0){for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=pf||q.pose==WALK)continue;V3 d=q.p-pl;d.y=0;float l=len(d);if(l<best&&dot(d,f)>l*.7f){best=l;nr=i;}}if(nr<0&&pl.x<-5.4f&&Abs(pl.z-7.3f)<1.1f&&f.x<-.3f)nr=100;}
  if(phase==-1&&nr!=100&&talking<0&&!tabOpen&&pf==0){float a=pl.x-4.3f,b=pl.z-2.0f;if(a*a+b*b<2.9f)nr=101;}
  if(nr!=near){near=nr;uiAct(nr<0?"":nr==101?"Okumaya başla":nr==100?(pf?"Asansör: 5. kata çık":"Asansör: 3. kata in"):"Konuş");}
  if(talking>=0){V3 d=ppl[talking].p-pl;float a=adiff(jatan2(d.x,-d.z),yaw);yaw+=a*Min(1,dt*4);float hy=(ppl[talking].pose==STAND?1.6f*ppl[talking].h:1.2f)-1.62f;d.y=0;pitch+=(jatan2(hy,len(d))-pitch)*Min(1,dt*4);if(len(d)>3.2f){talking=-1;uiSay("","");}}}
// ---- çizim ----
static int shTex[2],shFbo[2],cubeT[4],vaoG,vaoB,vbB;static M4 SM[2];static V3 SD;static const int SHS=2048,CUBE=128;
struct Cam{V3 e;float yaw,pitch,fov,as;};struct CamM{M4 vp;V3 r,u,f;float tx,ty;};
static CamM camOf(const Cam&c){M m=ry(c.yaw)*rx(c.pitch);CamM o;o.r={m.m[0],m.m[4],m.m[8]};o.u={m.m[1],m.m[5],m.m[9]};o.f={-m.m[2],-m.m[6],-m.m[10]};o.vp=mul(persp(c.fov,c.as,.05f,60),viewOf(c.e,o.r,o.u,o.f));o.ty=jsin(c.fov/2)/jcos(c.fov/2);o.tx=o.ty*c.as;return o;}
static M4 sunM(int fl){V3 f=SD*-1;V3 r=norm(cross(f,V3{0,1,0})),u=cross(r,f);V3 c={0,(fl?F3:0)+1.5f,4.4f};float h=9.2f,d=16;M4 v=viewOf(c,r,u,f);M4 o={{1/h,0,0,0,0,1/h,0,0,0,0,-1/d,0,0,0,0,1}};return mul(o,v);}
static void drawInst(int fl,int prog){for(int s=0;s<4;s++){int n=nin[s][fl];if(!n)continue;if(s==LEAF)glDis(CULL);glBindVao(shp[s].vao);glBind(AB,shp[s].ib);glData(AB,ins[s][fl],n*sizeof(Inst),DYN);glDrawI(TRI,shp[s].n,n);if(s==LEAF)glEn(CULL);}(void)prog;}
static void drawPeople(int fl,bool z){glBindVao(vaoH);for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=fl)continue;glU4v(z?zHb:pH.B,q.B,39);if(!z){float pal[18]={q.skin.x,q.skin.y,q.skin.z,q.shirt.x,q.shirt.y,q.shirt.z,q.pants.x,q.pants.y,q.pants.z,.035f,.025f,.02f,q.hair.x,q.hair.y,q.hair.z,.07f,.035f,.018f};glU3v(pH.Pal,pal,6);glU4(pH.Tr,q.beard,q.cap,q.vest,q.vestc);float b=gT*.27f+q.ph;b-=(int)b;glU1f(pH.Blink,b<.035f?1:0);}glDrawE(TRI,nhi,U32T,0);}}
static void shadowPass(int fl){glFbo(shFbo[fl]);glView(0,0,SHS,SHS);glColMask(0);glMask(1);glClr(0x100);glEn(DEPTH);glEn(POLY);glPoly(1.5f,3);glUse(zW);glM4(zWv,SM[fl].m);glBindVao(vaoW);if(fl)glDraw(TRI,roomFirst[3],roomFirst[4]-roomFirst[3]);else glDraw(TRI,0,roomFirst[3]);
  glUse(zI);glM4(zIv,SM[fl].m);drawInst(fl,zI);glUse(zH);glM4(zHv,SM[fl].m);drawPeople(fl,true);glDis(POLY);glColMask(1);}
static void setP(Prog&p,const Cam&c,const CamM&m,int fl,float cube,int room){glUse(p.p);glM4(p.VP,m.vp.m);glU3(p.Eye,c.e.x,c.e.y,c.e.z);glU3(p.Sun,SD.x,SD.y,SD.z);glU1f(p.Time,gT);glM4(p.SM,SM[fl].m);glU1f(p.Cube,cube);glU1f(p.Fy,fl?F3:0);glU1i(p.Fl,fl);
  auto R=rooms[room];V3 a=R.a,b=R.b;if(fl){a.y=F3;b.y=F3+H;}V3 mc=(a+b)*.5f;glU3(p.Ba,a.x,a.y,a.z);glU3(p.Bb,b.x,b.y,b.z);glU3(p.Bc,mc.x,mc.y,mc.z);glTex(2,TC,cubeT[room]);}
static float bl[16*6*6];
static void world(const Cam&c,int fl,float cube){CamM m=camOf(c);glTex(1,T2,shTex[fl]);glTex(0,T2,glLM(fl));glTex(3,T3,glProbe());glTex(4,T2,glAtlas());glEn(DEPTH);glEn(CULL);glMask(1);
  int r0=fl?3:0,r1=fl?4:3;for(int r=r0;r<r1;r++){setP(pW,c,m,fl,cube,r);glBindVao(vaoW);glDraw(TRI,roomFirst[r],roomFirst[r+1]-roomFirst[r]);}
  int er=fl?3:c.e.z>6.1f?2:c.e.x>0?0:1;setP(pI,c,m,fl,cube,er);drawInst(fl,0);
  if(cube<.5f){setP(pH,c,m,fl,cube,er);drawPeople(fl,false);}
  setP(pS,c,m,fl,cube,er);V3 a=m.r*m.tx,b=m.u*m.ty;glU3(pS.F,m.f.x,m.f.y,m.f.z);glU3(pS.R,a.x,a.y,a.z);glU3(pS.U,b.x,b.y,b.z);glDFunc(0x203);glMask(0);glDraw(TRI,0,3);glDFunc(0x201);
  if(cube<.5f){ // temas gölgeleri
    int n=0;for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=fl)continue;float y=q.p.y+.016f,rr=q.pose==STAND||q.pose==WALK?.36f:.45f,k=.6f;static const float cx[6]={-1,1,1,-1,1,-1},cz[6]={1,1,-1,1,-1,-1};for(int v=0;v<6;v++){float*o=bl+n*6;n++;o[0]=q.p.x+cx[v]*rr;o[1]=y;o[2]=q.p.z+cz[v]*rr;o[3]=cx[v];o[4]=cz[v];o[5]=k;}}
    glEn(BLEND);glBlend(0x302,0x303);glUse(pB);glM4(pBv,m.vp.m);glBindVao(vaoB);glBind(AB,vbB);glData(AB,bl,n*24,DYN);glDraw(TRI,0,n);
    if(!fl){glDis(CULL);setP(pG,c,m,fl,cube,c.e.x>0?1:0);glBindVao(vaoG);glDraw(TRI,0,6);glEn(CULL);}glDis(BLEND);}
  glMask(1);}
static Cam secCam(float as){return{{6.7f,F3+2.75f,8.55f},-.54f,-.42f,1.22f,as};}
EX void resize(int w,int h){W=w;Ht=h;glScene(w,h);}
EX void init(){
  buildWorld();packLM(LMDENS);for(int i=0;i<16;i++)slotRect(i,slots[i].r);
  int r=-1;for(int k=0;k<4;k++){roomFirst[k]=nsv;for(int i=0;i<nBox;i++)if(boxes[i].room==k)emitBox(boxes[i]);}roomFirst[4]=nsv;(void)r;
  vaoW=glVao();glBindVao(vaoW);int b=glBuf();glBind(AB,b);glData(AB,sv,nsv*sizeof(SV),STAT);glAttr(0,3,FLT,0,56,0,0);glAttr(1,3,FLT,0,56,12,0);glAttr(2,4,FLT,0,56,24,0);glAttr(3,4,FLT,0,56,40,0);
  shapes();props();mkHuman();
  {static float g[18]={0,0,0,0,0,6,0,3,6,0,0,0,0,3,6,0,3,0};vaoG=glVao();glBindVao(vaoG);int q=glBuf();glBind(AB,q);glData(AB,g,sizeof g,STAT);glAttr(0,3,FLT,0,12,0,0);}
  vaoB=glVao();glBindVao(vaoB);vbB=glBuf();glBind(AB,vbB);glAttr(0,3,FLT,0,24,0,0);glAttr(1,3,FLT,0,24,12,0);
  pW=load(VS_W,FS_W);pI=load(VS_I,FS_I);pH=load(VS_H,FS_H);pS=load(VS_F,FS_S);pG=load(VS_G,FS_G);
  zW=glProg(VS_W,FS_Z,nullptr,nullptr);zWv=glLoc(zW,"uVP");zI=glProg(VS_I,FS_Z,nullptr,nullptr);zIv=glLoc(zI,"uVP");zH=glProg(VS_H,FS_Z,nullptr,nullptr);zHv=glLoc(zH,"uVP");zHb=glLoc(zH,"uB[0]");
  pB=glProg(VS_B,FS_B,nullptr,nullptr);pBv=glLoc(pB,"uVP");pBl=glProg(VS_F,FS_BL,nullptr,nullptr);uBlT=glLoc(pBl,"uT");uBlD=glLoc(pBl,"uD");pC=glProg(VS_F,FS_C,nullptr,nullptr);uCT=glLoc(pC,"uT");uCT2=glLoc(pC,"uT2");uCD=glLoc(pC,"uD");
  SD=norm(SUN);for(int f=0;f<2;f++){shTex[f]=glDepthTex(SHS);shFbo[f]=glFboDepth(shTex[f]);SM[f]=sunM(f);}
  story();for(int i=0;i<nP;i++)pose(ppl[i]);shadowPass(0);shadowPass(1);
  for(int k=0;k<4;k++)cubeT[k]=glCubeRT(CUBE);
  for(int k=0;k<4;k++){int fl=k==3;auto R=rooms[k];V3 c=(R.a+R.b)*.5f;if(fl)c.y=F3+1.5f;
    // yüz yönleri: +x -x +y -y +z -z (GL küp eşleme yönelimi)
    static const V3 F[6]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}},U[6]={{0,-1,0},{0,-1,0},{0,0,1},{0,0,-1},{0,-1,0},{0,-1,0}};
    for(int f=0;f<6;f++){glFbo(glFboCube(cubeT[k],f,CUBE));glView(0,0,CUBE,CUBE);glColMask(1);glMask(1);glClr(0x4100);glTex(2,TC,cubeT[(k+1)&3]);
      CamM m;m.f=F[f];m.u=U[f];m.r=cross(F[f],U[f]);m.tx=m.ty=1;m.vp=mul(persp(1.570796f,1,.05f,60),viewOf(c,m.r,m.u,m.f));Cam cc={c,0,0,1.57f,1};
      glTex(1,T2,shTex[fl]);glTex(0,T2,glLM(fl));glTex(3,T3,glProbe());glTex(4,T2,glAtlas());glTex(5,T2,glAtlas());glEn(DEPTH);glDis(CULL);
      auto use=[&](Prog&p){setP(p,cc,m,fl,1,k);glTex(2,TC,cubeT[(k+1)&3]);};use(pW);glBindVao(vaoW);int r0=fl?3:0,r1=fl?4:3;glDraw(TRI,roomFirst[r0],roomFirst[r1]-roomFirst[r0]);use(pI);drawInst(fl,0);
      use(pS);glU3(pS.F,m.f.x,m.f.y,m.f.z);glU3(pS.R,m.r.x,m.r.y,m.r.z);glU3(pS.U,m.u.x,m.u.y,m.u.z);glDFunc(0x203);glMask(0);glDraw(TRI,0,3);glDFunc(0x201);glMask(1);}
    glCubeMip(cubeT[k]);}
  for(int s=0;s<4;s++)for(int f=0;f<2;f++)baseIn[s][f]=nin[s][f];}
static int fr=0;
EX void frame(float dt){dt=Clamp(dt,0,.05f);upd(dt);fr++;
  for(int s=0;s<4;s++)for(int f=0;f<2;f++)nin[s][f]=baseIn[s][f];
  int vf=camMode?1:pf;bool tv=!camMode&&pf==0&&pl.x>-1&&pl.z<6.3f&&(fr%4==0||fr<3);
  for(int i=0;i<nP;i++)if(ppl[i].on&&(ppl[i].fl==vf||tv))pose(ppl[i]);
  {Person&s=ppl[server];M m=tr(s.p)*ry(s.yaw);if(s.pose==WALK||srvStage){put(1,CYL,m*tr(0,1.06f,-.34f)*sc(.34f,.014f,.34f),{.6f,.6f,.58f},1);V3 q=mp(m,{0,1.074f,-.34f});tea(1,q+V3{.06f,0,.05f});tea(1,q+V3{-.07f,0,0});tea(1,q+V3{.02f,0,-.08f});}
   if(phase>=55||comforted)tea(1,{5.75f,F3+.74f,1.85f});}
  if(server>=0&&(ppl[server].pose==WALK||srvStage)){Person&s=ppl[server];// tepsi için kollar öne
    M b=tr(s.p)*ry(s.yaw)*sc(s.h,s.h,s.h);for(int k=0;k<2;k++){int u=UL+k,f=FL_+k;float sg=k?-1:1;M g=b*tr(J[u])*rz(sg*.08f)*rx(.25f);M h=g*tr(J[f]-J[u])*rz(sg*.25f)*rx(1.25f);M a=g*tr(J[u]*-1),c=h*tr(J[f]*-1);for(int i=0;i<12;i++){s.B[u*12+i]=a.m[i];s.B[f*12+i]=c.m[i];}}}
  shadowPass(vf);if(tv&&vf!=1)shadowPass(1);
  if(tv){glTex(5,T2,glAtlas());glFbo(glTvFbo());glView(0,0,640,360);glClr(0x4100);world(secCam(16/9.f),1,0);}
  Cam c;if(camMode){c=secCam(W/Ht);if(c.as<1.3f)c.fov=1.35f;c.yaw+=jsin(gT*.25f)*(c.as<1.3f?.45f:.07f);}else{float fv=W>Ht?1.08f:1.25f;c={{pl.x,pl.y+1.62f+jsin(bob*8.7f)*.012f,pl.z},yaw,pitch,fv,W/Ht};}
  glFbo(glSceneFbo());glView(0,0,W,Ht);glColMask(1);glMask(1);glClr(0x4100);glTex(5,T2,glTvTex());world(c,vf,0);glResolve();
  glDis(DEPTH);glDis(CULL);int bw=W/4,bh=Ht/4;glUse(pBl);glU1i(uBlT,6);glView(0,0,bw,bh);auto ps=[&](int dst,int tex,float x,float y,float z){glFbo(glBloomFbo(dst));glTex(6,T2,tex);glU4(uBlD,x,y,z,0);glDraw(TRI,0,3);};
  ps(0,glSceneTex(),1/W,1/Ht,1);for(int i=0;i<3;i++){float k=1+i*1.6f;ps(1,glBloomTex(0),k/bw,0,0);ps(0,glBloomTex(1),0,k/bh,0);}
  glFbo(0);glView(0,0,W,Ht);glUse(pC);glU1i(uCT,6);glU1i(uCT2,7);glU4(uCD,camMode,Ht,0,0);glTex(6,T2,glSceneTex());glTex(7,T2,glBloomTex(0));glDraw(TRI,0,3);}
