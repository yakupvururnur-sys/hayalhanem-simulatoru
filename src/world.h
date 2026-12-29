// Ortak dünya tanımı: hem oyun (wasm) hem ışık hesaplayıcı (tools/bake.cpp) kullanır.
#pragma once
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

enum Mat{M_PLASTER,M_PARQUET,M_WOOD,M_FABRIC,M_METAL,M_PLASTIC,M_TILE,M_TEX,M_EMIT,M_CEIL,M_CARPET,M_LEATHER,M_TV,M_LEAF};
const float F3=-20;            // 3. katın dünya yüksekliği (5. kat = 0)
const float H=3.0f;            // tavan
const int LM=1024;             // ışık haritası boyutu
struct Box{V3 a,b;V3 col;u8 mat,room,skip,tex,texFace,solid;float bev;
  short lx[6],ly[6],lw[6],lh[6];};   // yüz sırası: -x +x -y +y -z +z
const int MAXB=2200;
static Box boxes[MAXB];static int nBox=0;
struct Glass{V3 a,b;u8 room;};static Glass glass[32];static int nGlass=0;
struct Room{V3 a,b;u8 floor;};
static const Room rooms[4]={{{0.05f,0,0},{7,H,6},0},{{-7,0,0},{-.05f,H,6},0},{{-7,0,6.15f},{7,H,8.4f},0},{{-7,F3,0},{7,F3+H,9},1}};
static int curRoom=0;static float FY=0;
static Box&raw(V3 a,V3 b,V3 c,int m,float bev=0,int skip=0){Box&x=boxes[nBox<MAXB-1?nBox++:nBox];x.a=a;x.b=b;x.col=c;x.mat=m;x.room=curRoom;x.bev=bev;x.skip=0;(void)skip;x.tex=255;x.texFace=0;
  x.solid=(a.y-FY<1.3f&&b.y-FY>.25f);return x;}
struct Place{float x,z;int r;};
static V3 at(Place p,float lx,float y,float lz){float x,z;switch(p.r&3){case 0:x=lx;z=lz;break;case 1:x=-lz;z=lx;break;case 2:x=-lx;z=-lz;break;default:x=lz;z=-lx;}return{p.x+x,FY+y,p.z+z};}
// merkez lx,lz; alt kenar y
static Box&B(Place p,float lx,float y,float lz,float w,float h,float d,V3 c,int m,float bev=.008f){
  V3 q=at(p,lx,y,lz);if(p.r&1){float t=w;w=d;d=t;}return raw({q.x-w/2,q.y,q.z-d/2},{q.x+w/2,q.y+h,q.z+d/2},c,m,bev);}
static int faceOf(Place p,int f){ // yerel yüz -> dünya yüzü (4=-z ön,5=+z arka,0=-x,1=+x)
  static const u8 t[4][6]={{0,1,2,3,4,5},{4,5,2,3,1,0},{1,0,2,3,5,4},{5,4,2,3,0,1}};return t[p.r&3][f];}
static void texd(Box&b,int slot,int face,int mat=M_TEX){b.tex=slot;b.texFace=face;(void)mat;}

static const V3 WALL={.80f,.76f,.69f},WHITE={.82f,.81f,.78f},OAK={.50f,.33f,.19f},WAL={.23f,.125f,.07f},BLACK={.03f,.03f,.035f},STEEL={.55f,.56f,.58f},GREEN={.10f,.20f,.16f},CREAM={.70f,.63f,.52f};
struct Open{float a,b,y0,y1;};
// eksen 0: x boyunca duvar (z sabit), 1: z boyunca (x sabit)
static void wall(int axis,float c,float th,float from,float to,const Open*o,int n,V3 col,int skipOut){
  auto put=[&](float a,float b,float y0,float y1){if(b-a<.005f||y1-y0<.005f)return;
    if(!axis)raw({a,FY+y0,c-th/2},{b,FY+y1,c+th/2},col,M_PLASTER,0,skipOut);else raw({c-th/2,FY+y0,a},{c+th/2,FY+y1,b},col,M_PLASTER,0,skipOut);};
  float p=from;for(int i=0;i<n;i++){put(p,o[i].a,0,H);put(o[i].a,o[i].b,0,o[i].y0);put(o[i].a,o[i].b,o[i].y1,H);p=o[i].b;}put(p,to,0,H);}
