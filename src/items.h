// Etkileşimli eşyalar: kapı, dolap, buzdolabı, koltuk, lamba, musluk...
static int useN[32];static int useDay=0;
static bool fresh(int k,int lim){if(useDay!=day){useDay=day;for(int&u:useN)u=0;}return useN[k]++<lim;}
static float gazeP(int i){V3 d=ppl[i].p-pl;d.y=0;float l=len(d);return l<.01f?1:dot(d*(1/l),{jsin(yaw),0,-jcos(yaw)});}
static V3 itemPos(int i){V3 p=its[i].p;if(its[i].a>=0&&hg[its[i].a].mat==20&&pf==6)p=p+(its[i].fl==3?OFF0:OFF1);return p;}
static bool itemOn(int i){It&t=its[i];return t.fl==pf||(pf==6&&t.a>=0&&t.kind==K_DOOR&&hg[t.a].mat==20);}
static bool taken(V3 p){for(int i=0;i<nP;i++)if(ppl[i].on&&ppl[i].fl==pf){V3 d=ppl[i].p-p;d.y=0;if(dot(d,d)<.2f)return true;}return false;}
static int findItem(V3 dir,float range,float minDot,bool sit){V3 e={pl.x,pl.y+eyeH,pl.z};int b=-1;float bs=-9;for(int i=0;i<nIt;i++){if(!itemOn(i))continue;It&t=its[i];if(t.kind==K_SIT&&!sit)continue;V3 d=itemPos(i)-e;float l=len(d);if(l>range)continue;float c=l<.05f?1:dot(d*(1/l),dir);if(c<minDot)continue;float s=c*1.6f-l*.16f-(t.kind==K_SIT?.05f:0);if(s>bs&&!(t.kind==K_SIT&&taken(t.p))){bs=s;b=i;}}return b;}
static int nearItem(float pd){V3 f={jsin(yaw)*jcos(pitch),jsin(pitch),-jcos(yaw)*jcos(pitch)};return findItem(f,1.95f,pd>0?Max(.93f,pd):.74f,sitI<0);}
static int itemState(int i){It&t=its[i];return t.a>=0&&t.kind!=K_SINK?(hg[t.a].tg>.5f)+1:t.kind==K_SWITCH?lampOn[t.fl]+1:t.kind==K_SINK?waterOn+1:0;}
static const char*itemTxt(int i){It&t=its[i];switch(t.kind){case K_SIT:return "Otur";case K_BED:return "Uzan";case K_BOOK:return "Kitap al";case K_PC:return "Bilgisayara bak";case K_SINK:return waterOn?"Suyu kapat":"Suyu aç";case K_TEA:return "Çay al";case K_POT:return "Tadına bak";case K_SWITCH:return lampOn[t.fl]?"Işığı kapat":"Işığı aç";case K_SCREEN:return "Ekrana bak";case K_TV:return "Kamerayı değiştir";case K_PLANT:return "Sula";case K_PHONE:return "Ara";case K_MIC:return "Kayıt al";case K_CAR:return "Kornaya bas";case K_BOARD:return "Planı oku";case K_SHOE:return "Ayakkabıları düzelt";case K_PING:return "Masa tenisi oyna";}return hg[t.a].tg>.5f?"Kapat":"Aç";}
static void standUp(){if(sitI<0)return;It&t=its[sitI];sitI=-1;float f[4][2]={{jsin(t.yaw),-jcos(t.yaw)},{jcos(t.yaw),jsin(t.yaw)},{-jcos(t.yaw),-jsin(t.yaw)},{-jsin(t.yaw),jcos(t.yaw)}};for(auto&d:f)for(float r=.55f;r<1.0f;r+=.2f){float x=t.p.x+d[0]*r,z=t.p.z+d[1]*r;if(!hitB(x,z,.24f)){pl.x=x;pl.z=z;return;}}}
static void itemAct(int i){It&t=its[i];auto say=[&](const char*const*a,int n,int pool){uiToast(a[pick(pool,n)]);};
  if(t.a>=0&&t.kind!=K_SINK){Hinge&h=hg[t.a];h.tg=h.tg>.5f?0:1;h.ins=0;if(h.mat==20||t.kind==K_FRIDGE)for(int k=0;k<nHg;k++)if(k!=t.a&&hg[k].kind==h.kind&&hg[k].mat==h.mat&&hg[k].fl==h.fl&&h.mat==20)hg[k].tg=h.tg;snd(5,h.tg>.5f?.7f:.9f,0);
    if(h.tg>.5f&&t.kind==K_FRIDGE&&fresh(1,2)){static const char*a[]={"Peynir, zeytin, süt... Biri de adını yazıp yoğurt saklamış.","Buzdolabı dolu, elhamdülillah.","Dünden kalan sarma var, kimse söylememiş."};say(a,3,14);}return;}
  switch(t.kind){
   case K_SIT:sitI=i;pl.x=t.p.x;pl.z=t.p.z;yaw=t.yaw;pitch=-.05f;vx=vz=0;break;
   case K_BED:if(fresh(2,1)){bump(1,.03f);tod+=20;uiFade("Yirmi dakika uyudun");}else uiToast("Bugün yeterince dinlendin");break;
   case K_BOOK:{static const char*a[]={"Sözler'den birkaç sayfa okudun.","Mektubat elinde, bir mektup bitirdin.","Lem'alar'ı açtın, altı çizili bir yere denk geldin.","Şualar'dan bir bölüm okudun.","Hastalar Risalesi'ni karıştırdın, birine göndermek için not aldın.","Gençlik Rehberi'ni yeni gelenler için ayırdın.","Siyer kitabını yerine koydun, yanındaki eksikmiş.","Asa-yı Musa'dan bir sayfa okudun.","Kitabın arasından eski bir not çıktı: 'Vazgeçme.'","Rafı düzelttin, ciltler sıraya girdi."};say(a,10,14);if(fresh(3,3)){bump(0,.004f);bump(1,.006f);}break;}
   case K_PC:{static const char*a[]={"Son videonun izlenmesi yükseliyor.","Kurgu programı açık, dosya kaydedilmiş.","Gelen kutusunda 14 yeni teşekkür mesajı var.","Bir yorum: 'Bu video tam zamanında geldi.'","Canlı yayın takvimi hazır.","Ekranda yarım kalmış bir kapak tasarımı var."};say(a,6,14);if(fresh(4,2))subs+=120;break;}
   case K_SINK:waterOn=!waterOn;waterP=t.p;waterT=0;snd(6,.5f,0);break;
   case K_TEA:cupT=60;uiToast("Çayını aldın, afiyet olsun");snd(4,.6f,0);if(fresh(5,3))bump(1,.006f);break;
   case K_POT:{static const char*a[]={"Tuzu tam kararında.","Biraz daha kaynasa iyi olur.","Mercimek nefis, ustanın eline sağlık.","Acısı kaçmış, söyleyelim.","Pilavın dibi tutmuş ama güzel tutmuş."};say(a,5,14);break;}
   case K_SWITCH:lampOn[t.fl]=!lampOn[t.fl];snd(7,.7f,0);break;
   case K_SCREEN:uiToast(t.a==24?"Her cumartesi 20.00. Sen yoksan bir kişi eksiğiz!":t.a==25?"Kampüs projesi: derslikler, konferans salonu, misafirhane, çocuk alanları":t.a==15?"Bugün demli çay, ıhlamur, kuşburnu, sıcak süt ve lokum var":"Ekranda sakin bir desen dönüyor");break;
   case K_TV:{static const int o[]={1,2,3,4,5,6};static int k=0;k=(k+1)%6;tvF=o[k];snd(7,.7f,0);break;}
   case K_PLANT:uiToast(fresh(6,4)?"Suladın, toprağı kurumuştu":"Bugün yeterince sulandı");snd(6,.4f,0);break;
   case K_PHONE:if(fresh(7,4)){static const char*a[]={"Destekçimiz aylık desteğini yeniledi, 4.000 ₺.","Uzun uzun dertleştiniz, dua istedi. 2.000 ₺ gönderecek.","Meşgul çaldı, akşam yeniden ararsın.","Bir esnaf abi 6.000 ₺ göndereceğini söyledi.","Teşekkür ettin, çok duygulandı."};static const float m[]={4,2,0,6,0};int r=pick(14,5);uiToast(a[r]);money(m[r]);bump(3,.004f);}else uiToast("Bugünkü aramalarını tamamladın");snd(0,.4f,0);break;
   case K_MIC:if(fresh(8,1)){float g=1200+lvl*300;subs+=g;uiToast("Kısa bir kayıt aldın, Asosyal ekibi kesip paylaşacak");}else uiToast("Bugünkü kayıt alındı");snd(3,.5f,0);break;
   case K_CAR:snd(8,.8f,0);break;
   case K_BOARD:uiToast("Pzt ve Cum 21.00 müzakere, Çar 21.00 mektup okuma, Cmt 20.00 sohbet, Paz yayla");break;
   case K_SHOE:uiToast(fresh(9,2)?"Ayakkabıları sıraya dizdin, giriş açıldı":"Ayakkabılar zaten düzenli");break;
   case K_PING:{static const char*a[]={"11-9 kazandın, rövanş istiyorlar.","7-11 kaybettin, bahane rüzgâr.","Uzun bir seri oldu, terastakiler alkışladı.","Top aşağı kaçtı, oyun berabere."};say(a,4,14);if(fresh(10,2)){bump(0,.012f);bump(1,.008f);}tod+=6;break;}}}
