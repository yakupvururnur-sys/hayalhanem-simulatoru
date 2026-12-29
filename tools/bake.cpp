// Yerel araç: yol izleme ile dolaylı ışığı hesaplar. Çıktı: lm0.ppm lm1.ppm probe.bin
#include "../src/world.h"
#include <cstdio>
#include <vector>
#include <thread>
#include <atomic>
#include <algorithm>
#include <cmath>
struct N{V3 a,b;int l,r,s,n;};std::vector<N> nd;std::vector<int> id;
int build(int s,int n){N k;k.a={1e9,1e9,1e9};k.b={-1e9,-1e9,-1e9};for(int i=s;i<s+n;i++)for(int c=0;c<3;c++){ax(k.a,c)=Min(ax(k.a,c),ax(boxes[id[i]].a,c));ax(k.b,c)=Max(ax(k.b,c),ax(boxes[id[i]].b,c));}
  k.s=s;k.n=n;k.l=k.r=-1;int me=nd.size();nd.push_back(k);if(n>3){V3 e=k.b-k.a;int c=e.x>e.y?(e.x>e.z?0:2):(e.y>e.z?1:2);int m=n/2;std::nth_element(id.begin()+s,id.begin()+s+m,id.begin()+s+n,[&](int p,int q){return ax(boxes[p].a,c)+ax(boxes[p].b,c)<ax(boxes[q].a,c)+ax(boxes[q].b,c);});
    int l=build(s,m),r=build(s+m,n-m);nd[me].l=l;nd[me].r=r;}return me;}
static int root[NF];static thread_local int TF=0;struct Hit{float t;int b,f;bool in;};
static inline bool slab(V3 a,V3 b,V3 o,V3 i,float&t0,float&t1,int&f0,int&f1){t0=-1e9;t1=1e9;for(int c=0;c<3;c++){float p=(ax(a,c)-ax(o,c))*ax(i,c),q=(ax(b,c)-ax(o,c))*ax(i,c);int fp=c*2,fq=c*2+1;if(p>q){std::swap(p,q);std::swap(fp,fq);}if(p>t0){t0=p;f0=fp;}if(q<t1){t1=q;f1=fq;}}return t1>=t0&&t1>0;}
bool trace(V3 o,V3 d,Hit&h){V3 iv={1/(Abs(d.x)<1e-9f?1e-9f:d.x),1/(Abs(d.y)<1e-9f?1e-9f:d.y),1/(Abs(d.z)<1e-9f?1e-9f:d.z)};h.t=1e9;h.b=-1;int st[64],n=0;st[n++]=root[TF];float a,b;int f0,f1;
  while(n){N&k=nd[st[--n]];if(!slab(k.a,k.b,o,iv,a,b,f0,f1)||a>h.t)continue;if(k.l>=0){st[n++]=k.l;st[n++]=k.r;continue;}
    for(int i=k.s;i<k.s+k.n;i++){Box&x=boxes[id[i]];if(!slab(x.a,x.b,o,iv,a,b,f0,f1))continue;if(a>1e-4f){if(a<h.t){h.t=a;h.b=id[i];h.f=f0;h.in=false;}}else if(b>1e-4f&&a<-1e-3f){if(b<h.t){h.t=b;h.b=id[i];h.f=f1;h.in=true;}}}}
  return h.b>=0;}
struct Rng{u32 s;float f(){s^=s<<13;s^=s>>17;s^=s<<5;return (s>>8)*(1.f/16777216);}};
V3 cosDir(V3 n,Rng&r){float a=6.2831853f*r.f(),q=r.f(),s=Sqrt(q);V3 t=norm(Abs(n.y)<.9f?cross(n,V3{0,1,0}):cross(n,V3{1,0,0})),b=cross(n,t);return norm(t*(cosf(a)*s)+b*(sinf(a)*s)+n*Sqrt(1-q));}
V3 sunD=norm(SUN);const V3 SUNE={9.5f,7.4f,4.9f};
V3 fn(int f){V3 n={0,0,0};ax(n,f/2)=(f&1)?1:-1;return n;}
V3 sky(V3 d){float t=Clamp(d.y*1.6f+.1f,0,1);if(d.y<0)return V3{.5f,.46f,.38f}*1.1f;return V3{Mix(2.7f,1.0f,t),Mix(2.6f,1.6f,t),Mix(2.5f,2.7f,t)};}
std::vector<int> lights[NF];std::vector<float> cdf[NF];
V3 panelL(V3 p,V3 n,Rng&r){auto&l=lights[TF];if(l.empty())return{0,0,0};auto&cd=cdf[TF];float A=cd.back(),W=0;V3 q={0,0,0};Box*pb=0;const int M=16; // 16 aday içinden yakın ve etkili olan panel seçilir
  for(int m=0;m<M;m++){float u=r.f()*A;int li=std::lower_bound(cd.begin(),cd.end(),u)-cd.begin();Box&b=boxes[l[li<(int)l.size()?li:0]];V3 c={Mix(b.a.x,b.b.x,r.f()),b.a.y,Mix(b.a.z,b.b.z,r.f())};V3 d=c-p;float d2=dot(d,d),D=Sqrt(d2);d=d*(1/D);float a=dot(n,d),k=d.y;if(a<=0||k<=0)continue;float w=a*k/Max(d2,.05f);W+=w;if(r.f()*W<w){q=c;pb=&b;}}
  if(!pb)return{0,0,0};V3 d=q-p;float D=len(d);d=d*(1/D);Hit h;if(trace(p,d,h)&&h.t<D-.004f)return{0,0,0};return pb->col*(8.0f*W/M*A/3.14159f);}