static void window(float a,float b,float y0,float y1){ // z=0 dış duvarında pencere
  V3 w={.16f,.13f,.11f};float z=-.08f;Place o={0,0,0};
  B(o,(a+b)/2,y0,z,b-a,.05f,.07f,w,M_METAL,.006f);B(o,(a+b)/2,y1-.05f,z,b-a,.05f,.07f,w,M_METAL,.006f);
  B(o,a+.025f,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);B(o,b-.025f,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);B(o,(a+b)/2,y0,z,.05f,y1-y0,.07f,w,M_METAL,.006f);
  B(o,(a+b)/2,y0-.04f,.07f,b-a+.16f,.04f,.30f,WHITE,M_TILE,.01f);
  // kalorifer
  for(float x=a+.25f;x<b-.2f;x+=.11f)B(o,x,.15f,.09f,.085f,.55f,.08f,WHITE,M_METAL,.02f);
  // perde
  for(int s=0;s<2;s++)for(int i=0;i<4;i++)B(o,s?b+.02f+i*.07f-.02f:a-.02f-i*.07f+.02f,.12f,.10f+(i&1)*.03f,.085f,2.68f,.05f,{.46f,.40f,.31f},M_FABRIC,.022f);
  B(o,(a+b)/2,2.80f,.11f,b-a+.8f,.03f,.03f,w,M_METAL,.01f);}
static void panel(float x,float z,float w,float d){Place o={0,0,0};B(o,x,H-.035f,z,w+.05f,.035f,d+.05f,WHITE,M_METAL,.004f);B(o,x,H-.045f,z,w,.02f,d,{1,.90f,.74f},M_EMIT,0);}
static void skirting(float x0,float x1,float z0,float z1){(void)x0;(void)x1;(void)z0;(void)z1;}
static void chair(Place p,V3 c){V3 m={.08f,.08f,.085f};
  B(p,0,.42f,0,.50f,.09f,.48f,c,M_FABRIC,.035f);B(p,0,.56f,.23f,.46f,.52f,.07f,c,M_FABRIC,.03f);B(p,0,.46f,.25f,.06f,.2f,.03f,m,M_METAL);
  B(p,0,.08f,0,.05f,.34f,.05f,m,M_METAL,.01f);B(p,0,.05f,0,.56f,.035f,.06f,m,M_PLASTIC,.012f);B(p,0,.05f,0,.06f,.035f,.56f,m,M_PLASTIC,.012f);
  for(int i=0;i<4;i++)B(p,i<2?(i?.26f:-.26f):0,0,i<2?0:(i==2?.26f:-.26f),.05f,.05f,.05f,BLACK,M_PLASTIC,.02f);
  B(p,-.28f,.60f,.02f,.05f,.03f,.28f,m,M_PLASTIC,.012f);B(p,.28f,.60f,.02f,.05f,.03f,.28f,m,M_PLASTIC,.012f);
  B(p,-.28f,.45f,.06f,.03f,.16f,.04f,m,M_PLASTIC);B(p,.28f,.45f,.06f,.03f,.16f,.04f,m,M_PLASTIC);}
static void woodChair(Place p,V3 seat){for(int i=0;i<4;i++)B(p,(i&1)?.19f:-.19f,0,(i&2)?.19f:-.19f,.035f,(i&2)?.86f:.42f,.035f,OAK,M_WOOD,.008f);
  B(p,0,.41f,0,.43f,.06f,.42f,seat,M_FABRIC,.025f);B(p,0,.72f,.195f,.40f,.13f,.022f,OAK,M_WOOD,.008f);B(p,0,.56f,.195f,.40f,.06f,.022f,OAK,M_WOOD,.008f);}
static void monitor(Place p,float lx,float lz,int slot,float y=.75f){B(p,lx,y,lz+.02f,.24f,.015f,.17f,BLACK,M_PLASTIC,.005f);B(p,lx,y,lz,.04f,.16f,.03f,BLACK,M_PLASTIC);
  Box&b=B(p,lx,y+.12f,lz,.62f,.37f,.03f,BLACK,M_PLASTIC,.006f);texd(b,slot,faceOf(p,5));}