static void updItems(float dt){
  float te=sitI>=0?1.16f:1.62f;eyeH+=(te-eyeH)*Min(1,dt*7);if(cupT>0)cupT-=dt;if(waterOn&&(waterT+=dt)>25)waterOn=false;
  for(int k=0;k<nHg;k++){Hinge&h=hg[k];if(!h.block||h.kind!=K_DOOR)continue;V3 c={h.h.x+jcos(h.yaw)*h.w*.5f,h.h.y,h.h.z+jsin(h.yaw)*h.w*.5f};bool n=false;for(int i=0;i<nP;i++){Person&q=ppl[i];if(q.on&&q.fl==h.fl&&q.pose==WALK){float a=q.p.x-c.x,b=q.p.z-c.z;if(a*a+b*b<1.7f)n=true;}}if(n&&h.tg<.5f){h.tg=1;h.ins=1;}else if(!n&&h.ins==1){float a=pl.x-c.x,b=pl.z-c.z;if(a*a+b*b>1.2f){h.tg=0;h.ins=0;}}}
  if(tapWorld){tapWorld=false;if(talking==-1&&!camMode&&!tabOpen&&eleT<=0&&namT<=0){V3 f={jsin(yaw)*jcos(pitch),jsin(pitch),-jcos(yaw)*jcos(pitch)},r={jcos(yaw),0,jsin(yaw)},u=cross(r,f);V3 d=norm(f+r*(ndx*g_tx)+u*(ndy*g_ty));V3 e={pl.x,pl.y+eyeH,pl.z};int bp=-1;float bc=.965f;for(int i=0;i<nP;i++){Person&q=ppl[i];if(!q.on||q.fl!=pf||q.pose==WALK)continue;V3 h=q.p+V3{0,q.pose==STAND?1.2f:q.pose==FLOOR?.5f:.95f,0}-e;float l=len(h);if(l<2.8f){float c=dot(h*(1/l),d);if(c>bc){bc=c;bp=i;}}}
      int it=findItem(d,2.7f,.955f,sitI<0);if(it>=0){V3 h=itemPos(it)-e;float c=dot(h*(1/len(h)),d);if(bp<0||c>bc){itemAct(it);return;}}if(bp>=0)talkTo(bp);}}}