float lum(V3 c){return c.x*.4f+c.y*.45f+c.z*.15f;}
V3 radiance(V3 o,V3 d,Rng&r,bool&bad,float&N){V3 L={0,0,0},T={1,1,1};for(int k=0;k<6;k++){Hit h;if(!trace(o,d,h)){L=L+T*sky(d);break;}if(h.in){if(k==0)bad=true;break;}Box&b=boxes[h.b];if(b.mat==M_EMIT){break;}
    if(b.mat==M_TV||(((b.tex>=9&&b.tex<=11)||b.tex==24||b.tex==25)&&h.f==b.texFace)){L=L+T*V3{.35f,.4f,.45f};break;}
    V3 n=fn(h.f),p=o+d*h.t+n*.0015f;T=T*b.col;float c=dot(n,sunD);Hit s;if(c>0&&!trace(p,sunD,s))L=L+T*SUNE*(c/3.14159f);V3 pl=T*panelL(p,n,r);L=L+pl;N+=lum(pl);
    if(k>2){float q=Max(T.x,Max(T.y,T.z));if(r.f()>q)break;T=T*(1/q);}d=cosDir(n,r);o=p;}return L;}
u8 enc(float v){return (u8)(Clamp(Sqrt(Max(v,0)/4),0,1)*255+.5f);}
template<class F>void par(int n,F f){std::atomic<int> c{0};std::vector<std::thread> t;for(unsigned i=0;i<std::thread::hardware_concurrency();i++)t.emplace_back([&]{int k;while((k=c++)<n)f(k);});for(auto&x:t)x.join();}
int main(int ac,char**av){int spp=ac>1?atoi(av[1]):64;buildWorld();packLM(LMDENS);printf("kutu %d\n",nBox);for(int f=0;f<NF;f++){printf("%d ",lmUsed[f]);if(lmUsed[f]>LM){puts("SIGMADI");return 1;}}puts("");if(nBox>=MAXB-1){puts("SIGMADI");return 1;}
  for(int f=0;f<NF;f++){int s=id.size();for(int i=0;i<nBox;i++)if(rooms[boxes[i].room].floor==f&&boxes[i].mat!=M_LEAF)id.push_back(i);root[f]=build(s,id.size()-s);}for(int i=0;i<nBox;i++)if(boxes[i].mat==M_EMIT&&boxes[i].b.x-boxes[i].a.x>.09f&&boxes[i].b.y-boxes[i].a.y<.03f&&boxes[i].b.z-boxes[i].a.z>.09f&&(boxes[i].b.x-boxes[i].a.x)*(boxes[i].b.z-boxes[i].a.z)>.05f)lights[rooms[boxes[i].room].floor].push_back(i);for(int f=0;f<NF;f++){float t=0;for(int i:lights[f]){t+=(boxes[i].b.x-boxes[i].a.x)*(boxes[i].b.z-boxes[i].a.z);cdf[f].push_back(t);}}static V3 im[NF][LM*LM];static float in[NF][LM*LM];
  par(nBox*6,[&](int k){Box&b=boxes[k/6];int f=k%6;if(!b.lw[f])return;int w=b.lw[f],h=b.lh[f],fl=rooms[b.room].floor;if(fl>=6)return;TF=fl;V3 n=fn(f);Rng r{(u32)k*7919u+17};for(int i=0;i<8;i++)r.f();std::vector<V3> c(w*h),q;std::vector<float> nt(w*h),nq;std::vector<char> ok(w*h),o2;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){V3 s={0,0,0};float N=0;int bad=0;for(int i=0;i<spp;i++){float u=(x+r.f())/w,v=(y+r.f())/h;V3 p=facePt(b,f,Clamp(u,.002f,.998f),Clamp(v,.002f,.998f))+n*.002f;bool bd=false;float M=0;V3 L=radiance(p,cosDir(n,r),r,bd,M);V3 dl=panelL(p,n,r);L=L+dl;M+=lum(dl);if(bd)bad++;else N+=M, s=s+V3{Min(L.x,12),Min(L.y,12),Min(L.z,12)};}
      ok[y*w+x]=bad<spp*.4f;c[y*w+x]=ok[y*w+x]?s*(1.f/(spp-bad)):V3{0,0,0};nt[y*w+x]=ok[y*w+x]?N/(spp-bad):0;}
    for(int it=0;it<64;it++){bool any=false;q=c;nq=nt;o2=ok;for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(!ok[y*w+x]){V3 s={0,0,0};float ns=0;int m=0;for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=w||Y>=h||!ok[Y*w+X])continue;s=s+c[Y*w+X];ns+=nt[Y*w+X];m++;}if(m){q[y*w+x]=s*(1.f/m);nq[y*w+x]=ns/m;o2[y*w+x]=1;any=true;}}c=q;nt=nq;ok=o2;if(!any)break;}
    for(int it=0;it<7;it++){q=c;nq=nt;for(int y=0;y<h;y++)for(int x=0;x<w;x++){V3 s={0,0,0};float ns=0,nm=0,m=0,n0=nt[y*w+x];V3 me=c[y*w+x];float l0=dot(me,{.3f,.6f,.1f});for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=w||Y>=h)continue;V3 z=c[Y*w+X];float l=dot(z,{.3f,.6f,.1f});float g=(i||j)?expf(-Abs(l-l0)/(l0*.30f+.02f)):1;s=s+z*g;m+=g;float v=nt[Y*w+X],k=(i||j)?expf(-Abs(v-n0)/(n0*.30f+.012f)):1;ns+=v*k;nm+=k;}q[y*w+x]=s*(1/m);nq[y*w+x]=ns/nm;}c=q;nt=nq;}
    for(int y=-1;y<=h;y++)for(int x=-1;x<=w;x++){int X=x<0?0:x>=w?w-1:x,Y=y<0?0:y>=h?h-1:y;im[fl][(b.ly[f]+y)*LM+b.lx[f]+x]=c[Y*w+X];in[fl][(b.ly[f]+y)*LM+b.lx[f]+x]=nt[Y*w+X];}});
  for(int fl=0;fl<6;fl++){char nm[32];sprintf(nm,"build/lm%d.ppm",fl);FILE*o=fopen(nm,"wb");fprintf(o,"P6 %d %d 255\n",LM,LM);for(auto&v:im[fl]){u8 c[3]={enc(v.x),enc(v.y),enc(v.z)};fwrite(c,1,3,o);}fclose(o);
    sprintf(nm,"build/ln%d.pgm",fl);o=fopen(nm,"wb");fprintf(o,"P5 %d %d 255\n",LM,LM);for(float v:in[fl]){u8 c=enc(v);fwrite(&c,1,1,o);}fclose(o);}
  static V3 pr[NF*6*PZ*PY*PX];static float pn[NF*6*PZ*PY*PX];static char pk[NF*6*PZ*PY*PX];
  par(6*PZ*PY*PX,[&](int k){int x=k%PX,y=k/PX%PY,z=k/PX/PY%PZ,fl=k/PX/PY/PZ;TF=fl;V3 p=probePos(fl,x,y,z);p.x=Clamp(p.x,-6.9f,24.4f);Rng r{(u32)k*104729u+5};for(int f=0;f<6;f++){V3 s={0,0,0};float N=0;int bad=0,n=spp*2;for(int i=0;i<n;i++){bool bd=false;float M=0;V3 L=radiance(p,cosDir(fn(f),r),r,bd,M);V3 dl=panelL(p,fn(f),r);L=L+dl;M+=lum(dl);if(bd)bad++;else N+=M,s=s+V3{Min(L.x,12),Min(L.y,12),Min(L.z,12)};}
      int q=fl*6*PZ*PY*PX+((f*PZ+z)*PY+y)*PX+x;pk[q]=bad<n/2;pr[q]=pk[q]?s*(1.f/(n-bad)):V3{0,0,0};pn[q]=pk[q]?N/(n-bad):0;}});
  for(int it=0;it<6;it++)for(int fl=0;fl<6;fl++)for(int f=0;f<6;f++)for(int z=0;z<PZ;z++)for(int y=0;y<PY;y++)for(int x=0;x<PX;x++){auto Q=[&](int X,int Y,int Z){return fl*6*PZ*PY*PX+((f*PZ+Z)*PY+Y)*PX+X;};int q=Q(x,y,z);if(pk[q])continue;V3 s={0,0,0};float ns=0;int m=0;for(int c=0;c<6;c++){int X=x+(c==0)-(c==1),Y=y+(c==2)-(c==3),Z=z+(c==4)-(c==5);if(X<0||Y<0||Z<0||X>=PX||Y>=PY||Z>=PZ||!pk[Q(X,Y,Z)])continue;s=s+pr[Q(X,Y,Z)];ns+=pn[Q(X,Y,Z)];m++;}if(m){pr[q]=s*(1.f/m);pn[q]=ns/m;pk[q]=1;}}
  FILE*o=fopen("build/probe.bin","wb");for(int i=0;i<NF*6*PZ*PY*PX;i++){u8 c[4]={enc(pr[i].x),enc(pr[i].y),enc(pr[i].z),enc(pn[i])};fwrite(c,1,4,o);}fclose(o);puts("tamam");}