static void desk(Place p,float w,float d,V3 top){B(p,0,.71f,0,w,.04f,d,top,M_WOOD,.008f);V3 m={.10f,.10f,.11f};
  for(int s=-1;s<=1;s+=2){B(p,s*(w/2-.06f),0,-d/2+.08f,.05f,.71f,.05f,m,M_METAL);B(p,s*(w/2-.06f),0,d/2-.08f,.05f,.71f,.05f,m,M_METAL);B(p,s*(w/2-.06f),.02f,0,.05f,.04f,d-.12f,m,M_METAL);}
  B(p,0,.35f,-d/2+.10f,w-.2f,.34f,.02f,top,M_WOOD);}
static void keyb(Place p,float lx,float lz){B(p,lx,.75f,lz,.42f,.018f,.13f,{.09f,.09f,.10f},M_PLASTIC,.005f);B(p,lx+.32f,.75f,lz,.06f,.03f,.10f,{.09f,.09f,.10f},M_PLASTIC,.013f);}
static void sofa(Place p,float w,V3 c){B(p,0,.10f,0,w,.20f,.80f,c,M_FABRIC,.03f);int n=w>1.5f?3:w>1.0f?2:1;float cw=(w-.36f)/n;
  for(int i=0;i<n;i++){float x=-w/2+.18f+cw*(i+.5f);B(p,x,.29f,-.06f,cw-.01f,.15f,.68f,c,M_FABRIC,.045f);B(p,x,.42f,.24f,cw-.01f,.40f,.20f,c,M_FABRIC,.07f);}
  B(p,-w/2+.09f,.10f,0,.18f,.52f,.82f,c,M_FABRIC,.05f);B(p,w/2-.09f,.10f,0,.18f,.52f,.82f,c,M_FABRIC,.05f);B(p,0,.10f,.36f,w-.05f,.62f,.12f,c,M_FABRIC,.04f);
  for(int i=0;i<4;i++)B(p,(i&1)?w/2-.1f:-w/2+.1f,0,(i&2)?.32f:-.32f,.05f,.10f,.05f,WAL,M_WOOD);}
static void shelf(Place p,float w,int rows,V3 wood,u32 seed){float d=.30f,rh=.36f,h=rows*rh+.10f;
  B(p,-w/2,0,0,.03f,h,d,wood,M_WOOD,.004f);B(p,w/2,0,0,.03f,h,d,wood,M_WOOD,.004f);B(p,0,0,d/2-.01f,w,h,.015f,wood,M_WOOD,0);
  static const V3 bc[8]={{.30f,.05f,.04f},{.05f,.13f,.10f},{.06f,.09f,.20f},{.45f,.33f,.14f},{.14f,.06f,.03f},{.55f,.50f,.40f},{.03f,.03f,.04f},{.22f,.19f,.08f}};
  for(int r=0;r<=rows;r++)B(p,0,.06f+r*rh,0,w,.025f,d,wood,M_WOOD,.004f);
  for(int r=0;r<rows;r++){float x=-w/2+.04f;while(x<w/2-.09f){seed=seed*1664525u+1013904223u;u32 s=seed>>8;float t=.028f+(s%5)*.007f,bh=.21f+(s/5%6)*.015f;
      if(s/30%13==0){x+=.12f;continue;}
      int set=1+(s/7%3)*2;for(int k=0;k<set&&x<w/2-.09f;k++){B(p,x+t/2,.085f+r*rh,.02f,t-.003f,bh,.19f,bc[s/90%8],M_LEATHER,.004f);x+=t;}}}}
static void door(Place p,int slot,V3 c){B(p,0,0,0,.92f,2.1f,.045f,c,M_WOOD,.006f);for(int s=-1;s<=1;s+=2)B(p,s*.49f,0,0,.07f,2.16f,.09f,WAL,M_WOOD);B(p,0,2.1f,0,1.05f,.07f,.09f,WAL,M_WOOD);
  B(p,.36f,1.0f,-.05f,.12f,.02f,.02f,STEEL,M_METAL);if(slot<255){Box&b=B(p,.93f,1.55f,-.01f,.56f,.14f,.02f,WAL,M_WOOD,.003f);texd(b,slot,faceOf(p,4));}}
