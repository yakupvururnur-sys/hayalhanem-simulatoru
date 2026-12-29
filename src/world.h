// Ortak dünya tanımı: hem oyun (wasm) hem ışık hesaplayıcı (tools/bake.cpp) kullanır.
#pragma once
#ifdef V2
#define V2W true
#else
#define V2W false
#endif
typedef unsigned char u8; typedef unsigned int u32;
struct V3{float x,y,z;};
static inline V3 operator+(V3 a,V3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V3 operator-(V3 a,V3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V3 operator*(V3 a,float s){return{a.x*s,a.y*s,a.z*s};}
static inline V3 operator*(V3 a,V3 b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V3 cross(V3 a,V3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline float Sqrt(float x){return __builtin_sqrtf(x);}
static inline float Abs(float x){return x<0?-x:x;}
static inline float Min(float a,float b){return a<b?a:b;}
static inline float Max(float a,float b){return a>b?a:b;}
static inline float Clamp(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float Mix(float a,float b,float t){return a+(b-a)*t;}
static inline float len(V3 a){return Sqrt(dot(a,a));}
static inline V3 norm(V3 a){float l=len(a);return l>1e-9f?a*(1/l):V3{0,1,0};}
static inline float&ax(V3&v,int i){return (&v.x)[i];}
static inline float ax(const V3&v,int i){return (&v.x)[i];}

enum Mat{M_PLASTER,M_PARQUET,M_WOOD,M_FABRIC,M_METAL,M_PLASTIC,M_TILE,M_TEX,M_EMIT,M_CEIL,M_CARPET,M_LEATHER,M_TV,M_LEAF,M_GRASS,M_CONC,M_ROCK,M_PANEL,M_GLZ,M_LEDN,M_BETON,M_SCRAP,M_ASPH,M_GROUND};
const float F3=-20;            // 3. katın dünya yüksekliği (5. kat = 0)
const float H=3.0f;            // tavan
const int LM=1024;             // ışık haritası boyutu
struct Box{V3 a,b;V3 col;u8 mat,room,skip,tex,texFace,solid;float bev;
  short lx[6],ly[6],lw[6],lh[6];};   // yüz sırası: -x +x -y +y -z +z
const int MAXB=7000;
static Box boxes[MAXB];static int nBox=0;
struct Glass{V3 a,b;u8 room;};static Glass glass[32];static int nGlass=0;
struct Room{V3 a,b;u8 floor;};
// katlar: 0=5.kat 1=3.kat 2=4.kat 3=1.kat 4=2.kat 5=teras 6=otopark 7=yayla
const int NF=8,NR=23;static inline float FYof(int f){return -20.f*f;}
static const int R0[NF+1]={0,7,9,11,14,21,22,23,24};
static const Room rooms[NR+1]={{{0.05f,0,0},{7,H,6},0},{{-7,0,0},{-.05f,H,6},0},{{-7,0,6.15f},{21,H,8.4f},0},{{7.25f,0,0},{14,H,6},0},{{14.12f,0,0},{21,H,6},0},{{2.05f,0,8.65f},{21,H,17},0},{{-5.1f,0,8.65f},{-2,H,11.1f},0},
 {{-7,-20,0},{21,-20+H,9},1},{{-3,-20,9.25f},{6.9f,-20+H,15.5f},1},{{-7,-40,0},{16,-40+H,15},2},{{16.15f,-40,0},{24.6f,-40+H,9},2},{{-1.9f,-60,0},{7,-60+H,9},3},{{-7,-60,0},{-2.05f,-60+H,9},3},{{7.25f,-60,0},{21,-60+H,9},3},
 {{-7,-80,0},{-.07f,-80+H,6},4},{{.07f,-80,0},{6.93f,-80+H,6},4},{{7.07f,-80,0},{13.93f,-80+H,6},4},{{14.07f,-80,0},{21,-80+H,6},4},{{-7,-80,6.15f},{21,-80+H,8.4f},4},{{-6,-80,8.65f},{-1,-80+H,12.5f},4},{{2,-80,8.65f},{8,-80+H,12.5f},4},
 {{-60,-101,-55},{80,-60,65},5},{{-90,-122,-90},{90,-60,110},6},{{-90,-141,-90},{90,-90,90},7}};
static int bmk[4]; // bina dış cephesi kutu aralıkları
static int curRoom=0;static float FY=0;
static Box&raw(V3 a,V3 b,V3 c,int m,float bev=0,int skip=0){Box&x=boxes[nBox<MAXB-1?nBox++:nBox];x.a=a;x.b=b;x.col=c;x.mat=m;x.room=curRoom;x.bev=bev;x.skip=0;(void)skip;x.tex=255;x.texFace=0;
  x.solid=(a.y-FY<1.3f&&b.y-FY>.25f);return x;}
// ---- etkileşim kaydı: açılan paneller ve kullanılabilir eşyalar ----
enum Kind{K_DOOR,K_FRIDGE,K_CAB,K_SIT,K_BED,K_BOOK,K_PC,K_SINK,K_TEA,K_POT,K_SWITCH,K_SCREEN,K_TV,K_PLANT,K_PHONE,K_MIC,K_CAR,K_BOARD,K_SHOE,K_PING,K_WASH,K_STALL,K_FRUIT};
struct Hinge{V3 h;float w,hh,d,yaw,ang;V3 col;u8 fl,mat,block,kind,ins;float t,tg;};static Hinge hg[140];static int nHg=0;
struct It{V3 p;float yaw;u8 fl,kind;short a;};static It its[700];static int nIt=0;
static void reg(int kind,V3 p,float yaw=0,int a=-1){if(nIt<700)its[nIt++]={p,yaw,rooms[curRoom].floor,(u8)kind,(short)a};}
// menteşe (x,z), panel yönü yaw: (cos,sin)
static int hinge(int kind,float x,float y,float z,float w,float hh,float d,float yaw,float ang,V3 c,int mat,bool block,float cx,float cz){if(nHg>=140)return 0;hg[nHg]={{x,FY+y,z},w,hh,d,yaw,ang,c,rooms[curRoom].floor,(u8)mat,block,(u8)kind,0,0,0};if(kind!=K_DOOR)reg(kind,{cx,FY+Clamp(y+hh*.5f,.4f,1.4f),cz},0,nHg);return nHg++;}
struct Place{float x,z;int r;};
static V3 at(Place p,float lx,float y,float lz){float x,z;switch(p.r&3){case 0:x=lx;z=lz;break;case 1:x=-lz;z=lx;break;case 2:x=-lx;z=-lz;break;default:x=lz;z=-lx;}return{p.x+x,FY+y,p.z+z};}
// merkez lx,lz; alt kenar y
static Box&B(Place p,float lx,float y,float lz,float w,float h,float d,V3 c,int m,float bev=.008f){
  V3 q=at(p,lx,y,lz);if(p.r&1){float t=w;w=d;d=t;}return raw({q.x-w/2,q.y,q.z-d/2},{q.x+w/2,q.y+h,q.z+d/2},c,m,bev);}
static int faceOf(Place p,int f){ // yerel yüz -> dünya yüzü (4=-z ön,5=+z arka,0=-x,1=+x)
  static const u8 t[4][6]={{0,1,2,3,4,5},{4,5,2,3,1,0},{1,0,2,3,5,4},{5,4,2,3,0,1}};return t[p.r&3][f];}
static void texd(Box&b,int slot,int face,int mat=M_TEX){b.tex=slot;b.texFace=face;(void)mat;}

static const V3 WALL={.78f,.79f,.80f},WHITE={.84f,.85f,.86f},OAK={.60f,.47f,.33f},WAL={.060f,.064f,.072f},BLACK={.03f,.03f,.035f},STEEL={.55f,.56f,.58f},GREEN={.045f,.10f,.105f},CREAM={.50f,.51f,.53f},CARP={.135f,.145f,.165f},NEON={1.f,.30f,.05f},WLED={1.f,.96f,.88f},ORNG={.62f,.13f,.025f},RED={.30f,.018f,.022f},COGN={.37f,.155f,.065f};
struct Open{float a,b,y0,y1;};
// eksen 0: x boyunca duvar (z sabit), 1: z boyunca (x sabit)
static void wall(int axis,float c,float th,float from,float to,const Open*o,int n,V3 col,int skipOut){
  auto put=[&](float a,float b,float y0,float y1){if(b-a<.005f||y1-y0<.005f)return;
    if(!axis)raw({a,FY+y0,c-th/2},{b,FY+y1,c+th/2},col,M_PLASTER,0,skipOut);else raw({c-th/2,FY+y0,a},{c+th/2,FY+y1,b},col,M_PLASTER,0,skipOut);};
  float p=from;for(int i=0;i<n;i++){put(p,o[i].a,0,H);put(o[i].a,o[i].b,0,o[i].y0);put(o[i].a,o[i].b,o[i].y1,H);p=o[i].b;}put(p,to,0,H);}
static const Open ELV[]={{6.76f,7.84f,0,2.12f}};
static void window(float a,float b,float y0,float y1){ // z=0 dış duvarında pencere
  V3 w={.045f,.047f,.052f};float z=-.08f;Place o={0,0,0};
  B(o,(a+b)/2,y0,z,b-a,.05f,.07f,w,M_METAL,.006f);B(o,(a+b)/2,y1-.05f,z,b-a,.05f,.07f,w,M_METAL,.006f);
  B(o,a+.025f,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);B(o,b-.025f,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);B(o,(a+b)/2,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);
  B(o,(a+b)/2,y0-.04f,.07f,b-a+.16f,.04f,.30f,WHITE,M_TILE,.01f);
  B(o,(a+b)/2,y1-.42f,.05f,b-a+.06f,.44f,.012f,{.55f,.56f,.58f},M_FABRIC,0);B(o,(a+b)/2,y1+.0f,.06f,b-a+.12f,.08f,.08f,WAL,M_METAL,.012f);B(o,(a+b)/2,.10f,.10f,b-a,.10f,.12f,WHITE,M_METAL,.012f);}
static const float YR[4]={0,1.5708f,3.14159f,-1.5708f};
static void led(Place o,float x,float y,float z,float w,float h,float d,V3 c){B(o,x,y,z,w,h,d,c,M_EMIT,0).solid=0;}
static void panel(float x,float z,float w,float d){Place o={0,0,0};w*=1.75f;if(d>.15f)d=.17f;B(o,x,H-.05f,z,w+.03f,.05f,d+.03f,WAL,M_METAL,.004f);B(o,x,H-.058f,z,w,.02f,d,{1,.965f,.90f},M_EMIT,0);}
static void skirting(float x0,float x1,float z0,float z1){(void)x0;(void)x1;(void)z0;(void)z1;}
static void chair(Place p,V3 c){int n0=nBox;{V3 q=at(p,0,.50f,0);reg(K_SIT,q,YR[p.r&3]);}V3 m={.08f,.08f,.085f};
  B(p,0,.42f,0,.50f,.09f,.48f,c,M_FABRIC,.035f);B(p,0,.56f,.23f,.46f,.52f,.07f,c,M_FABRIC,.03f);B(p,0,.46f,.25f,.06f,.2f,.03f,m,M_METAL);
  B(p,0,.08f,0,.05f,.34f,.05f,m,M_METAL,.01f);B(p,0,.05f,0,.56f,.035f,.06f,m,M_PLASTIC,.012f);B(p,0,.05f,0,.06f,.035f,.56f,m,M_PLASTIC,.012f);
  for(int i=0;i<4;i++)B(p,i<2?(i?.26f:-.26f):0,0,i<2?0:(i==2?.26f:-.26f),.05f,.05f,.05f,BLACK,M_PLASTIC,.02f);
  B(p,-.28f,.60f,.02f,.05f,.03f,.28f,m,M_PLASTIC,.012f);B(p,.28f,.60f,.02f,.05f,.03f,.28f,m,M_PLASTIC,.012f);
  B(p,-.28f,.45f,.06f,.03f,.16f,.04f,m,M_PLASTIC);B(p,.28f,.45f,.06f,.03f,.16f,.04f,m,M_PLASTIC);
  if(V2W&&curRoom<2&&FY==0)for(int i=n0;i<nBox;i++)boxes[i].solid=0;}
static void woodChair(Place p,V3 seat){{V3 q=at(p,0,.45f,0);reg(K_SIT,q,YR[p.r&3]);}for(int i=0;i<4;i++)B(p,(i&1)?.20f:-.20f,0,(i&2)?.19f:-.19f,.022f,.43f,.022f,WAL,M_METAL,0);
  B(p,0,.42f,0,.47f,.05f,.45f,seat,M_PLASTIC,.022f);B(p,0,.46f,.205f,.45f,.36f,.04f,seat,M_PLASTIC,.018f);}
static void monitor(Place p,float lx,float lz,int slot,float y=.75f){{V3 q=at(p,lx,y+.3f,lz);reg(K_PC,q);}B(p,lx,y,lz+.02f,.24f,.015f,.17f,BLACK,M_PLASTIC,.005f);B(p,lx,y,lz,.04f,.16f,.03f,BLACK,M_PLASTIC);
  Box&b=B(p,lx,y+.12f,lz,.62f,.37f,.03f,BLACK,M_PLASTIC,.006f);texd(b,slot,faceOf(p,5));}
static void desk(Place p,float w,float d,V3 top){B(p,0,.71f,0,w,.04f,d,top,M_WOOD,.008f);V3 m={.10f,.10f,.11f};
  for(int s=-1;s<=1;s+=2){B(p,s*(w/2-.06f),0,-d/2+.08f,.05f,.71f,.05f,m,M_METAL);B(p,s*(w/2-.06f),0,d/2-.08f,.05f,.71f,.05f,m,M_METAL);B(p,s*(w/2-.06f),.02f,0,.05f,.04f,d-.12f,m,M_METAL);}
  B(p,0,.35f,-d/2+.10f,w-.2f,.34f,.02f,top,M_WOOD);}
static void keyb(Place p,float lx,float lz){B(p,lx,.75f,lz,.42f,.018f,.13f,{.09f,.09f,.10f},M_PLASTIC,.005f);B(p,lx+.32f,.75f,lz,.06f,.03f,.10f,{.09f,.09f,.10f},M_PLASTIC,.013f);}
static void sofa(Place p,float w,V3 c){B(p,0,.10f,0,w,.20f,.80f,c,M_FABRIC,.03f);int n=w>1.5f?3:w>1.0f?2:1;float cw=(w-.36f)/n;
  for(int i=0;i<n;i++){float x=-w/2+.18f+cw*(i+.5f);{V3 q=at(p,x,.43f,-.04f);reg(K_SIT,q,YR[p.r&3]);}B(p,x,.29f,-.06f,cw-.01f,.15f,.68f,c,M_FABRIC,.045f);B(p,x,.42f,.24f,cw-.01f,.40f,.20f,c,M_FABRIC,.07f);}
  B(p,-w/2+.09f,.10f,0,.18f,.52f,.82f,c,M_FABRIC,.05f);B(p,w/2-.09f,.10f,0,.18f,.52f,.82f,c,M_FABRIC,.05f);B(p,0,.10f,.36f,w-.05f,.62f,.12f,c,M_FABRIC,.04f);
  for(int i=0;i<4;i++)B(p,(i&1)?w/2-.1f:-w/2+.1f,0,(i&2)?.32f:-.32f,.05f,.10f,.05f,WAL,M_WOOD);}
static void shelf(Place p,float w,int rows,V3 wood,u32 seed){if(w>.5f)for(float q=-w/2+.6f;q<w/2;q+=1.2f){V3 k=at(p,q,1.3f,-.1f);reg(K_BOOK,k);}float d=.30f,rh=.36f,h=rows*rh+.10f;
  B(p,-w/2,0,0,.03f,h,d,wood,M_WOOD,.004f);B(p,w/2,0,0,.03f,h,d,wood,M_WOOD,.004f);B(p,0,0,d/2-.01f,w,h,.015f,wood,M_WOOD,0);
  static const V3 bc[8]={{.17f,.018f,.03f},{.42f,.02f,.02f},{.17f,.018f,.03f},{.04f,.13f,.075f},{.13f,.05f,.02f},{.60f,.58f,.54f},{.05f,.10f,.20f},{.17f,.018f,.03f}};
  for(int r=0;r<=rows;r++)B(p,0,.06f+r*rh,0,w,.025f,d,wood,M_WOOD,.004f);
  for(int r=0;r<rows;r++){float x=-w/2+.04f;while(x<w/2-.09f){seed=seed*1664525u+1013904223u;u32 s=seed>>8;float t=.028f+(s%5)*.007f,bh=.21f+(s/5%6)*.015f;
      if(s/30%13==0){x+=.12f;continue;}
      int set=3+(s/7%4)*3;for(int k=0;k<set&&x<w/2-.09f;k++){B(p,x+t/2,.085f+r*rh,.02f,t-.003f,bh,.19f,bc[s/90%8],M_LEATHER,.004f);x+=t;}}}}
// duvar ağzına çerçeve + açılan kapı. eksen 0: duvar x boyunca (z=c), 1: z boyunca (x=c); a: ağzın başı, 1 m
static void dway(int axis,float c,float a,float th,V3 col,int dir=1){Place o={0,0,0};for(int s=0;s<2;s++){float q=a+(s?1.02f:-.02f);if(!axis)B(o,q,0,c,.05f,2.17f,th+.05f,WAL,M_WOOD);else B(o,c,0,q,th+.05f,2.17f,.05f,WAL,M_WOOD);}
  if(!axis){B(o,a+.5f,2.15f,c,1.1f,.06f,th+.05f,WAL,M_WOOD);hinge(K_DOOR,a+.01f,.01f,c,.98f,2.12f,.045f,0,1.45f*dir,col,0,true,a+.5f,c);}else{B(o,c,2.15f,a+.5f,th+.05f,.06f,1.1f,WAL,M_WOOD);hinge(K_DOOR,c,.01f,a+.01f,.98f,2.12f,.045f,1.5708f,1.45f*dir,col,0,true,c,a+.5f);}}
static const V3 DOORC={.16f,.17f,.19f};
static void sign(Place s,int slot,float y=1.55f,float w=.56f,float h=.14f){Box&b=B(s,0,y,0,w,h,.02f,WAL,M_WOOD,.003f);texd(b,slot,faceOf(s,4));}
static void sw(float x,float z){Place o={x,z,0};B(o,0,1.1f,0,.09f,.09f,.03f,WHITE,M_PLASTIC,.004f).solid=0;reg(K_SWITCH,{x,FY+1.15f,z});}
static void tableQ(float x,float z,float w,float d){Place t={x,z,0};B(t,0,.72f,0,w,.045f,d,OAK,M_WOOD,.012f);for(int s=-1;s<2;s+=2)B(t,s*(w/2-.3f),0,0,.08f,.72f,d-.2f,BLACK,M_METAL,.008f);}
static void cafe(float x,float z,int n,V3 c){Place t={x,z,0};B(t,0,.70f,0,.8f,.04f,.8f,WAL,M_WOOD,.012f);B(t,0,.03f,0,.08f,.67f,.08f,BLACK,M_METAL);B(t,0,0,0,.5f,.03f,.5f,BLACK,M_METAL,.01f);static const float dx[4]={-.66f,.66f,0,0},dz[4]={0,0,-.66f,.66f};static const int r[4]={1,3,2,0};for(int k=0;k<n;k++)woodChair({x+dx[k],z+dz[k],r[k]},c);}
static void frame(Place p,float w,float h,float y,int slot){{V3 q=at(p,0,y+h/2,0);reg(K_SCREEN,q,0,slot);}B(p,0,y-.012f,0,w+.024f,h+.024f,.03f,BLACK,M_PLASTIC,.006f);Box&b=B(p,0,y,-.012f,w,h,.02f,{.02f,.02f,.02f},M_PLASTIC,0);texd(b,slot,faceOf(p,4));}
static void elevator(){Place e={-6.93f,7.3f,1};for(int k=0;k<2;k++){Box&d=B(e,k?.27f:-.27f,0,0,.54f,2.12f,.04f,STEEL,M_METAL,0);d.solid=0;d.tex=253;}
  for(int s=-1;s<=1;s+=2)B(e,s*.60f,0,0,.12f,2.22f,.08f,{.25f,.25f,.26f},M_METAL);B(e,0,2.1f,0,1.32f,.12f,.08f,{.25f,.25f,.26f},M_METAL);
  B(e,.80f,1.05f,-.01f,.09f,.2f,.02f,{.3f,.3f,.31f},M_METAL);Box&l=B(e,.80f,1.17f,-.025f,.03f,.03f,.01f,{1,.6f,.2f},M_EMIT,0);l.solid=0;}
static void rock(float x,float z,float w){Place o={0,0,0};B(o,x,0,z,w,H,w,{.17f,.095f,.055f},M_ROCK,.02f);B(o,x,0,z,w+.05f,.14f,w+.05f,WAL,M_METAL,.01f);B(o,x,H-.10f,z,w+.10f,.10f,w+.10f,WAL,M_METAL,.01f);for(int k=0;k<2;k++)B(o,x+(k?.5f:-.5f)*(w+.24f),H-.115f,z,.34f,.02f,.20f,{1,.36f,.07f},M_EMIT,0).solid=0;}
static void ring(float x,float z,float w,float d){Place o={0,0,0};float y=H-.42f;for(int k=0;k<2;k++){B(o,x,y,z+(k?.5f:-.5f)*d,w,.02f,.10f,{1,.965f,.90f},M_EMIT,0);B(o,x+(k?.5f:-.5f)*w,y,z,.10f,.02f,d,{1,.965f,.90f},M_EMIT,0);B(o,x,y+.02f,z+(k?.5f:-.5f)*d,w+.02f,.05f,.12f,WAL,M_METAL,0);B(o,x+(k?.5f:-.5f)*w,y+.02f,z,.12f,.05f,d+.02f,WAL,M_METAL,0);}}
static void beam(float x0,float x1,float z,V3 c){raw({x0,FY+H-.20f,z-.11f},{x1,FY+H-.02f,z+.11f},c,M_METAL,.01f).solid=0;}
static void sideT(float x,float z,float y=.52f){Place o={x,z,0};B(o,0,y,0,.44f,.02f,.44f,BLACK,M_METAL,.004f);B(o,0,.12f,0,.40f,.015f,.40f,BLACK,M_METAL,0);for(int i=0;i<4;i++)B(o,(i&1)?.2f:-.2f,0,(i&2)?.2f:-.2f,.02f,y,.02f,BLACK,M_METAL,0);}
static void shell(float x0,float x1,float z0,float z1,int floorMat,V3 fc){raw({x0,FY-.3f,z0},{x1,FY,z1},fc,floorMat,0,0x37&~8).solid=0;raw({x0,FY+H,z0},{x1,FY+H+.3f,z1},{.075f,.077f,.082f},M_CEIL,0,0x3b).solid=0;}

static void winRow(float x0,float x1,const float*c,int n,V3 col){Open o[8];for(int i=0;i<n;i++)o[i]={c[i]-1.1f,c[i]+1.1f,.9f,2.6f};wall(0,-.125f,.25f,x0,x1,o,n,col,0);for(int i=0;i<n;i++)window(o[i].a,o[i].b,.9f,2.6f);}
static void buildMore();
static void buildWorld(){
  nBox=0;nGlass=0;nHg=0;nIt=0;Place O={0,0,0};
  // ---------- 5. KAT ----------
  FY=0;curRoom=0;
  shell(0,7.2f,-.25f,6.07f,M_CARPET,CARP);
  {Open o[]={{.9f,3.1f,.9f,2.6f},{3.9f,6.1f,.9f,2.6f}};wall(0,-.125f,.25f,-.05f,7.25f,o,2,WALL,1<<4);window(.9f,3.1f,.9f,2.6f);window(3.9f,6.1f,.9f,2.6f);}
  wall(1,7.125f,.25f,0,6,0,0,WALL,0);raw({6.985f,FY,0},{7.0f,FY+H,6},{.40f,.395f,.385f},M_BETON).solid=0;
  {Open o[]={{.7f,1.7f,0,2.15f}};wall(0,6.075f,.15f,0,7,o,1,WALL,0);}
  dway(0,6.075f,.7f,.15f,DOORC,-1);sw(1.95f,5.985f);reg(K_TV,{6.9f,1.6f,3.2f});reg(K_BOARD,{-4.0f,1.5f,5.95f});
  {Place d={4.3f,1.75f,V2W?0:2};B(d,0,.67f,0,2.2f,.085f,.92f,{.33f,.165f,.075f},M_WOOD,.012f);for(int q=-1;q<2;q+=2){B(d,q*.92f,0,0,.06f,.67f,.80f,BLACK,M_METAL,.008f);}B(d,0,.30f,-.34f,1.8f,.34f,.02f,BLACK,M_METAL,.004f);monitor(d,-.45f,-.12f,9);keyb(d,-.45f,.18f);
   B(d,.55f,.75f,.05f,.30f,.025f,.22f,{.75f,.73f,.68f},M_PLASTIC,.003f);B(d,.56f,.775f,.04f,.22f,.02f,.29f,{.10f,.22f,.18f},M_LEATHER,.004f);
   B(d,.0f,.75f,-.30f,.34f,.07f,.05f,WAL,M_WOOD);Place c={V2W?4.15f:4.6f,V2W?2.72f:.95f,V2W?0:2};chair(c,{.06f,.06f,.065f});}
  {Place a={3.5f,3.35f,0},b={5.0f,3.35f,0};(void)b;Place sf={3.1f,3.75f,1};(void)a;Box*k0=&boxes[nBox];sofa({V2W?4.35f:4.25f,V2W?4.35f:4.0f,0},2.1f,COGN);for(Box*q=k0;q<&boxes[nBox];q++)if(q->mat==M_FABRIC)q->mat=M_LEATHER;(void)sf;chair({2.55f,2.75f,1},{.05f,.05f,.055f});sideT(V2W?5.86f:5.75f,V2W?4.35f:3.95f);}
  {Place t={6.97f,3.2f,3};B(t,0,1.12f,0,1.84f,1.06f,.04f,BLACK,M_PLASTIC,.008f);Box&b=B(t,0,1.15f,-.02f,1.78f,1.0f,.02f,BLACK,M_TV,0);texd(b,254,faceOf(t,4));
   B(t,0,0,-.22f,1.8f,.45f,.40f,OAK,M_WOOD,.01f);B(t,0,.12f,-.425f,.01f,.30f,.01f,BLACK,M_PLASTIC,0);}
  {Place s={4.6f,5.83f,0};shelf(s,3.4f,6,WAL,7);}
  {Place f={2.35f,5.98f,0};frame(f,.62f,.35f,1.55f,25);}
  {Place f={2.0f,.02f,2};(void)f;}
  led(O,3.5f,2.93f,6.0f-.02f,6.8f,.02f,.02f,NEON);panel(2,2,1.2f,.3f);panel(5,2,1.2f,.3f);panel(2,4.4f,1.2f,.3f);panel(5,4.4f,1.2f,.3f);
  // cam bölme
  {V3 m={.05f,.05f,.055f};for(float z=0;z<6.01f;z+=1.2f)B(O,0,0,Clamp(z,.03f,5.97f),.05f,H,.05f,m,M_METAL,.004f);B(O,0,0,3,.06f,.08f,6,m,M_METAL,.004f);B(O,0,2.25f,3,.05f,.05f,6,m,M_METAL,.004f);B(O,0,2.94f,3,.05f,.06f,6,m,M_METAL,.004f);
   glass[nGlass++]={{0,0,0},{0,H,6},0};}
  curRoom=1;
  shell(-7.2f,0,-.25f,6.07f,M_CARPET,{.12f,.14f,.165f});
  {Open o[]={{-6.1f,-3.9f,.9f,2.6f},{-3.1f,-.9f,.9f,2.6f}};wall(0,-.125f,.25f,-7.25f,-.05f,o,2,WALL,1<<4);window(-6.1f,-3.9f,.9f,2.6f);window(-3.1f,-.9f,.9f,2.6f);}
  wall(1,-7.125f,.25f,0,8.65f,ELV,1,{.075f,.085f,.10f},1);
  {Open o[]={{-1.7f,-.7f,0,2.15f}};wall(0,6.075f,.15f,-7,0,o,1,WALL,0);}
  dway(0,6.075f,-1.7f,.15f,DOORC,-1);sw(-1.95f,5.985f);
  for(int i=0;i<4;i++){Place d={(i&1)?-1.9f:-3.5f,(i&2)?3.62f:2.8f,(i&2)?0:2};desk(d,1.5f,.8f,OAK);monitor(d,0,-.18f,i==0?10:i==1?9:i==2?11:10);keyb(d,0,.16f);
    Place c={d.x,(i&2)?4.35f:2.07f,(i&2)?0:2};chair(c,i&1?V3{.12f,.17f,.22f}:V3{.10f,.10f,.11f});B(d,.55f,.75f,.1f,.08f,.10f,.08f,i&1?V3{.6f,.2f,.1f}:WHITE,M_TILE,.02f);}
  for(int i=0;i<3;i++)led(O,-6.93f,.5f,1.75f+i*1.05f,.03f,1.9f,.03f,i==1?WLED:NEON);
  // stüdyo köşesi
  B(O,-6.96f,.3f,2.8f,.04f,2.3f,2.6f,{.09f,.20f,.17f},M_FABRIC,0);
  {Place a={-6.3f,2.4f,1},b={-6.3f,3.4f,1};sofa(a,.86f,CREAM);sofa(b,.86f,CREAM);}
  {Place f={-4.0f,5.97f,0};B(f,0,.95f,0,2.0f,1.25f,.03f,STEEL,M_METAL,.006f);Box&b=B(f,0,.98f,-.012f,1.94f,1.19f,.02f,WHITE,M_PLASTIC,0);texd(b,14,faceOf(f,4));}
  {Place s={-6.2f,5.8f,0};shelf(s,1.2f,3,OAK,99);}
  panel(-2,2,1.2f,.3f);panel(-5,2,1.2f,.3f);panel(-2,4.4f,1.2f,.3f);panel(-5,4.4f,1.2f,.3f);
  curRoom=2;
  shell(-7.2f,21.2f,6.07f,8.65f,M_CARPET,CARP);
  {Open o[]={{-4.1f,-3.1f,0,2.15f},{2.5f,3.5f,0,2.15f},{13,14,0,2.15f}};wall(0,8.525f,.25f,-7.25f,21.25f,o,3,WALL,0);dway(0,8.525f,-4.1f,.25f,DOORC);dway(0,8.525f,2.5f,.25f,DOORC);dway(0,8.525f,13,.25f,DOORC);}
  {Open o[]={{10,11,0,2.15f},{17,18,0,2.15f}};wall(0,6.075f,.15f,7,21,o,2,WALL,0);dway(0,6.075f,10,.15f,DOORC,-1);dway(0,6.075f,17,.15f,DOORC,-1);}
  wall(1,21.125f,.25f,0,17.25f,0,0,WALL,0);sign({4.0f,8.385f,0},3);
  {Place s={2.25f,6.17f,2};Box&b=B(s,0,1.55f,0,.56f,.14f,.02f,WAL,M_WOOD,.003f);texd(b,1,5);Place t={-2.25f,6.17f,2};Box&c=B(t,0,1.55f,0,.56f,.14f,.02f,WAL,M_WOOD,.003f);texd(c,2,5);}
  {Place s={-5.4f,8.38f,0};Box&b=B(s,0,1.5f,0,.7f,.35f,.02f,WAL,M_WOOD,.003f);texd(b,12,4);}
  {Place f={-.6f,8.38f,0};frame(f,2.0f,1.12f,1.0f,25);frame({16.8f,8.38f,0},2.0f,1.12f,1.0f,24);frame({9.4f,8.38f,0},1.6f,.9f,1.1f,8);Place g={5.6f,8.38f,0};frame(g,.55f,.75f,1.25f,7);}
  led(O,7,2.9f,8.385f,27.8f,.02f,.02f,NEON);
  elevator();for(float x=-5;x<20;x+=3.3f)panel(x,7.25f,1.2f,.2f);
  curRoom=3;{shell(7.2f,14.06f,-.25f,6.07f,M_CARPET,CARP);static const float c[]={8.9f,12.3f,16,19.3f};winRow(7.25f,21.25f,c,4,WALL);wall(1,14.06f,.12f,0,6,0,0,{.40f,.395f,.385f},0);
   tableQ(10.6f,2.9f,4.0f,1.25f);for(int i=0;i<8;i++)chair({9.1f+(i%4)*1.0f,i<4?1.95f:3.85f,i<4?2:0},{.05f,.05f,.055f});frame({13.96f,2.9f,3},2.3f,1.3f,1.0f,25);reg(K_BOARD,{7.3f,1.5f,2.9f});B(O,7.28f,.95f,2.9f,.03f,1.1f,2.2f,WHITE,M_PLASTIC,0);sw(11.25f,5.985f);for(int i=0;i<2;i++)for(int j=0;j<2;j++)panel(9+i*3.2f,1.6f+j*2.8f,1.2f,.3f);}
  curRoom=4;{shell(14.06f,21.2f,-.25f,6.07f,M_CARPET,{.11f,.12f,.14f});V3 ac={.055f,.058f,.066f};for(int i=0;i<6;i++)B(O,20.96f,.2f,.55f+i*1.0f,.06f,2.4f,.9f,i&1?ac:V3{.09f,.095f,.105f},M_FABRIC,.02f);for(int i=0;i<4;i++)led(O,20.92f,.3f,1.05f+i*1.0f,.02f,2.2f,.02f,i&1?WLED:NEON);
   tableQ(18.6f,2.9f,1.0f,2.4f);chair({17.6f,2.2f,1},{.05f,.05f,.055f});chair({17.6f,3.6f,1},{.05f,.05f,.055f});chair({19.7f,2.2f,3},{.05f,.05f,.055f});chair({19.7f,3.6f,3},{.05f,.05f,.055f});reg(K_MIC,{18.6f,1.0f,2.9f});sw(18.25f,5.985f);
   Place d={15.0f,2.8f,3};desk(d,1.8f,.8f,OAK);monitor(d,-.4f,-.2f,10);monitor(d,.4f,-.2f,9);keyb(d,0,.16f);chair({15.75f,2.8f,3},{.055f,.085f,.13f});sofa({16.0f,5.55f,0},1.7f,RED);for(int i=0;i<2;i++)for(int j=0;j<2;j++)panel(16+i*3.2f,1.6f+j*2.8f,1.2f,.3f);}
  curRoom=5;{V3 gw={.115f,.12f,.13f};shell(1.9f,21.2f,8.65f,17.25f,M_CARPET,CARP);wall(0,17.125f,.25f,1.85f,21.25f,0,0,gw,0);wall(1,1.975f,.15f,8.65f,17,0,0,gw,0);for(int k=0;k<11;k++)B(O,2.2f+k*1.85f,0,16.98f,.04f,H,.04f,WAL,M_METAL,0);
   Box*k0=&boxes[nBox];sofa({5.4f,16.45f,0},5.6f,COGN);sofa({11.2f,16.45f,0},5.6f,COGN);sofa({2.6f,12.9f,1},4.4f,COGN);for(Box*q=k0;q<&boxes[nBox];q++)if(q->mat==M_FABRIC)q->mat=M_LEATHER;sideT(4.2f,15.55f,.62f);sideT(6.6f,15.55f,.62f);sideT(10.2f,15.55f,.62f);sideT(12.3f,15.55f,.62f);sideT(3.6f,12.4f,.62f);
   for(int i=0;i<6;i++){Place d={16.4f+(i%3)*1.75f,i<3?11.0f:14.6f,i<3?0:2};desk(d,1.4f,.75f,OAK);monitor(d,-.25f,-.15f,9);keyb(d,-.25f,.14f);B(d,.45f,.75f,.05f,.18f,.05f,.22f,BLACK,M_PLASTIC,.012f);V3 q=at(d,.45f,.85f,.05f);reg(K_PHONE,q);chair({d.x,i<3?11.75f:13.85f,i<3?0:2},i&1?V3{.055f,.085f,.13f}:V3{.09f,.09f,.10f});}
   frame({2.06f,10.0f,1},1.4f,.8f,1.2f,24);frame({20.98f,12.8f,3},2.2f,1.24f,1.0f,25);sw(3.8f,8.67f);sw(12.7f,8.67f);for(int i=0;i<5;i++)for(int j=0;j<3;j++)panel(4+i*3.7f,10.1f+j*2.7f,1.2f,.3f);}
  curRoom=6;{shell(-5.2f,-1.9f,8.65f,11.25f,M_CARPET,CARP);wall(0,11.125f,.25f,-5.25f,-1.85f,0,0,WALL,0);wall(1,-5.125f,.15f,8.65f,11,0,0,WALL,0);wall(1,-1.925f,.15f,8.65f,11,0,0,WALL,0);for(int r=0;r<4;r++){B(O,-3.5f,.3f+r*.55f,10.75f,2.8f,.03f,.4f,STEEL,M_METAL,.004f);for(int i=0;i<6;i++)B(O,-4.65f+i*.46f,.33f+r*.55f,10.75f,.36f,.26f+.05f*((i+r)%3),.32f,(i+r)%2?V3{.45f,.32f,.18f}:V3{.20f,.22f,.25f},M_PLASTIC,.012f);}panel(-3.5f,9.8f,.8f,.3f);sw(-2.9f,8.67f);}
  // ---------- 3. KAT ----------
  FY=F3;curRoom=7;
  shell(-7.2f,21.2f,-.25f,9.2f,M_CARPET,CARP);
  {static const float c[]={-5,-1.8f,1.8f,5,8.8f,12,15.4f,18.7f};winRow(-7.25f,21.25f,c,8,WALL);}
  wall(1,-7.125f,.25f,0,9.25f,ELV,1,WALL,0);wall(1,21.125f,.25f,0,9.25f,0,0,{.40f,.395f,.385f},0);{Open o[]={{.9f,1.9f,0,2.15f},{12,14.4f,0,2.4f}};wall(0,9.125f,.25f,-7,21,o,2,{.075f,.085f,.10f},0);dway(0,9.125f,.9f,.25f,DOORC);sign({2.5f,8.985f,0},6);}
  // 3. kat çıkışı: üst yola açılan cam kapı
  B(O,11.97f,0,9.125f,.06f,2.45f,.3f,WAL,M_METAL);B(O,14.43f,0,9.125f,.06f,2.45f,.3f,WAL,M_METAL);hinge(K_DOOR,12.0f,.02f,9.2f,1.19f,2.36f,.04f,0,1.5f,{.2f,.25f,.28f},20,true,12.7f,9.2f);hinge(K_DOOR,14.4f,.02f,9.2f,1.19f,2.36f,.04f,3.14159f,-1.5f,{.2f,.25f,.28f},20,true,13.7f,9.2f);B(O,13.2f,0,8.3f,2.2f,.015f,1.2f,{.08f,.08f,.09f},M_CARPET,0).solid=0;
  {static const float q[][2]={{9.6f,1.7f},{16.6f,1.7f}};for(auto&a:q){sofa({a[0],a[1],2},2.2f,RED);sofa({a[0],a[1]+2.6f,0},2.2f,RED);Place t={a[0],a[1]+1.3f,0};B(t,0,.36f,0,1.1f,.04f,.6f,WAL,M_WOOD,.012f);for(int i=0;i<4;i++)B(t,(i&1)?.48f:-.48f,0,(i&2)?.24f:-.24f,.05f,.36f,.05f,WAL,M_WOOD);sideT(a[0]+1.4f,a[1]);}cafe(12.9f,2.6f,4,ORNG);cafe(19.6f,6.6f,4,ORNG);cafe(16.8f,7.2f,2,{.13f,.14f,.16f});rock(8.2f,5.8f,.46f);rock(14.9f,5.8f,.46f);rock(19.2f,2.8f,.46f);shelf({9.6f,8.83f,0},2.6f,5,WAL,77);shelf({20.8f,3.6f,3},2.6f,5,WAL,78);frame({17.6f,8.98f,0},2.4f,1.35f,.95f,24);sw(11.6f,8.98f);sw(-.2f,8.98f);reg(K_TEA,{5.9f,FY+1.2f,7.35f});}
  elevator();
  {Place s={-6.97f,5.7f,1};Box&b=B(s,0,1.5f,0,.7f,.35f,.02f,WAL,M_WOOD,.003f);texd(b,13,faceOf(s,4));}
  {Place r={-2.2f,7.5f,0};B(r,0,0,0,2.8f,1.02f,.5f,OAK,M_WOOD,.012f);B(r,0,1.02f,-.04f,2.95f,.05f,.64f,{.75f,.73f,.70f},M_TILE,.012f);for(int i=0;i<13;i++)B(r,-1.26f+i*.21f,.06f,-.255f,.05f,.9f,.03f,WAL,M_WOOD,.006f);
   Place m={-2.2f,7.62f,0};B(m,.5f,1.07f,0,.4f,.24f,.02f,BLACK,M_PLASTIC,.005f);Place s={-2.2f,8.98f,0};Box&b=B(s,0,1.75f,0,2.4f,.6f,.03f,WAL,M_WOOD,.004f);texd(b,5,4);}
  led(O,-2.2f,.03f,7.23f,2.7f,.025f,.02f,NEON);led(O,7,2.93f,8.98f,27.8f,.02f,.02f,NEON);
  // Çayhanem
  {Place c={5.0f,7.4f,0};B(c,0,0,0,3.4f,.98f,.55f,GREEN,M_WOOD,.012f);B(c,0,.98f,-.03f,3.5f,.05f,.68f,WAL,M_WOOD,.012f);for(int i=0;i<8;i++)B(c,-1.47f+i*.42f,.12f,-.28f,.36f,.74f,.02f,{.075f,.085f,.095f},M_WOOD,.008f);
   Place s={5.0f,8.98f,0};Box&b=B(s,0,2.2f,0,2.4f,.6f,.03f,WAL,M_WOOD,.004f);texd(b,4,4);
   Place k={5.0f,8.72f,0};B(k,0,0,0,3.6f,.9f,.55f,OAK,M_WOOD,.01f);B(k,0,.9f,0,3.6f,.04f,.58f,{.75f,.73f,.70f},M_TILE,.01f);B(k,0,1.42f,.12f,3.0f,.03f,.26f,OAK,M_WOOD);B(k,0,1.82f,.12f,3.0f,.03f,.26f,OAK,M_WOOD);
   Place m={20.97f,6.8f,3};frame(m,.8f,1.06f,1.05f,15);}
  for(int i=0;i<3;i++){float x=i==0?3.4f:i==1?5.6f:4.6f,z=i==0?4.6f:i==1?1.9f:3.1f;if(i==2)continue;Place t={x,z,0};B(t,0,.70f,0,.8f,.04f,.8f,WAL,M_WOOD,.012f);B(t,0,.03f,0,.08f,.67f,.08f,BLACK,M_METAL);B(t,0,0,0,.5f,.03f,.5f,BLACK,M_METAL,.01f);
    for(int k=0;k<2;k++){Place c={x+(k?.62f:-.62f),z,k?1+2:1};c.r=k?3:1;/* yüzler masaya */woodChair(c,ORNG);}}
  // misafir köşesi
  {Place a={-3.6f,1.5f,2},b={-3.6f,4.3f,0},t={-3.6f,2.9f,0};sofa(a,2.2f,RED);sofa(b,2.2f,RED);sideT(-2.2f,1.4f);sideT(-5.0f,4.35f);
   B(t,0,.36f,0,1.1f,.04f,.6f,WAL,M_WOOD,.012f);for(int i=0;i<4;i++)B(t,(i&1)?.48f:-.48f,0,(i&2)?.24f:-.24f,.05f,.36f,.05f,WAL,M_WOOD);}
  {Place s={-6.8f,3.2f,1};shelf(s,2.4f,5,OAK,31);}
  for(int s=0;s<2;s++){Place c={s?1.3f:-.6f,5.6f,0};if(s)continue;rock(c.x,c.z,.46f);}
  rock(2.05f,2.6f,.46f);for(int k=0;k<2;k++)beam(-7,21,k?6.4f:3.6f,{.20f,.018f,.015f});
  for(int i=0;i<8;i++)for(int j=0;j<3;j++)panel(-5.2f+i*3.5f,1.6f+j*2.8f,1.2f,.3f);
  curRoom=8;{shell(-3.2f,7.1f,9.2f,15.75f,M_CARPET,CARP);wall(0,15.625f,.25f,-3.25f,7.15f,0,0,WALL,0);wall(1,-3.125f,.25f,9.25f,15.5f,0,0,WALL,0);wall(1,7.025f,.25f,9.25f,15.5f,0,0,{.40f,.395f,.385f},0);frame({6.88f,12.4f,3},2.8f,1.57f,.9f,24);tableQ(5.6f,12.4f,.7f,1.6f);chair({6.2f,12.4f,3},{.05f,.05f,.055f});for(int r=0;r<4;r++)for(int i=0;i<4;i++){float x=2.9f-r*1.45f,z=10.3f+i*1.4f;tableQ(x+.55f,z,.45f,1.1f);woodChair({x,z,1},(r+i)&1?ORNG:V3{.13f,.14f,.16f});}reg(K_BOARD,{6.8f,FY+1.5f,14.6f});B(O,6.87f,.95f,14.6f,.03f,1.0f,1.3f,WHITE,M_PLASTIC,0);sw(2.2f,9.27f);for(int i=0;i<3;i++)for(int j=0;j<2;j++)panel(-1.2f+i*3.2f,10.9f+j*3,1.2f,.3f);}
  buildMore();
}

static void floorSign(int slot){Place s={-6.97f,5.7f,1};Box&b=B(s,0,1.5f,0,.7f,.35f,.02f,WAL,M_WOOD,.003f);texd(b,slot,faceOf(s,4));}
static void bunk(float x,float z,int r,V3 c){Place p={x,z,r};reg(K_BED,{x,FY+.6f,z},0,0);V3 m={.12f,.13f,.14f};for(int i=0;i<4;i++)B(p,(i&1)?.44f:-.44f,0,(i&2)?.98f:-.98f,.05f,1.75f,.05f,m,M_METAL,.01f);
  for(int k=0;k<2;k++){float y=.32f+k*.98f;B(p,0,y,0,.88f,.06f,1.96f,m,M_METAL);B(p,0,y+.06f,0,.84f,.15f,1.90f,WHITE,M_FABRIC,.05f);B(p,0,y+.14f,-.28f,.88f,.11f,1.34f,c,M_FABRIC,.045f);B(p,0,y+.20f,.70f,.56f,.12f,.34f,WHITE,M_FABRIC,.055f);}
  B(p,.44f,1.62f,-.3f,.03f,.03f,1.3f,m,M_METAL);for(int i=0;i<4;i++)B(p,-.47f,.35f+i*.27f,-.78f,.03f,.03f,.36f,m,M_METAL);}
static void locker(Place p,V3 c){V3 ic=c*.7f;B(p,-.195f,.06f,0,.012f,1.9f,.46f,ic,M_METAL,0);B(p,.195f,.06f,0,.012f,1.9f,.46f,ic,M_METAL,0);B(p,0,.06f,.22f,.40f,1.9f,.012f,ic,M_METAL,0);B(p,0,1.95f,0,.40f,.012f,.46f,ic,M_METAL,0);B(p,0,.06f,0,.40f,.012f,.46f,ic,M_METAL,0);B(p,0,1.55f,0,.38f,.012f,.42f,ic,M_METAL,0);V3 k=at(p,0,0,0);Box&bl=raw({k.x-.23f,FY,k.z-.2f},{k.x+.23f,FY+1.9f,k.z+.2f},BLACK,M_LEAF);bl.solid=1;
  int sd=(int)(p.z*7);B(p,0,.80f,.05f,.26f,.62f,.10f,sd%3==0?V3{.05f,.07f,.12f}:sd%3==1?V3{.30f,.32f,.34f}:V3{.03f,.03f,.035f},M_FABRIC,.04f);B(p,0,.10f,.0f,.26f,.14f,.24f,V3{.35f,.20f,.08f},M_LEATHER,.03f);
  V3 q=at(p,-.195f,0,-.235f),e=at(p,0,0,-.235f);hinge(K_CAB,q.x,.07f,q.z,.385f,1.88f,.016f,p.r==3?1.5708f:0,p.r==3?1.8f:-1.8f,c,0,false,e.x,e.z);}
static void wardrobe(Place w,float ww){B(w,0,.05f,.26f,ww,2.1f,.02f,WHITE,M_PLASTIC,0);B(w,-ww/2,.05f,0,.025f,2.1f,.54f,WHITE,M_PLASTIC,0);B(w,ww/2,.05f,0,.025f,2.1f,.54f,WHITE,M_PLASTIC,0);B(w,0,2.13f,0,ww,.025f,.54f,WHITE,M_PLASTIC,0);B(w,0,.05f,0,ww,.05f,.54f,WHITE,M_PLASTIC,0);B(w,0,1.72f,.02f,ww-.03f,.02f,.48f,WHITE,M_PLASTIC,0);B(w,0,1.62f,0,ww-.04f,.025f,.025f,STEEL,M_METAL,0);V3 a=at(w,0,0,0);Box&bl=raw({a.x-ww/2,FY,a.z-.27f},{a.x+ww/2,FY+2.1f,a.z+.27f},BLACK,M_LEAF);bl.solid=1;
  for(int i=0;i<9;i++){static const V3 cc[5]={{.03f,.03f,.035f},{.06f,.09f,.16f},{.5f,.5f,.5f},{.35f,.28f,.2f},{.2f,.21f,.23f}};B(w,-ww/2+.14f+i*(ww-.28f)/8,.75f+.1f*(i%2),0,.07f,.85f-.1f*(i%2),.40f,cc[i%5],M_FABRIC,.025f);}for(int i=0;i<4;i++)B(w,-ww/2+.25f+i*.4f,1.745f,0,.30f,.12f+.04f*(i%3),.32f,i%2?V3{.5f,.5f,.52f}:V3{.055f,.085f,.13f},M_FABRIC,.03f);
  for(int i=0;i<3;i++){float x=-ww/2+i*ww/3;V3 q=at(w,x+.01f,0,-.285f),e=at(w,x+ww/6,0,-.285f);hinge(K_CAB,q.x,.10f,q.z,ww/3-.02f,2.0f,.022f,0,-1.65f,WHITE,0,false,e.x,e.z);}}
static void steelTable(Place p,float w,float d){V3 c={.50f,.51f,.53f};B(p,0,.86f,0,w,.04f,d,c,M_METAL,.008f);B(p,0,.25f,0,w-.08f,.03f,d-.08f,c,M_METAL,.005f);for(int i=0;i<4;i++)B(p,(i&1)?w/2-.05f:-w/2+.05f,0,(i&2)?d/2-.05f:-d/2+.05f,.04f,.86f,.04f,c,M_METAL,.008f);}
static void cushion(float x,float z,V3 c){Place p={x,z,0};B(p,0,.0f,0,.52f,.07f,.52f,c,M_FABRIC,.03f).solid=0;}
const float SLP=5.9f,BZ=38,BSC=1.45f;
static inline float outH(float z){float t=Clamp((z-15)/(BZ-15),0,1);return SLP*(t*t*(3-2*t)*.6f+t*.4f);}
static void buildMore(){Place O={0,0,0};V3 dg={.075f,.085f,.10f};
  // ---------- 4. KAT: sohbet salonu + Asosyal ----------
  FY=-40;curRoom=9;
  shell(-7.2f,16.1f,-.25f,15.25f,M_CARPET,{.095f,.105f,.125f});
  {static const float c[]={-5,-1.6f,1.8f,5.2f,8.6f,12};winRow(-7.25f,16.05f,c,6,WALL);}
  wall(1,-7.125f,.25f,0,15.25f,ELV,1,WALL,0);wall(0,15.125f,.25f,-7,16.1f,0,0,{.12f,.125f,.135f},0);{Open o[]={{.8f,1.8f,0,2.15f}};wall(1,16.075f,.15f,0,15,o,1,dg,0);dway(1,16.075f,.8f,.15f,DOORC);}sw(-6.98f,8.9f);sw(15.97f,2.1f);
  elevator();floorSign(16);
  {B(O,14.3f,0,7.5f,3.4f,.30f,8.0f,{.62f,.36f,.07f},M_WOOD,.012f);raw({15.90f,FY+.30f,4.0f},{15.985f,FY+2.75f,11.0f},{.20f,.20f,.21f},M_SCRAP,.004f);
   Box*k0=&boxes[nBox];Place d={14.45f,7.5f,3};FY+=.30f;B(d,0,.71f,0,2.5f,.05f,.85f,{.30f,.16f,.08f},M_WOOD,.01f);B(d,0,.08f,-.36f,2.3f,.60f,.03f,{.42f,.31f,.19f},M_WOOD,.006f);for(int q=-1;q<2;q+=2)B(d,q*1.18f,0,0,.06f,.71f,.78f,{.12f,.125f,.13f},M_METAL,.008f);
   for(int i=0;i<6;i++)B(d,.55f+i*.045f,.76f,-.10f,.042f,.26f,.19f,{.45f,.02f,.02f},M_LEATHER,0);B(d,-.35f,.76f,-.02f,.34f,.015f,.24f,{.35f,.36f,.38f},M_METAL,0);B(d,-.35f,.77f,-.15f,.34f,.22f,.012f,{.06f,.09f,.20f},M_METAL,0);B(d,.08f,.76f,.12f,.30f,.03f,.21f,WHITE,M_PLASTIC,.004f);chair({15.18f,7.5f,3},{.045f,.045f,.05f});FY-=.30f;reg(K_MIC,{14.4f,FY+1.2f,7.2f});(void)k0;
   Place s={15.985f,2.95f,3};B(s,0,.95f,0,1.24f,.74f,.03f,BLACK,M_PLASTIC,.006f);Box&b=B(s,0,.98f,-.012f,1.2f,.68f,.02f,{.02f,.02f,.02f},M_PLASTIC,0);texd(b,24,faceOf(s,4));}
  for(int s=0;s<2;s++)B(O,15.7f,1.9f,s?12.0f:3.7f,.24f,.62f,.32f,BLACK,M_PLASTIC,.02f);
  rock(-5.8f,3.6f,.5f);rock(-5.8f,11.4f,.5f);rock(4,13.2f,.5f);rock(11,1.6f,.5f);for(int k=0;k<5;k++)beam(-7,16,1.9f+k*2.8f,{.22f,.018f,.015f});
  {Place s={-3.2f,14.83f,0};shelf(s,3.0f,5,WAL,57);shelf({9,14.83f,0},3.0f,5,WAL,58);Place f={1,14.98f,0};frame(f,2.4f,1.35f,.95f,25);}
  for(int i=0;i<5;i++)for(int j=0;j<3;j++)ring(-4.9f+i*4.1f,2.6f+j*4.6f,2.6f,1.9f);
  curRoom=10;shell(16.1f,24.85f,-.25f,9.2f,M_CARPET,{.11f,.115f,.15f});
  {static const float c[]={18.6f,22.2f};winRow(16.0f,24.85f,c,2,WALL);wall(0,9.125f,.25f,16,24.85f,0,0,WALL,0);}wall(1,24.725f,.25f,0,9.25f,0,0,{.07f,.065f,.12f},0);
  for(int i=0;i<4;i++){Place dd={24.05f,1.5f+i*1.75f,1};desk(dd,1.5f,.8f,OAK);monitor(dd,-.33f,-.2f,i==1?10:11);monitor(dd,.36f,-.2f,i==1?11:10);keyb(dd,0,.16f);Place c={23.32f,dd.z,1};chair(c,i&1?V3{.055f,.085f,.13f}:V3{.09f,.09f,.10f});}
  {Place s={24.58f,4.1f,3};Box&b=B(s,0,2.2f,0,1.9f,.36f,.03f,{.07f,.065f,.12f},M_WOOD,.004f);texd(b,21,faceOf(s,4));}
  {Place a={18.2f,3.4f,1},b={18.2f,4.8f,1};B(a,0,.0f,0,.85f,.42f,.85f,ORNG,M_FABRIC,.18f);B(b,0,0,0,.85f,.42f,.85f,{.22f,.20f,.36f},M_FABRIC,.18f);
   reg(K_SIT,{18.2f,FY+.40f,3.4f},1.57f);reg(K_SIT,{18.2f,FY+.40f,4.8f},1.57f);reg(K_BOARD,{16.3f,FY+1.5f,5.6f});Place w={16.19f,5.6f,1};w.r=1;B(w,0,.95f,0,1.6f,1.05f,.03f,STEEL,M_METAL,.006f);Box&q=B(w,0,.98f,-.012f,1.54f,.99f,.02f,WHITE,M_PLASTIC,0);texd(q,14,faceOf(w,4));Place s={19.4f,8.83f,0};shelf(s,2.2f,4,OAK,12);}
  led(O,24.585f,1.72f,4.1f,.02f,.03f,7.4f,WLED);led(O,24.585f,.62f,4.1f,.02f,.03f,7.4f,NEON);sofa({21.6f,8.5f,0},1.7f,RED);sw(16.17f,2.1f);for(int i=0;i<2;i++)for(int j=0;j<3;j++)panel(18.6f+i*3.6f,1.6f+j*2.8f,1.2f,.3f);
  // ---------- 1. KAT: mutfak + personel girişi ----------
  FY=-60;curRoom=11;V3 tile={.62f,.60f,.55f};
  shell(-1.98f,7.2f,-.25f,9.2f,M_TILE,{.46f,.44f,.40f});
  {Open o[]={{-1.0f,1.2f,1.25f,2.6f},{2.4f,4.6f,1.25f,2.6f}};wall(0,-.125f,.25f,-1.98f,7.25f,o,2,WALL,0);for(auto&w:o){Place q={0,0,0};float a=w.a,b=w.b;V3 m={.045f,.047f,.052f};B(q,(a+b)/2,1.25f,-.08f,b-a,.05f,.07f,m,M_METAL);B(q,(a+b)/2,2.55f,-.08f,b-a,.05f,.07f,m,M_METAL);B(q,a+.03f,1.25f,-.08f,.05f,1.35f,.07f,m,M_METAL);B(q,b-.03f,1.25f,-.08f,.05f,1.35f,.07f,m,M_METAL);B(q,(a+b)/2,1.25f,-.08f,.05f,1.35f,.07f,m,M_METAL);}}
  {Open o[]={{7.0f,8.0f,0,2.15f}};wall(1,7.125f,.25f,0,9.25f,o,1,{.70f,.70f,.66f},0);dway(1,7.125f,7.0f,.25f,DOORC);}wall(0,9.125f,.25f,-7,21,0,0,WALL,0);{Open o[]={{7.0f,8.0f,0,2.15f}};wall(1,-1.98f,.15f,0,9,o,1,WALL,0);dway(1,-1.98f,7.0f,.15f,DOORC);}sw(-1.88f,6.6f);
  {Place c={2.4f,.36f,2};{V3 sc={.42f,.43f,.45f};B(c,0,.02f,.29f,8.4f,.84f,.03f,sc,M_METAL,0);B(c,0,.08f,0,8.4f,.03f,.60f,sc,M_METAL,0);B(c,0,.46f,.04f,8.36f,.02f,.5f,sc,M_METAL,0);B(c,0,0,-.24f,8.4f,.10f,.04f,BLACK,M_METAL,0);for(int i=0;i<13;i++)B(c,-4.2f+i*.7f,.02f,0,.02f,.84f,.60f,sc,M_METAL,0);Box&bl=raw({-1.8f,FY,.05f},{6.6f,FY+.85f,.68f},BLACK,M_LEAF);bl.solid=1;for(int i=0;i<24;i++)B(c,-4.02f+i*.35f,i%2?.48f:.11f,.05f,.16f+.05f*(i%3),.14f+.04f*(i%4),.2f,i%3==0?V3{.6f,.6f,.58f}:i%3==1?V3{.45f,.12f,.06f}:V3{.10f,.22f,.30f},M_PLASTIC,.02f);}B(c,0,.86f,0,8.5f,.04f,.68f,{.30f,.30f,.31f},M_TILE,.008f);B(O,2.4f,.90f,.015f,8.4f,.34f,.02f,tile,M_TILE,0);for(int i=0;i<12;i++){V3 q=at(c,-4.18f+i*.7f+.02f,0,-.31f),e=at(c,-3.85f+i*.7f,0,-.31f);hinge(K_CAB,q.x,.11f,q.z,.665f,.73f,.02f,3.14159f,-1.6f,{.56f,.57f,.59f},1,false,e.x,e.z);}for(int i=0;i<2;i++){B(O,.2f+i*4.2f,.905f,.36f,.55f,.006f,.40f,{.20f,.205f,.21f},M_METAL,0);reg(K_SINK,{.2f+i*4.2f,FY+1.0f,.36f},0,0);}
   Place s={6.66f,3.0f,3};B(s,0,0,0,2.4f,.9f,.72f,{.40f,.41f,.43f},M_METAL,.012f);for(int i=0;i<4;i++)B(s,-.85f+i*.57f,.90f,0,.46f,.03f,.5f,BLACK,M_METAL,.008f);B(s,0,1.95f,.02f,2.5f,.35f,.8f,{.50f,.51f,.53f},M_METAL,.03f);B(s,0,2.3f,.2f,.5f,.7f,.4f,{.50f,.51f,.53f},M_METAL,.01f);for(int i=0;i<4;i++)B(s,-.85f+i*.57f,.68f,-.37f,.05f,.05f,.03f,BLACK,M_PLASTIC,.012f);for(int k=0;k<2;k++){V3 q=at(s,k?.10f:-1.0f,0,-.37f),e=at(s,k?.55f:-.55f,0,-.37f);hinge(K_CAB,q.x,.12f,q.z,.9f,.48f,.025f,1.5708f,1.5f,BLACK,1,false,e.x,e.z);}for(int k=0;k<3;k++)reg(K_POT,{6.66f,FY+1.25f,2.15f+k*.57f});}
  {Place i={3.0f,2.9f,0};steelTable(i,3.0f,.95f);B(i,-.9f,.90f,0,.55f,.03f,.36f,OAK,M_WOOD,.01f);{V3 sc={.62f,.63f,.65f};Place f={6.6f,5.4f,3};B(f,0,.05f,.36f,1.4f,2.05f,.03f,sc,M_METAL,0);B(f,-.69f,.05f,0,.03f,2.05f,.72f,sc,M_METAL,0);B(f,.69f,.05f,0,.03f,2.05f,.72f,sc,M_METAL,0);B(f,0,.05f,0,.02f,2.05f,.70f,WHITE,M_PLASTIC,0);B(f,0,2.08f,0,1.4f,.03f,.72f,sc,M_METAL,0);B(f,0,.05f,0,1.4f,.05f,.72f,sc,M_METAL,0);B(f,0,2.05f,.2f,1.2f,.02f,.1f,{1,.98f,.95f},M_EMIT,0);Box&bl=raw({6.22f,FY,4.7f},{6.98f,FY+2.1f,6.1f},BLACK,M_LEAF);bl.solid=1;
    for(int r=0;r<4;r++){B(f,0,.45f+r*.40f,.02f,1.36f,.015f,.64f,{.75f,.80f,.82f},M_PLASTIC,0);}for(int r=0;r<5;r++)for(int i=0;i<8;i++){static const V3 fc[6]={{.70f,.70f,.66f},{.55f,.06f,.04f},{.12f,.32f,.07f},{.70f,.45f,.05f},{.85f,.85f,.82f},{.20f,.12f,.35f}};float hh=.12f+.05f*((i*3+r)%4);B(f,-.58f+i*.165f+(i>3?.02f:0),r?.465f+(r-1)*.40f:.10f,.02f+.08f*((i+r)&1),.10f+.02f*(i%2),hh,.12f,fc[(i*5+r*2)%6],M_PLASTIC,.025f);}
    for(int k=0;k<2;k++){V3 q=at(f,k?.70f:-.70f,0,-.37f),e=at(f,k?.35f:-.35f,0,-.37f);hinge(K_FRIDGE,q.x,.06f,q.z,.695f,2.03f,.05f,k?-1.5708f:1.5708f,k?-1.75f:1.75f,sc,1,false,e.x,e.z);}}
   Place t={2.6f,6.7f,0};B(t,0,.72f,0,4.6f,.045f,.95f,OAK,M_WOOD,.012f);for(int s=-1;s<2;s+=2){B(t,s*1.9f,0,0,.10f,.72f,.75f,WAL,M_WOOD,.012f);B(t,0,.43f,s*.82f,4.5f,.05f,.32f,OAK,M_WOOD,.012f);for(int k=-1;k<2;k+=2)B(t,k*1.9f,0,s*.82f,.08f,.43f,.26f,WAL,M_WOOD);}
   Place h={1.0f,8.98f,0};Box&b=B(h,0,2.0f,0,1.4f,.7f,.03f,WAL,M_WOOD,.004f);texd(b,22,4);Place k={4.6f,8.8f,0};shelf(k,.1f,1,OAK,3);for(int r=0;r<4;r++)B(k,0,.4f+r*.5f,0,3.2f,.03f,.36f,STEEL,M_METAL,.005f);for(int s=-1;s<2;s++)B(k,s*1.58f,0,.1f,.04f,2.0f,.04f,STEEL,M_METAL);for(int r=0;r<4;r++)for(int i=0;i<7;i++){float w=.22f+.05f*((i*r+i)%3);B(k,-1.35f+i*.44f,.43f+r*.5f,0,w,.18f+.06f*((i+r)%3),.26f,(i+r)%3==0?V3{.45f,.32f,.18f}:(i+r)%3==1?V3{.55f,.50f,.40f}:V3{.12f,.26f,.21f},M_PLASTIC,.015f);}}
  for(int i=0;i<3;i++)for(int j=0;j<3;j++)panel(-.2f+i*2.9f,1.5f+j*2.9f,1.2f,.3f);
  curRoom=13;{shell(7.1f,21.2f,-.25f,9.2f,M_CARPET,CARP);static const float c[]={9.4f,12.8f,16.2f,19.6f};winRow(7.2f,21.25f,c,4,WALL);wall(1,21.125f,.25f,0,9.25f,0,0,{.40f,.395f,.385f},0);for(int a=0;a<2;a++)for(int b=0;b<2;b++){float x=10.9f+a*5.8f,z=2.7f+b*3.5f;tableQ(x,z,4.4f,.95f);for(int k=0;k<10;k++)woodChair({x-1.8f+(k%5)*.9f,k<5?z-.8f:z+.8f,k<5?2:0},(k+a)&1?ORNG:V3{.13f,.14f,.16f});}rock(13.8f,8.4f,.46f);rock(13.8f,.6f,.46f);frame({20.98f,4.5f,3},2.4f,1.35f,.95f,24);frame({17.5f,8.98f,0},.8f,1.06f,1.05f,15);frame({10.4f,8.98f,0},2.0f,1.12f,1.0f,25);sw(7.27f,6.6f);reg(K_TEA,{20.6f,FY+1.2f,8.4f});B(O,20.4f,0,8.4f,1.2f,.95f,.7f,GREEN,M_WOOD,.012f);for(int i=0;i<4;i++)for(int j=0;j<3;j++)panel(9+i*3.6f,1.5f+j*2.9f,1.2f,.3f);}
  curRoom=12;shell(-7.2f,-1.98f,-.25f,9.2f,M_CARPET,CARP);
  {Open o[]={{-5.2f,-3.6f,0,2.3f}};wall(0,-.125f,.25f,-7.25f,-1.98f,o,1,WALL,0);V3 m={.10f,.10f,.11f};for(int k=0;k<2;k++)B(O,k?-3.58f:-5.22f,0,-.125f,.06f,2.34f,.30f,m,M_METAL);B(O,-4.4f,2.28f,-.125f,1.7f,.06f,.30f,m,M_METAL);B(O,-4.4f,0,.8f,1.7f,.015f,.9f,{.10f,.10f,.11f},M_CARPET,0).solid=0;
   hinge(K_DOOR,-5.19f,.02f,-.2f,.79f,2.24f,.04f,0,-1.5f,{.2f,.25f,.28f},20,true,-4.75f,-.2f);hinge(K_DOOR,-3.61f,.02f,-.2f,.79f,2.24f,.04f,3.14159f,1.5f,{.2f,.25f,.28f},20,true,-4.05f,-.2f);sw(-3.3f,.02f);reg(K_SHOE,{-6.7f,FY+.7f,2.6f});reg(K_SIT,{-3.6f,FY+.45f,1.9f},-1.57f);reg(K_SIT,{-3.6f,FY+.45f,2.9f},-1.57f);}
  wall(1,-7.125f,.25f,0,9.25f,ELV,1,WALL,0);elevator();floorSign(17);
  for(int i=0;i<7;i++){Place l={-2.31f,1.1f+i*.41f,3};locker(l,i%3?V3{.30f,.32f,.34f}:V3{.055f,.085f,.13f});}
  {Place b={-3.6f,2.4f,1};B(b,0,.40f,0,1.9f,.05f,.36f,OAK,M_WOOD,.01f);for(int s=-1;s<2;s+=2)B(b,s*.8f,0,0,.05f,.40f,.30f,BLACK,M_METAL);Place r={-6.8f,2.6f,1};for(int k=0;k<4;k++)B(r,0,.10f+k*.26f,0,1.8f,.02f,.32f,OAK,M_WOOD);for(int s=-1;s<2;s+=2)B(r,s*.9f,0,0,.03f,1.0f,.32f,OAK,M_WOOD);
   for(int k=0;k<3;k++)for(int i=0;i<6;i++)for(int j=0;j<2;j++)if((i*3+k)%4)B(r,-.74f+i*.29f+j*.1f,.12f+k*.26f,-.02f,.085f,.085f,.25f,(i+k)%3?V3{.05f,.04f,.035f}:V3{.40f,.38f,.35f},M_LEATHER,.025f);Place f={-4.4f,8.98f,0};frame(f,.9f,1.2f,1.0f,8);}
  panel(-4.5f,1.8f,1.2f,.3f);panel(-4.5f,4.6f,1.2f,.3f);panel(-4.5f,7.4f,1.2f,.3f);
  // ---------- 2. KAT: vakıf odaları ----------
  FY=-80;
  for(int r=0;r<4;r++){curRoom=14+r;float x0=-7+7*r,sx=x0+3.5f;shell(r?x0:-7.2f,r==3?21.2f:x0+7,-.25f,6.07f,M_CARPET,CARP);{float c[1]={sx};winRow(r?x0:-7.25f,r==3?21.25f:x0+7,c,1,WALL);}
    Open d[]={{sx-.5f,sx+.5f,0,2.15f}};wall(0,6.075f,.15f,x0,x0+7,d,1,WALL,0);dway(0,6.075f,sx-.5f,.15f,DOORC,-1);if(r==3)wall(1,21.125f,.25f,0,8.65f,0,0,WALL,0);else wall(1,x0+7,.14f,0,6,0,0,WALL,0);if(!r)wall(1,-7.125f,.25f,0,8.65f,ELV,1,WALL,0);
    V3 c=r&1?V3{.20f,.23f,.28f}:V3{.055f,.085f,.13f};bunk(x0+.65f,1.5f,2,c);bunk(x0+.65f,3.9f,2,c);bunk(x0+6.35f,1.5f,2,c);bunk(x0+6.35f,3.9f,2,c);
    Box&g=B(O,sx,0,3.0f,2.6f,.012f,1.8f,{.20f,.22f,.24f},M_CARPET,0);texd(g,0,3);g.solid=0;Place t={sx,.75f,2};desk(t,1.3f,.55f,OAK);B(t,.35f,.75f,0,.18f,.16f,.24f,{.30f,.05f,.04f},M_LEATHER,.01f);reg(K_BOOK,{sx-.35f,FY+.9f,.75f});chair({sx,1.45f,0},{.09f,.09f,.10f});wardrobe({x0+1.6f,5.72f,0},1.7f);sw(sx+.75f,5.985f);
    panel(sx,1.6f,1.2f,.3f);panel(sx,4.3f,1.2f,.3f);}
  curRoom=18;shell(-7.2f,21.2f,6.07f,8.65f,M_CARPET,CARP);{Open o[]={{-4.1f,-3.1f,0,2.15f},{4.1f,5.1f,0,2.15f}};wall(0,8.525f,.25f,-7.25f,21.25f,o,2,WALL,0);dway(0,8.525f,-4.1f,.25f,DOORC);dway(0,8.525f,4.1f,.25f,DOORC);}elevator();floorSign(18);
  frame({.2f,8.38f,0},.9f,1.2f,1.0f,7);frame({12,8.38f,0},2.0f,1.12f,1.0f,25);for(int k=0;k<2;k++){float x=k?16.5f:8.2f;Place b={x,8.15f,0};B(b,0,.38f,0,1.3f,.05f,.36f,OAK,M_WOOD,.01f);B(b,-.5f,0,0,.05f,.38f,.32f,WAL,M_WOOD);B(b,.5f,0,0,.05f,.38f,.32f,WAL,M_WOOD);reg(K_SIT,{x-.3f,FY+.43f,8.12f},0);reg(K_SIT,{x+.3f,FY+.43f,8.12f},0);}
  led(O,7,2.9f,8.385f,27.8f,.02f,.02f,NEON);for(float x=-5;x<20;x+=3.3f)panel(x,7.25f,1.2f,.2f);
  curRoom=19;{V3 tl={.60f,.61f,.62f};shell(-6.2f,-.9f,8.65f,12.75f,M_TILE,{.36f,.37f,.38f});wall(0,12.625f,.25f,-6.25f,-.85f,0,0,tl,0);wall(1,-6.125f,.25f,8.65f,12.5f,0,0,tl,0);wall(1,-.925f,.15f,8.65f,12.5f,0,0,tl,0);
   B(O,-1.35f,.72f,10.6f,.62f,.12f,3.2f,WHITE,M_TILE,.02f);B(O,-1.02f,1.15f,10.6f,.02f,1.0f,3.2f,{.75f,.78f,.80f},M_METAL,0);for(int i=0;i<4;i++){B(O,-1.4f,.842f,9.4f+i*.8f,.36f,.006f,.44f,{.35f,.36f,.37f},M_TILE,0);B(O,-1.12f,.84f,9.4f+i*.8f,.03f,.16f,.03f,STEEL,M_METAL,0);B(O,-1.2f,.99f,9.4f+i*.8f,.16f,.025f,.03f,STEEL,M_METAL,0);reg(K_SINK,{-1.35f,FY+1.0f,9.4f+i*.8f},0,1);}
   for(int i=0;i<4;i++)B(O,-5.3f,.08f,9.3f+i*1.08f-.02f,1.4f,1.95f,.04f,{.20f,.21f,.23f},M_PLASTIC,0);for(int i=0;i<3;i++){hinge(K_STALL,-4.6f,.10f,9.32f+i*1.08f,1.02f,1.9f,.03f,1.5708f,-1.4f,ORNG,0,true,-4.6f,9.8f+i*1.08f);B(O,-5.75f,0,9.8f+i*1.08f,.5f,.42f,.36f,WHITE,M_TILE,.05f);B(O,-5.98f,.42f,9.8f+i*1.08f,.16f,.36f,.38f,WHITE,M_TILE,.03f);}panel(-3.4f,9.8f,1.2f,.3f);panel(-3.4f,11.6f,1.2f,.3f);sw(-2.9f,8.67f);}
  curRoom=20;{V3 tl={.60f,.61f,.62f};shell(1.8f,8.2f,8.65f,12.75f,M_TILE,{.36f,.37f,.38f});wall(0,12.625f,.25f,1.75f,8.25f,0,0,tl,0);wall(1,1.875f,.25f,8.65f,12.5f,0,0,tl,0);wall(1,8.125f,.25f,8.65f,12.5f,0,0,tl,0);
   for(int i=0;i<5;i++){float x=2.9f+i*.72f;B(O,x,0,12.2f,.62f,.86f,.58f,WHITE,M_METAL,.012f);B(O,x,.72f,11.905f,.56f,.10f,.01f,{.08f,.085f,.09f},M_PLASTIC,0);B(O,x,.26f,11.908f,.28f,.28f,.01f,{.02f,.02f,.025f},M_PLASTIC,0);hinge(K_WASH,x-.23f,.17f,11.88f,.46f,.46f,.03f,0,-1.6f,{.12f,.125f,.13f},1,false,x,11.88f);}B(O,4.3f,.87f,12.2f,3.7f,.04f,.62f,OAK,M_WOOD,.008f);for(int i=0;i<5;i++)B(O,2.9f+i*.7f,.91f,12.2f,.42f,.10f+.05f*(i%3),.34f,i%2?V3{.6f,.6f,.62f}:V3{.055f,.085f,.13f},M_FABRIC,.03f);tableQ(5.2f,10.2f,2.0f,.8f);wardrobe({7.75f,10.6f,3},1.7f);panel(5,9.8f,1.2f,.3f);panel(5,11.6f,1.2f,.3f);sw(5.4f,8.67f);}
  // ---------- TERAS ----------
  FY=-100;curRoom=21;raw({-7.4f,FY-.3f,-.4f},{21.4f,FY,9.4f},{.33f,.34f,.35f},M_TILE).solid=0;
  {V3 w={.62f,.63f,.65f};raw({-7.4f,FY,-.4f},{21.4f,FY+.95f,-.15f},w,M_PLASTER);raw({21.15f,FY,-.15f},{21.4f,FY+.95f,9.4f},w,M_PLASTER);raw({-7.4f,FY,-.15f},{-7.15f,FY+.95f,6.2f},w,M_PLASTER);raw({-7.4f,FY,8.4f},{-7.15f,FY+.95f,9.4f},w,M_PLASTER);raw({-7.4f,FY,9.15f},{21.4f,FY+.95f,9.4f},w,M_PLASTER);
   for(int i=0;i<2;i++){B(O,7,.95f,i?9.27f:-.27f,28.8f,.05f,.34f,WHITE,M_TILE,.012f);if(i)B(O,21.27f,.95f,4.5f,.34f,.05f,9.4f,WHITE,M_TILE,.012f);else{B(O,-7.27f,.95f,2.95f,.34f,.05f,6.5f,WHITE,M_TILE,.012f);B(O,-7.27f,.95f,8.95f,.34f,.05f,1.1f,WHITE,M_TILE,.012f);}}
   raw({-7.3f,FY,6.2f},{-7.0f,FY+2.7f,6.76f},w,M_PLASTER);raw({-7.3f,FY,7.84f},{-7.0f,FY+2.7f,8.4f},w,M_PLASTER);raw({-7.3f,FY+2.12f,6.76f},{-7.0f,FY+2.7f,7.84f},w,M_PLASTER);raw({-7.4f,FY+2.7f,5.9f},{-5.4f,FY+2.84f,8.7f},w,M_PLASTER);elevator();Place s={-6.97f,6.42f,1};(void)s;Place q={-6.98f,6.4f,1};Box&b=B(q,0,1.5f,0,.5f,.25f,.02f,WAL,M_WOOD,.003f);texd(b,19,faceOf(q,4));B(O,-6.2f,2.655f,7.3f,.7f,.03f,.3f,{1,.88f,.70f},M_EMIT,0);
   // çardak
   {B(O,11.5f,.74f,5.6f,2.74f,.03f,1.52f,{.03f,.10f,.22f},M_WOOD,0);B(O,11.5f,.77f,5.6f,.02f,.15f,1.7f,WHITE,M_FABRIC,0);for(int i=0;i<4;i++)B(O,(i&1)?12.6f:10.4f,0,(i&2)?6.1f:5.1f,.06f,.74f,.06f,BLACK,M_METAL);B(O,11.5f,.771f,5.6f,2.7f,.002f,.02f,WHITE,M_PLASTIC,0);reg(K_PING,{11.5f,FY+.9f,5.6f});
    for(int k=0;k<2;k++){sofa({16.4f+k*0.f,k?5.6f:2.4f,k?0:2},2.6f,CREAM);}Place t2={16.4f,4.0f,0};B(t2,0,.36f,0,1.2f,.04f,.7f,WAL,M_WOOD,.012f);for(int i=0;i<4;i++)B(t2,(i&1)?.5f:-.5f,0,(i&2)?.28f:-.28f,.05f,.36f,.05f,WAL,M_WOOD);for(int i=0;i<4;i++)B(O,(i&1)?18.6f:14.2f,0,(i&2)?6.2f:1.8f,.14f,2.5f,.14f,WAL,M_WOOD,.015f);for(int i=0;i<2;i++)B(O,16.4f,2.5f,i?6.2f:1.8f,5.0f,.16f,.10f,WAL,M_WOOD,.012f);for(int i=0;i<12;i++)B(O,14.1f+i*.42f,2.66f,4.0f,.06f,.12f,4.8f,WAL,M_WOOD,.01f);for(int i=0;i<2;i++)B(O,15.3f+i*2.2f,2.45f,4.0f,.6f,.03f,.12f,{1,.80f,.55f},M_EMIT,0);cafe(9.4f,2.3f,4,{.13f,.14f,.16f});cafe(19.9f,7.4f,4,ORNG);for(int i=0;i<6;i++){float x=1.6f+i*3.0f;B(O,x,0,8.75f,1.6f,.46f,.5f,{.09f,.095f,.10f},M_WOOD,.012f);B(O,x,.44f,8.75f,1.5f,.03f,.42f,{.05f,.035f,.025f},M_FABRIC,0);}}
   for(int i=0;i<4;i++)B(O,(i&1)?5.6f:1.2f,0,(i&2)?5.2f:1.6f,.14f,2.5f,.14f,WAL,M_WOOD,.015f);for(int i=0;i<2;i++)B(O,3.4f,2.5f,i?5.2f:1.6f,5.0f,.16f,.10f,WAL,M_WOOD,.012f);for(int i=0;i<12;i++)B(O,1.1f+i*.42f,2.66f,3.4f,.06f,.12f,4.4f,WAL,M_WOOD,.01f);for(int i=0;i<2;i++)B(O,2.3f+i*2.2f,2.45f,3.4f,.6f,.03f,.12f,{1,.80f,.55f},M_EMIT,0);
   Place a={3.4f,2.0f,2},c={3.4f,4.85f,0},e={5.35f,3.4f,3},t={3.4f,3.4f,0};sofa(a,2.6f,CREAM);sofa(c,2.6f,CREAM);sofa(e,1.4f,CREAM);Box&g=B(O,3.4f,0,3.4f,3.6f,.012f,2.4f,{.20f,.22f,.24f},M_CARPET,0);texd(g,0,3);g.solid=0;B(t,0,.36f,0,1.2f,.04f,.7f,WAL,M_WOOD,.012f);for(int i=0;i<4;i++)B(t,(i&1)?.5f:-.5f,0,(i&2)?.28f:-.28f,.05f,.36f,.05f,WAL,M_WOOD);
   for(int i=0;i<4;i++){float x=-5.6f+i*1.75f;B(O,x,0,.35f,1.4f,.46f,.5f,{.09f,.095f,.10f},M_WOOD,.012f);B(O,x,.44f,.35f,1.3f,.03f,.42f,{.05f,.035f,.025f},M_FABRIC,0);}
   for(int i=0;i<2;i++){Place b2={-3.2f,2.6f+i*2.4f,0};B(b2,0,.71f,0,.9f,.04f,.9f,OAK,M_WOOD,.012f);B(b2,0,0,0,.08f,.71f,.08f,BLACK,M_METAL);B(b2,0,0,0,.5f,.03f,.5f,BLACK,M_METAL);for(int k=0;k<2;k++){Place c2={b2.x+(k?.7f:-.7f),b2.z,k?3:1};woodChair(c2,{.10f,.20f,.16f});}}}
  // ---------- DIŞARISI: bina cephesi, yol, karşıda açık otopark (yalnız düz kutular; eğik parçalar oyun içinde) ----------
  FY=-120;curRoom=22;{bool up=false;V3 nv={.022f,.038f,.056f},asp={.10f,.102f,.108f};(void)asp;auto R=[&](float x0,float x1,float y0,float y1,float z0,float z1,V3 c,int m,float bev=0)->Box&{float q=z0>11.2f&&up?BSC:1;return raw({x0,FY+y0*q,z0},{x1,FY+y1*q,z1},c,m,bev);};
   // bahçe duvarı ve kapı
   for(int s=0;s<2;s++){float a=s?-.6f:-19,b=s?19:-5.4f;R(a,b,0,.95f,7.9f,8.15f,{.075f,.10f,.12f},M_CONC);for(int k=0;k<4;k++)R(a,b,1.0f+k*.17f,1.12f+k*.17f,7.98f,8.05f,nv,M_METAL);for(float x=a;x<=b+.1f;x+=(b-a)/(s?6:4))R(x-.2f,x+.2f,0,1.85f,7.82f,8.23f,{.055f,.08f,.10f},M_CONC,.01f);}
   // ana kütle
   bmk[0]=nBox;up=true;R(-13,13,0,10.6f,15,BZ,nv,M_PANEL);R(1.7f,12.6f,.1f,4.3f,14.86f,15,nv,M_GLZ).skip=1<<5;R(1.9f,13,4.6f,8.6f,13.2f,15,nv,M_GLZ).skip=1<<5;for(int k=0;k<4;k++)R(2.4f+k*3.3f,2.8f+k*3.3f,0,4.6f,13.3f,13.7f,{.05f,.07f,.09f},M_METAL,.01f);
   R(1.7f,13.4f,4.35f,4.62f,12.4f,15,{.55f,.56f,.57f},M_METAL).skip=1<<5;for(int k=0;k<9;k++){Box&l=R(2.0f,13.8f,4.95f+k*.40f,5.03f+k*.40f,12.35f,12.55f,k%9<3?V3{1,.12f,.05f}:k<6?V3{1,.75f,.05f}:V3{.25f,1,.12f},M_LEDN);l.solid=0;}
   R(-6.2f,.7f,4.1f,11.0f,11.6f,15,nv,M_PANEL).skip=1<<5;R(-6.0f,.5f,5.25f,7.55f,11.52f,11.6f,nv,M_GLZ).skip=1<<5;for(int b=0;b<2;b++)for(int k=0;k<27;k++)R(-6.15f+k*.262f,-6.04f+k*.262f,b?7.6f:4.15f,b?8.6f:5.2f,11.38f,11.62f,{.10f,.10f,.11f},M_METAL);
   R(-11.9f,-6.2f,4.6f,10.3f,12.6f,15,nv,M_PANEL).skip=1<<5;R(-11.8f,-6.3f,4.75f,8.4f,12.52f,12.6f,nv,M_GLZ).skip=1<<5;R(-11.6f,-5.8f,.1f,4.2f,14.88f,15,nv,M_GLZ).skip=1<<5;
   up=false; // giriş portalı
   R(-4.95f,-4.6f,0,3.5f,13.6f,15,WHITE,M_METAL,.01f);R(-1.4f,-1.05f,0,3.5f,13.6f,15,WHITE,M_METAL,.01f);R(-4.95f,-1.05f,3.5f,3.85f,13.4f,15,WHITE,M_METAL,.01f);R(-4.6f,-3.82f,0,3.5f,14.8f,15,nv,M_GLZ).skip=1<<5;R(-2.18f,-1.4f,0,3.5f,14.8f,15,nv,M_GLZ).skip=1<<5;R(-3.82f,-2.18f,2.3f,3.5f,14.8f,15,nv,M_GLZ).skip=1<<5;R(-4.5f,-1.5f,3.44f,3.49f,13.7f,14.7f,{1,.95f,.85f},M_EMIT).solid=0;
   up=true; // çatı: beyaz blok ve tabela
   R(-3.4f,3.4f,10.6f,13.4f,15.6f,20,WHITE,M_PLASTER);for(int k=0;k<11;k++)R(-5.2f,5.2f,13.2f+k*.30f,13.35f+k*.30f,15.3f,20.2f,{.04f,.042f,.048f},M_METAL);{Box&t=R(-4.8f,4.8f,13.55f,16.0f,15.1f,15.28f,{.02f,.02f,.02f},M_PLASTIC);texd(t,26,4);}
   // LED hatları
   for(int k=0;k<3;k++){Box&l=k==0?R(-13,13.1f,10.6f,10.68f,14.92f,15.0f,WLED,M_LEDN):k==1?R(-6.25f,.75f,11.0f,11.08f,11.55f,11.65f,WLED,M_LEDN):R(-11.95f,-6.2f,10.3f,10.38f,12.55f,12.65f,WLED,M_LEDN);l.solid=0;}
   bmk[1]=nBox;up=false; // saksılar, ceza masası
   for(int k=0;k<4;k++){float x=k<2?-6.5f-k*1.5f:.5f+(k-2)*1.5f;R(x-.4f,x+.4f,0,.55f,7.05f,7.75f,{.38f,.19f,.09f},M_WOOD,.01f);}
   {Place d={3.0f,-8.75f,0};desk(d,1.3f,.7f,OAK);woodChair({3.0f,-8.1f,0},ORNG);B(d,.1f,.75f,0,.30f,.02f,.22f,WHITE,M_PLASTIC,0);B(d,-.4f,.75f,.05f,.2f,.07f,.26f,{.17f,.018f,.03f},M_LEATHER,0);}
   auto car=[&](float x,float z,bool al){Box&k=al?raw({x-2.4f,FY+.05f,z-1},{x+2.6f,FY+1.35f,z+1},BLACK,M_LEAF):raw({x-.9f,FY+.05f,z-2.1f},{x+.9f,FY+1.35f,z+2.1f},BLACK,M_LEAF);k.solid=1;};car(-12.15f,-3.9f,0);car(-9.45f,-3.9f,0);car(-4.05f,-3.9f,0);car(6.75f,-3.9f,0);car(9.45f,-13.1f,0);car(-6.75f,-13.1f,0);car(-1.35f,-13.1f,0);car(9.6f,5.35f,1);
   for(float z=8.4f;z<44;z+=1.9f)for(int s=-1;s<2;s+=2){FY=-120+outH(z+.95f);R(s*18.7f-.1f,s*18.7f+.1f,-1.2f,.95f,z,z+1.9f,{.075f,.10f,.12f},M_CONC);for(int k=0;k<3;k++)R(s*18.7f-.04f,s*18.7f+.04f,1.0f+k*.17f,1.12f+k*.17f,z,z+1.9f,nv,M_METAL);}
   // arka cephe ve üst giriş (3. kat)
   bmk[2]=nBox;FY=-120+SLP;for(int f=0;f<3;f++){R(-12.4f,f?12.4f:.6f,.35f+f*3.05f,2.6f+f*3.05f,BZ,BZ+.12f,nv,M_GLZ).skip=1<<4;if(!f)R(5.8f,12.4f,.35f,2.6f,BZ,BZ+.12f,nv,M_GLZ).skip=1<<4;R(-13,13.1f,2.75f+f*3.05f,2.95f+f*3.05f,BZ,BZ+.35f,{.55f,.56f,.57f},M_METAL).solid=0;}
   R(1.3f,1.75f,0,2.9f,BZ,BZ+1.6f,WHITE,M_METAL,.01f);R(4.65f,5.1f,0,2.9f,BZ,BZ+1.6f,WHITE,M_METAL,.01f);R(1.3f,5.1f,2.7f,3.05f,BZ,BZ+1.9f,WHITE,M_METAL,.01f);R(1.75f,4.65f,2.42f,2.7f,BZ,BZ+.1f,nv,M_PANEL);R(1.75f,1.98f,0,2.42f,BZ,BZ+.1f,nv,M_PANEL);R(4.42f,4.65f,0,2.42f,BZ,BZ+.1f,nv,M_PANEL);R(1.9f,4.5f,2.64f,2.69f,BZ+.2f,BZ+1.5f,{1,.95f,.85f},M_EMIT).solid=0;{Box&t=R(-4.6f,.4f,3.2f,4.48f,BZ+.12f,BZ+.24f,{.02f,.02f,.02f},M_PLASTIC);texd(t,26,5);}
   {float zc=46.9f;(void)zc;car(-8,42.2f,1);car(-1.5f,42.2f,1);car(9.5f,42.2f,1);for(int k=0;k<3;k++){float x=6.4f+k*1.4f;R(x-.4f,x+.4f,0,.55f,39.0f,39.7f,{.38f,.19f,.09f},M_WOOD,.01f);}}
   for(int s=-1;s<2;s+=2)for(int f=0;f<3;f++){FY=-120;R(s>0?13:-13.12f,s>0?13.12f:-13,7.2f+f*3.0f,9.3f+f*3.0f,17,BZ-1.5f,nv,M_GLZ).solid=0;}FY=-120;bmk[3]=nBox;}
  // ---------- YAYLA (açık hava; arazi oyun içinde üretilir) ----------
  FY=-140;curRoom=23;{Box&g=B(O,0,.03f,-1.2f,4.2f,.014f,3.0f,{.20f,.22f,.24f},M_CARPET,0);texd(g,0,3);g.solid=0;Box&h=B(O,-3.6f,.03f,1.4f,3.0f,.014f,2.2f,{.20f,.22f,.24f},M_CARPET,0);texd(h,0,3);h.solid=0;
    Place t={3.3f,2.6f,0};B(t,0,.70f,0,1.5f,.05f,.7f,OAK,M_WOOD,.015f);for(int s=-1;s<2;s+=2){B(t,s*.55f,0,0,.07f,.70f,.6f,OAK,M_WOOD,.01f);B(t,0,.40f,s*.62f,1.5f,.05f,.26f,OAK,M_WOOD,.012f);B(t,s*.55f,.30f,0,.07f,.07f,1.35f,OAK,M_WOOD,.01f);}
    Place m={1.2f,4.2f,0};B(m,0,.62f,0,.75f,.16f,.42f,BLACK,M_METAL,.02f);for(int i=0;i<4;i++)B(m,(i&1)?.32f:-.32f,0,(i&2)?.16f:-.16f,.03f,.62f,.03f,BLACK,M_METAL);for(int i=0;i<9;i++)B(m,-.32f+i*.08f,.79f,0,.012f,.012f,.42f,STEEL,M_METAL,0);}
}
// Işık haritası yerleşimi: yüzleri raflara dizer
static inline void faceDim(const Box&b,int f,float&w,float&h){float s[3]={b.b.x-b.a.x,b.b.y-b.a.y,b.b.z-b.a.z};int a=f/2;w=a==0?s[2]:s[0];h=a==1?s[2]:s[1];}
static int lmUsed[NF];
static void packLM(float dens){static int ord[MAXB*6];
  const float dens0=dens;for(int fl=0;fl<NF;fl++){dens=dens0;again:int n=0;static int cnt[LM+1];for(int i=0;i<=LM;i++)cnt[i]=0;
    for(int pass=0;pass<2;pass++){for(int i=0;i<nBox;i++){Box&b=boxes[i];if(rooms[b.room].floor!=fl)continue;for(int f=0;f<6;f++){if(b.skip>>f&1){b.lw[f]=0;continue;}
        float w,h;faceDim(b,f,w,h);float d=fl>=6?.2f:(b.mat==M_LEATHER)?dens*.4f:dens;int lw=(int)(w*d+.5f),lh=(int)(h*d+.5f);lw=lw<2?2:lw>LM-4?LM-4:lw;lh=lh<2?2:lh>LM-4?LM-4:lh;b.lw[f]=lw;b.lh[f]=lh;
        if(!pass){cnt[lh]++;n++;}else ord[cnt[lh]++]=i*6+f;}}
      if(!pass){int s=0;for(int h=LM;h>=0;h--){int c=cnt[h];cnt[h]=s;s+=c;}}}
    int x=1,y=1,rh=0;for(int k=0;k<n;k++){Box&b=boxes[ord[k]/6];int f=ord[k]%6;if(x+b.lw[f]+1>LM){x=1;y+=rh+2;rh=0;}if(b.lh[f]>rh)rh=b.lh[f];b.lx[f]=x;b.ly[f]=y;x+=b.lw[f]+2;}
    lmUsed[fl]=y+rh+1;if(lmUsed[fl]>LM&&dens>3){dens*=.95f;goto again;}}}
const float LMDENS=19;
// yüz üzerindeki nokta (u,v 0..1)
static inline V3 facePt(const Box&b,int f,float u,float v){int a=f/2;V3 p;ax(p,a)=(f&1)?ax(b.b,a):ax(b.a,a);
  if(a==0){p.z=Mix(b.a.z,b.b.z,u);p.y=Mix(b.a.y,b.b.y,v);}else if(a==1){p.x=Mix(b.a.x,b.b.x,u);p.z=Mix(b.a.z,b.b.z,v);}else{p.x=Mix(b.a.x,b.b.x,u);p.y=Mix(b.a.y,b.b.y,v);}return p;}
static const V3 SUN={-.52f,.50f,-.70f};  // güneşe doğru (normalize edilir)
// Prob ızgarası (hareketli nesnelerin ışığı)
const int PX=24,PY=4,PZ=14;static inline V3 probePos(int fl,int x,int y,int z){return{-7+32.f*x/(PX-1),FYof(fl)+.15f+2.7f*y/(PY-1),.1f+17.f*z/(PZ-1)};}