static void updHinges(float dt){for(int i=0;i<nHg;i++){Hinge&h=hg[i];h.t+=Clamp(h.tg-h.t,-dt*2.3f,dt*2.3f);}}
static void panelI(int fl,V3 o,Hinge&h){float t=h.t*h.t*(3-2*h.t);M b=tr(o)*ry(h.yaw+h.ang*t);auto bx=[&](float x,float y,float z,float w,float hh,float d,V3 c,int m){put(fl,BOX,b*tr(x,y,z)*sc(w,hh,d),c,m);};
  if(h.mat==20){V3 k={.05f,.052f,.057f};bx(.025f,h.hh/2,0,.05f,h.hh,h.d,k,0);bx(h.w-.025f,h.hh/2,0,.05f,h.hh,h.d,k,0);bx(h.w/2,.05f,0,h.w,.10f,h.d,k,0);bx(h.w/2,h.hh-.03f,0,h.w,.06f,h.d,k,0);for(int s=-1;s<2;s+=2)bx(h.w-.12f,1.08f,s*.05f,.025f,.7f,.025f,{.6f,.6f,.62f},1);return;}
  if(h.kind==K_WASH){put(fl,CYL,b*tr(h.w/2,h.hh/2,-h.d/2)*rx(1.5708f)*sc(h.w,h.d,h.w),h.col,1);put(fl,CYL,b*tr(h.w/2,h.hh/2,-h.d/2-.004f)*rx(1.5708f)*sc(h.w*.72f,h.d+.008f,h.w*.72f),{.05f,.07f,.09f},2);return;}
  bx(h.w/2,h.hh/2,0,h.w,h.hh,h.d,h.col,h.mat);
  if(h.kind==K_DOOR){for(int s=-1;s<2;s+=2){bx(h.w-.10f,1.02f,s*.045f,.13f,.022f,.022f,{.6f,.6f,.62f},1);bx(h.w-.05f,1.02f,s*.028f,.05f,.14f,.012f,{.5f,.5f,.52f},1);}bx(h.w*.5f,1.55f,0,.22f,.9f,h.d+.004f,{.10f,.12f,.14f},2);}
  else if(h.kind==K_FRIDGE){for(int s=-1;s<2;s+=2)bx(h.w-.06f,1.1f,s*(h.d/2+.03f),.025f,.7f,.025f,{.45f,.46f,.48f},1);for(int k=0;k<3;k++)bx(h.w*.5f,.4f+k*.5f,h.ang>0?(h.d/2+.05f):-(h.d/2+.05f),h.w*.8f,.09f,.08f,{.75f,.78f,.80f},0);}
  else bx(h.w-.05f,h.hh*.5f,0,.02f,Min(.16f,h.hh*.4f),h.d+.05f,{.55f,.56f,.58f},1);}
static void drawHinges(){for(int i=0;i<nHg;i++){Hinge&h=hg[i];panelI(h.fl,h.h,h);if(h.mat==20)panelI(6,h.h+(h.fl==3?OFF0:OFF1),h);}
  if(waterOn){int f=(int)((-waterP.y+15)/20);float w=1+.15f*jsin(gT*40);put(f,CYL,tr(waterP.x+(f==4?.06f:0),waterP.y-.14f,waterP.z)*sc(.018f*w,.14f,.018f*w),{.75f,.85f,.92f},2);}
  if(cupT>0&&!camMode&&namT<=0&&trayN<=0){M m=tr(pl.x,pl.y+eyeH-.30f+jsin(bob*8.7f)*.006f,pl.z)*ry(yaw)*tr(.24f,0,-.46f);V3 q=mp(m,{0,0,0});tea(pf,q,1.05f);}}