static void frame(Place p,float w,float h,float y,int slot){B(p,0,y-.03f,0,w+.06f,h+.06f,.03f,WAL,M_WOOD,.008f);Box&b=B(p,0,y,-.012f,w,h,.02f,CREAM,M_PLASTIC,0);texd(b,slot,faceOf(p,4));}
static void elevator(){Place e={-6.93f,7.3f,1};B(e,-.27f,0,0,.53f,2.1f,.04f,STEEL,M_METAL,.004f);B(e,.27f,0,0,.53f,2.1f,.04f,STEEL,M_METAL,.004f);
  for(int s=-1;s<=1;s+=2)B(e,s*.60f,0,0,.12f,2.22f,.08f,{.25f,.25f,.26f},M_METAL);B(e,0,2.1f,0,1.32f,.12f,.08f,{.25f,.25f,.26f},M_METAL);
  B(e,.80f,1.05f,-.01f,.09f,.2f,.02f,{.3f,.3f,.31f},M_METAL);Box&l=B(e,.80f,1.17f,-.025f,.03f,.03f,.01f,{1,.6f,.2f},M_EMIT,0);l.solid=0;}
static void shell(float x0,float x1,float z0,float z1,int floorMat,V3 fc){raw({x0,FY-.3f,z0},{x1,FY,z1},fc,floorMat,0,0x37&~8).solid=0;raw({x0,FY+H,z0},{x1,FY+H+.3f,z1},WHITE,M_CEIL,0,0x3b).solid=0;}

static void buildWorld(){
  nBox=0;nGlass=0;Place O={0,0,0};
  // ---------- 5. KAT ----------
  FY=0;curRoom=0;
  shell(0,7.2f,-.25f,6.07f,M_PARQUET,OAK);
  {Open o[]={{.9f,3.1f,.9f,2.6f},{3.9f,6.1f,.9f,2.6f}};wall(0,-.125f,.25f,-.05f,7.25f,o,2,WALL,1<<4);window(.9f,3.1f,.9f,2.6f);window(3.9f,6.1f,.9f,2.6f);}
  wall(1,7.125f,.25f,0,8.65f,0,0,WALL,1<<1);
  {Open o[]={{.7f,1.7f,0,2.15f}};wall(0,6.075f,.15f,0,7,o,1,WALL,0);}
  for(int s=0;s<2;s++)B(O,s?1.72f:.68f,0,6.075f,.05f,2.17f,.19f,WAL,M_WOOD);B(O,1.2f,2.15f,6.075f,1.1f,.06f,.19f,WAL,M_WOOD);
  {Place d={4.3f,1.75f,2};desk(d,2.0f,.85f,WAL);monitor(d,-.45f,-.12f,9);keyb(d,-.45f,.18f);
   B(d,.55f,.75f,.05f,.30f,.025f,.22f,{.75f,.73f,.68f},M_PLASTIC,.003f);B(d,.56f,.775f,.04f,.22f,.02f,.29f,{.10f,.22f,.18f},M_LEATHER,.004f);
   B(d,.0f,.75f,-.30f,.34f,.07f,.05f,WAL,M_WOOD);Place c={4.6f,.95f,2};chair(c,{.06f,.06f,.065f});}
  {Place a={3.5f,3.35f,0},b={5.0f,3.35f,0};woodChair(a,GREEN);woodChair(b,GREEN);}
  {Box&r=B(O,4.2f,0,3.75f,3.6f,.012f,2.4f,{.35f,.09f,.07f},M_CARPET,0);texd(r,0,3);r.solid=0;}
  {Place t={6.97f,3.2f,3};B(t,0,1.12f,0,1.84f,1.06f,.04f,BLACK,M_PLASTIC,.008f);Box&b=B(t,0,1.15f,-.02f,1.78f,1.0f,.02f,BLACK,M_TV,0);texd(b,254,faceOf(t,4));
   B(t,0,0,-.22f,1.8f,.45f,.40f,OAK,M_WOOD,.01f);B(t,0,.12f,-.425f,.01f,.30f,.01f,BLACK,M_PLASTIC,0);}
  {Place s={4.6f,5.83f,0};shelf(s,3.4f,6,WAL,7);}
  {Place f={2.35f,5.98f,0};frame(f,.55f,.75f,1.25f,7);}
  {Place f={2.0f,.02f,2};(void)f;}
  panel(2,2,1.2f,.3f);panel(5,2,1.2f,.3f);panel(2,4.4f,1.2f,.3f);panel(5,4.4f,1.2f,.3f);
  // cam bölme
  {V3 m={.05f,.05f,.055f};for(float z=0;z<6.01f;z+=1.2f)B(O,0,0,Clamp(z,.03f,5.97f),.05f,H,.05f,m,M_METAL,.004f);B(O,0,0,3,.06f,.08f,6,m,M_METAL,.004f);B(O,0,2.25f,3,.05f,.05f,6,m,M_METAL,.004f);B(O,0,2.94f,3,.05f,.06f,6,m,M_METAL,.004f);
   glass[nGlass++]={{0,0,0},{0,H,6},0};}
  curRoom=1;
  shell(-7.2f,0,-.25f,6.07f,M_CARPET,{.13f,.16f,.18f});
  {Open o[]={{-6.1f,-3.9f,.9f,2.6f},{-3.1f,-.9f,.9f,2.6f}};wall(0,-.125f,.25f,-7.25f,-.05f,o,2,WALL,1<<4);window(-6.1f,-3.9f,.9f,2.6f);window(-3.1f,-.9f,.9f,2.6f);}
  wall(1,-7.125f,.25f,0,8.65f,0,0,{.20f,.29f,.26f},1);
  {Open o[]={{-1.7f,-.7f,0,2.15f}};wall(0,6.075f,.15f,-7,0,o,1,WALL,0);}
  for(int s=0;s<2;s++)B(O,s?-.68f:-1.72f,0,6.075f,.05f,2.17f,.19f,WAL,M_WOOD);B(O,-1.2f,2.15f,6.075f,1.1f,.06f,.19f,WAL,M_WOOD);
  for(int i=0;i<4;i++){Place d={(i&1)?-1.9f:-3.5f,(i&2)?3.62f:2.8f,(i&2)?0:2};desk(d,1.5f,.8f,OAK);monitor(d,0,-.18f,i==0?10:i==1?9:i==2?11:10);keyb(d,0,.16f);
    Place c={d.x,(i&2)?4.35f:2.07f,(i&2)?0:2};chair(c,i&1?V3{.12f,.17f,.22f}:V3{.10f,.10f,.11f});B(d,.55f,.75f,.1f,.08f,.10f,.08f,i&1?V3{.6f,.2f,.1f}:WHITE,M_TILE,.02f);}
  // stüdyo köşesi
  B(O,-6.96f,.3f,2.8f,.04f,2.3f,2.6f,{.09f,.20f,.17f},M_FABRIC,0);
  {Place a={-6.3f,2.4f,1},b={-6.3f,3.4f,1};sofa(a,.86f,CREAM);sofa(b,.86f,CREAM);}
  {Place f={-4.0f,5.97f,0};B(f,0,.95f,0,2.0f,1.25f,.03f,STEEL,M_METAL,.006f);Box&b=B(f,0,.98f,-.012f,1.94f,1.19f,.02f,WHITE,M_PLASTIC,0);texd(b,14,faceOf(f,4));}
  {Place s={-6.2f,5.8f,0};shelf(s,1.2f,3,OAK,99);}
  panel(-2,2,1.2f,.3f);panel(-5,2,1.2f,.3f);panel(-2,4.4f,1.2f,.3f);panel(-5,4.4f,1.2f,.3f);
  curRoom=2;
  shell(-7.2f,7.2f,6.07f,8.65f,M_PARQUET,OAK);
  wall(0,8.525f,.25f,-7.25f,7.25f,0,0,WALL,1<<5);
  {Place d={3.0f,8.38f,0};door(d,3,OAK);Place e={-3.6f,8.38f,0};door(e,255,{.32f,.33f,.33f});}
  {Place s={2.25f,6.17f,2};Box&b=B(s,0,1.55f,0,.56f,.14f,.02f,WAL,M_WOOD,.003f);texd(b,1,5);Place t={-2.25f,6.17f,2};Box&c=B(t,0,1.55f,0,.56f,.14f,.02f,WAL,M_WOOD,.003f);texd(c,2,5);}
  {Place s={-5.4f,8.38f,0};Box&b=B(s,0,1.5f,0,.7f,.35f,.02f,WAL,M_WOOD,.003f);texd(b,12,4);}
  {Place f={.2f,8.38f,0};frame(f,.9f,1.2f,1.0f,8);Place g={5.4f,8.38f,0};frame(g,.55f,.75f,1.25f,7);}
  {Place b={.2f,8.15f,0};B(b,0,.38f,0,1.3f,.05f,.36f,OAK,M_WOOD,.01f);B(b,-.5f,0,0,.05f,.38f,.32f,WAL,M_WOOD);B(b,.5f,0,0,.05f,.38f,.32f,WAL,M_WOOD);}
  elevator();for(float x=-5;x<6;x+=3.3f)panel(x,7.25f,1.2f,.2f);
  // ---------- 3. KAT ----------
  FY=F3;curRoom=3;
  shell(-7.2f,7.2f,-.25f,9.2f,M_TILE,{.62f,.57f,.49f});
  {Open o[]={{-6.1f,-3.9f,.9f,2.6f},{-2.9f,-.7f,.9f,2.6f},{.7f,2.9f,.9f,2.6f},{3.9f,6.1f,.9f,2.6f}};wall(0,-.125f,.25f,-7.25f,7.25f,o,4,WALL,1<<4);for(auto&w:o)window(w.a,w.b,w.y0,w.y1);}
  wall(1,-7.125f,.25f,0,9.25f,0,0,WALL,1);wall(1,7.125f,.25f,0,9.25f,0,0,WALL,2);wall(0,9.125f,.25f,-7,7,0,0,{.20f,.29f,.26f},1<<5);
  elevator();
  {Place s={-6.97f,5.7f,1};Box&b=B(s,0,1.5f,0,.7f,.35f,.02f,WAL,M_WOOD,.003f);texd(b,13,faceOf(s,4));}
  {Place r={-2.2f,7.5f,0};B(r,0,0,0,2.8f,1.02f,.5f,OAK,M_WOOD,.012f);B(r,0,1.02f,-.04f,2.95f,.05f,.64f,{.75f,.73f,.70f},M_TILE,.012f);for(int i=0;i<13;i++)B(r,-1.26f+i*.21f,.06f,-.255f,.05f,.9f,.03f,WAL,M_WOOD,.006f);
   Place m={-2.2f,7.62f,0};B(m,.5f,1.07f,0,.4f,.24f,.02f,BLACK,M_PLASTIC,.005f);Place s={-2.2f,8.98f,0};Box&b=B(s,0,1.75f,0,2.4f,.6f,.03f,WAL,M_WOOD,.004f);texd(b,5,4);}
  // Çayhanem
  {Place c={5.0f,7.4f,0};B(c,0,0,0,3.4f,.98f,.55f,GREEN,M_WOOD,.012f);B(c,0,.98f,-.03f,3.5f,.05f,.68f,WAL,M_WOOD,.012f);for(int i=0;i<8;i++)B(c,-1.47f+i*.42f,.12f,-.28f,.36f,.74f,.02f,{.13f,.26f,.21f},M_WOOD,.008f);
   Place s={5.0f,8.98f,0};Box&b=B(s,0,2.2f,0,2.4f,.6f,.03f,WAL,M_WOOD,.004f);texd(b,4,4);
   Place k={5.0f,8.72f,0};B(k,0,0,0,3.6f,.9f,.55f,OAK,M_WOOD,.01f);B(k,0,.9f,0,3.6f,.04f,.58f,{.75f,.73f,.70f},M_TILE,.01f);B(k,0,1.42f,.12f,3.0f,.03f,.26f,OAK,M_WOOD);B(k,0,1.82f,.12f,3.0f,.03f,.26f,OAK,M_WOOD);
   Place m={6.97f,5.3f,3};frame(m,.8f,1.06f,1.05f,15);}
  for(int i=0;i<3;i++){float x=i==0?3.4f:i==1?5.6f:4.6f,z=i==0?4.6f:i==1?1.9f:3.1f;if(i==2)continue;Place t={x,z,0};B(t,0,.70f,0,.8f,.04f,.8f,WAL,M_WOOD,.012f);B(t,0,.03f,0,.08f,.67f,.08f,BLACK,M_METAL);B(t,0,0,0,.5f,.03f,.5f,BLACK,M_METAL,.01f);
    for(int k=0;k<2;k++){Place c={x+(k?.62f:-.62f),z,k?1+2:1};c.r=k?3:1;/* yüzler masaya */woodChair(c,{.36f,.08f,.06f});}}
  // misafir köşesi
  {Box&r=B(O,-3.6f,0,2.9f,3.6f,.012f,2.6f,{.35f,.09f,.07f},M_CARPET,0);texd(r,0,3);r.solid=0;Place a={-3.6f,1.5f,2},b={-3.6f,4.3f,0},t={-3.6f,2.9f,0};sofa(a,2.2f,{.16f,.24f,.21f});sofa(b,2.2f,{.16f,.24f,.21f});
   B(t,0,.36f,0,1.1f,.04f,.6f,WAL,M_WOOD,.012f);for(int i=0;i<4;i++)B(t,(i&1)?.48f:-.48f,0,(i&2)?.24f:-.24f,.05f,.36f,.05f,WAL,M_WOOD);}
  {Place d={1.4f,8.98f,0};door(d,6,OAK);Place s={-6.8f,3.2f,1};shelf(s,2.4f,5,OAK,31);Place f={6.98f,3.4f,3};frame(f,.9f,1.2f,1.0f,8);}
  for(int s=0;s<2;s++){Place c={s?1.3f:-.6f,5.6f,0};if(s)continue;B(c,0,0,0,.42f,H,.42f,WHITE,M_PLASTER,.01f);B(c,0,0,0,.46f,.9f,.46f,OAK,M_WOOD,.01f);}
  for(int i=0;i<4;i++)for(int j=0;j<3;j++)panel(-5.2f+i*3.4f,1.6f+j*2.8f,1.2f,.3f);
}
// Işık haritası yerleşimi: yüzleri raflara dizer
static inline void faceDim(const Box&b,int f,float&w,float&h){float s[3]={b.b.x-b.a.x,b.b.y-b.a.y,b.b.z-b.a.z};int a=f/2;w=a==0?s[2]:s[0];h=a==1?s[2]:s[1];}
static int lmUsed[2];
static void packLM(float dens){static int ord[MAXB*6];
  for(int fl=0;fl<2;fl++){int n=0;static int cnt[LM+1];for(int i=0;i<=LM;i++)cnt[i]=0;
    for(int pass=0;pass<2;pass++){for(int i=0;i<nBox;i++){Box&b=boxes[i];if((b.room==3)!=(fl==1))continue;for(int f=0;f<6;f++){if(b.skip>>f&1){b.lw[f]=0;continue;}
        float w,h;faceDim(b,f,w,h);float d=(b.mat==M_LEATHER)?dens*.4f:dens;int lw=(int)(w*d+.5f),lh=(int)(h*d+.5f);lw=lw<2?2:lw>LM-4?LM-4:lw;lh=lh<2?2:lh>LM-4?LM-4:lh;b.lw[f]=lw;b.lh[f]=lh;
        if(!pass){cnt[lh]++;n++;}else ord[cnt[lh]++]=i*6+f;}}
      if(!pass){int s=0;for(int h=LM;h>=0;h--){int c=cnt[h];cnt[h]=s;s+=c;}}}
    int x=1,y=1,rh=0;for(int k=0;k<n;k++){Box&b=boxes[ord[k]/6];int f=ord[k]%6;if(x+b.lw[f]+1>LM){x=1;y+=rh+2;rh=0;}if(b.lh[f]>rh)rh=b.lh[f];b.lx[f]=x;b.ly[f]=y;x+=b.lw[f]+2;}
    lmUsed[fl]=y+rh+1;}}
const float LMDENS=20;
// yüz üzerindeki nokta (u,v 0..1)
static inline V3 facePt(const Box&b,int f,float u,float v){int a=f/2;V3 p;ax(p,a)=(f&1)?ax(b.b,a):ax(b.a,a);
  if(a==0){p.z=Mix(b.a.z,b.b.z,u);p.y=Mix(b.a.y,b.b.y,v);}else if(a==1){p.x=Mix(b.a.x,b.b.x,u);p.z=Mix(b.a.z,b.b.z,v);}else{p.x=Mix(b.a.x,b.b.x,u);p.y=Mix(b.a.y,b.b.y,v);}return p;}
static const V3 SUN={-.52f,.50f,-.70f};  // güneşe doğru (normalize edilir)
// Prob ızgarası (hareketli nesnelerin ışığı)
const int PX=15,PY=4,PZ=11;static inline V3 probePos(int fl,int x,int y,int z){return{-7+14.f*x/(PX-1),(fl?F3:0)+.15f+2.7f*y/(PY-1),.1f+8.8f*z/(PZ-1)};}
