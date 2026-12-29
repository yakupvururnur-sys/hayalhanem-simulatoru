// Gün döngüsü: olaylar, vakitler, cumartesi sohbeti, pazar yaylası, bütçe, gün sonu
struct Ev{int g;const char*t,*o[3],*r[3];signed char e[3][5];}; // etki: muhabbet, güç, para(bin), itibar (yüzde), abone(yüz)
static const Ev EV[]={
{G_IC,"Abi 40 kişilik pilav yaptık, haber verdiler: 60 kişi geliyor.",{"Yanına çorba ve ekmek ekleyin, yeter.","Dışarıdan takviye söyleyin.","Sofrayı ikiye bölün, önce misafir yesin."},{"Tamam abi, tencereyi koyduk.","Söyledik abi, yetişiyor.","Güzel olur abi, biz sonra yeriz."},{{1,-1,-1,1,0},{0,1,-8,2,0},{3,-1,0,2,0}}},
{G_IC,"3. kattaki ses sistemi cızırdıyor abi, ders de birazdan başlıyor.",{"Teknikten birini hemen gönderin.","Bugün sessiz mikrofonsuz yapılsın.","Yenisini alalım, kalıcı çözüm olsun."},{"Kablo gevşekmiş abi, halloldu.","Tamam abi, yakın oturttuk herkesi.","Sipariş verdik abi."},{{0,2,0,1,0},{2,0,0,0,0},{0,3,-12,1,0}}},
{G_IC,"2. katın sıcak suyu kesildi abi.",{"Usta çağırın, bugün hallolsun.","Akşama kadar idare edelim.","Kombiye ben bakayım."},{"Usta yolda abi.","Söyledik ama biraz homurdandılar abi.","Abi sen uğraşma dedik ama hallettin, Allah razı olsun."},{{1,2,-4,0,0},{-3,-1,0,0,0},{3,1,-1,0,0}}},
{G_IC,"%s üç gündür bulaşık nöbetinde, yoruldu galiba.",{"Bugün dinlensin, yerine geçen olsun.","Yanına birini verin, beraber yapsınlar.","Nöbet listesine uyulsun."},{"Çok sevindi abi.","Şimdi muhabbet ede ede yıkıyorlar abi.","Tamam abi."},{{3,2,0,0,0},{4,1,0,0,0},{-2,1,0,0,0}}},
{G_IC,"Erzak azaldı abi. Toptancıya mı gidelim, marketten mi alalım?",{"Toptancıya gidin, ayın sonuna yetsin.","Marketten iki günlük alın.","Bir esnaf abiye danışın."},{"Aldık abi, depo doldu.","Aldık abi, haftaya yine lazım olur.","Çuvalla göndermiş abi, Allah bereket versin."},{{0,2,-15,0,0},{0,-1,-6,0,0},{1,1,0,2,0}}},
{G_SM,"Abi video yayında ama başlığı yanlış anlayanlar var. Yorumlar karıştı.",{"Başlığı düzeltin, sabit yorumla açıklayın.","Videoyu kaldırıp yeniden yükleyin.","Kısa bir açıklama videosu çekin."},{"Düzelttik abi, ortalık sakinledi.","Kaldırdık abi, izlenme gitti ama içimiz rahat.","Çektik abi, o da güzel izlendi."},{{0,1,0,2,15},{0,-1,0,3,-10},{0,-2,0,4,40}}},
{G_SM,"Bu hafta iki konu var abi: namaza başlamak ve yalnızlık. Hangisini öne alalım?",{"Namaza başlamak.","Yalnızlık, gelenlerin derdi bu.","İkisini birleştirin."},{"Başladık abi.","Haklısın abi, 3. kata gelenler hep bunu soruyor.","Zor ama güzel olur abi."},{{0,1,0,2,30},{2,0,0,2,45},{0,-2,0,3,60}}},
{G_SM,"Asosyal'den %s bir kısa video kesti, bir gecede çok izlendi abi!",{"Tebrik edin, benzerlerini hazırlasın.","Uzun videoya yönlendirme ekleyin.","Güzel, ama acele etmeyelim."},{"Çok sevindi abi, üç tane daha hazırlıyor.","Ekledik abi, uzun video da canlandı.","Tamam abi."},{{2,1,0,1,60},{0,1,0,2,90},{0,0,0,1,30}}},
{G_SM,"Çekim ışığı patladı abi, akşam çekim var.",{"Yedeği kullanın, yenisini de alın.","Pencere önünde çekin.","Çekimi yarına alın."},{"Aldık abi.","Gün ışığı daha güzel oldu abi.","Tamam abi, misafire haber verdik."},{{0,1,-7,0,10},{1,0,0,0,15},{0,-2,0,-1,-10}}},
{G_SM,"Bir marka reklam teklif etti abi. Parası iyi ama içerik bize uymuyor.",{"Kibarca reddedin.","İçeriği bize uyarsa konuşuruz.","İletişim ekibi baksın."},{"Reddettik abi, içimiz rahat.","Söyledik abi, vazgeçtiler.","İletti abi."},{{1,1,0,3,0},{0,0,0,1,0},{0,0,2,0,0}}},
{G_IL,"Abi bir destekçimiz kızgın, 'paranın nereye gittiğini bilmiyorum' diyor.",{"Beni bağlayın, ben konuşayım.","Aylık rapor gönderelim.","Çaya davet edin, yerinde görsün."},{"Konuştuktan sonra desteğini artırdı abi.","Gönderdik abi, teşekkür etti.","Geldi abi, gözleri doldu."},{{0,-1,14,2,0},{0,0,6,3,0},{2,0,10,3,0}}},
{G_IL,"Bugün aramalar az geçti abi, ekip biraz düştü.",{"İnip bir çay içelim beraber.","Eski destekçilere teşekkür araması yapın.","Yarın daha çok ararsınız."},{"Moral oldu abi.","Üç kişi yeniden başladı abi.","İnşallah abi."},{{3,3,0,0,0},{0,1,11,2,0},{0,-2,0,0,0}}},
{G_IL,"Bir abimiz ismini vermeden mutfağa destek olmak istiyor.",{"Kabul edin, ismini kimseye sormayın.","Erzak olarak alalım.","Yatakhaneye yönlendirin."},{"Allah kabul etsin dedi abi.","Kamyonla geldi abi!","Çarşaflar yenilendi abi."},{{1,0,20,1,0},{2,2,9,0,0},{3,2,4,0,0}}},
{G_KA,"Üniversitede stant açtık abi, ilgi çok. Kitap yetişmiyor.",{"Yeni kitap gönderin.","İsimlerini alın, cumartesiye çağırın.","Çay da götürün."},{"Hepsi dağıldı abi.","27 isim aldık abi.","Kuyruk oldu abi, herkes gülüyor."},{{0,1,-6,3,10},{2,1,0,3,20},{3,0,-1,2,10}}},
{G_KA,"Yurttan beş öğrenci düzenli ders istiyor abi. Kim gitsin?",{"%s gitsin, dili tatlıdır.","Onlar buraya gelsin.","Sırayla gidilsin."},{"Çok uygun abi.","Bu akşam geliyorlar abi.","Liste yaptık abi."},{{2,-1,0,3,0},{3,0,-1,2,0},{1,1,0,1,0}}},
{G_ANA,"Abi %s ile %s arasında bir kırgınlık var, konuşmuyorlar.",{"İkisini de çaya çağırıyorum.","Aynı göreve verin, kaynaşsınlar.","Biraz zaman verin."},{"Helalleştiler abi, elhamdülillah.","Önce sessizdiler, şimdi gülüşüyorlar abi.","Tamam abi, takip ediyoruz."},{{5,0,0,0,0},{3,1,0,0,0},{-2,-1,0,0,0}}},
{G_ANA,"%s ana gruba sürekli alakasız video atıyor abi. Malumatlar arada kaynıyor.",{"Özelden güzelce söyleyin.","Gruptan uyarı yazıyorum.","Gruptan alın, ekip grubunda kalsın."},{"Özür diledi abi, düzeldi.","Grup düzeldi ama biraz bozuldu abi.","Aldık abi, grup sakinledi."},{{2,1,0,0,0},{-2,3,0,0,0},{-3,4,0,0,0}}},
{G_IKA,"Gece kapıya bir genç geldi abi, evden çıkmış. Ne yapalım?",{"İçeri alın, ailesine de haber verelim.","Çay verin, ben konuşacağım.","Bu gece 2. katta misafir edin."},{"Annesiyle konuştu abi, ağladılar.","Anlattı abi, rahatladı.","Yatak hazırladık abi."},{{4,0,0,3,0},{4,-1,0,2,0},{3,-1,0,1,0}}},
{G_IKA,"Bir misafir videoda gördüğü hocayla görüşmek istiyor, ısrar ediyor abi.",{"Cumartesi sohbetine davet edin.","Müsaitse beş dakika görüştürün.","Derdini siz dinleyin."},{"Ön sıradan yer istedi abi.","Uçarak gitti abi.","Aslında dertleşmek istiyormuş abi."},{{1,1,0,2,0},{2,-1,0,3,0},{4,0,0,2,0}}},
{G_IKA,"Dersliğe 15 kişi beklerken 32 kişi geldi abi.",{"4. kattaki salona alın.","İki gruba bölün.","Teras müsait, oraya çıkın."},{"Salon şenlendi abi.","Bir hoca daha bulduk abi.","Hava da güzeldi abi, bayıldılar."},{{1,1,0,3,5},{1,-1,0,3,5},{4,0,0,2,5}}},
{G_KA,"Kampüs projesinin çizimleri geldi abi. Önce hangi bölümü anlatalım?",{"Derslikler ve Kur'an eğitim alanları.","Büyük konferans salonu.","Misafirhane ve çocuk alanları."},{"Tanıtımı hazırlıyoruz abi.","Görseli paylaştık abi, herkes heyecanlandı.","Aileler çok sevindi abi."},{{1,1,0,2,5},{0,0,0,3,20},{3,0,0,2,10}}},
{G_IL,"Yardım kolileri hazır abi, dağıtıma çıkılacak. Kimler gitsin?",{"Gönüllülerle beraber gidilsin.","Mahalle mahalle liste yapın.","Ben de geliyorum."},{"Çocukların yüzü güldü abi.","Kimse atlanmadı abi.","Sen gelince herkes şevke geldi abi."},{{3,-1,-8,3,0},{1,1,-8,4,0},{4,-1,-8,3,0}}},
{G_SM,"Bu hafta bir yazar konuk geliyor abi. Söyleşi mi, konferans mı yapalım?",{"Samimi bir söyleşi olsun.","Salonda konferans olsun.","İkisi de; kısa kesitleri Asosyal çıkarsın."},{"Çok güzel sohbet oldu abi.","Salon doldu taştı abi.","Yetiştik abi ama yorulduk."},{{2,0,0,2,25},{0,-1,0,4,20},{1,-3,0,4,60}}},
{G_SM,"Sohbetleri podcast olarak da yayınlayalım mı abi?",{"Evet, arşivi de yükleyin.","Önce son bölümlerle deneyin.","Ses temizliği bitmeden olmasın."},{"Yolda dinleyenler yazmaya başladı abi.","Güzel başladı abi.","Tamam abi, sesi düzeltiyoruz."},{{0,-2,0,2,50},{0,0,0,1,25},{0,1,0,1,0}}},
{G_IL,"Ankara ve İstanbul'dan arkadaşlar gelmek istiyor abi, iki gün kalacaklar.",{"Buyursunlar, 2. katı hazırlayın.","Cumartesi sohbetine denk getirin.","Bu sefer biz gidelim."},{"Hasret giderdik abi.","Cumartesi çok kalabalık olacak abi.","Yola çıkan ekip hazır abi."},{{4,-1,-4,1,0},{3,0,-3,3,10},{2,-2,-7,3,5}}},
{G_ANA,"Abi cumartesi için kim gelecek diye sordum, üç kişi hiç dönmedi.",{"Hepsini tek tek etiketle.","Ben yazarım, sen devam et.","Dönmeyene otopark var, öyle yaz."},{"Etiketledim abi, bir anda herkes yazdı.","Senin adını görünce cevaplar yağdı abi.","Üçü de iki dakikada döndü abi."},{{0,2,0,0,0},{1,2,0,0,0},{-2,4,0,0,0}}},
{G_ANA,"%s bugün üçüncü kez geç kaldı abi. Ekip bekledi.",{"Yarın ilk o gelsin, kapıyı o açsın.","Bir derdi mi var, sorun.","Bu hafta bulaşık onda."},{"Anahtarı verdim abi, gözü korktu.","Annesi hastaymış abi, kimseye söylememiş.","Eldivenleri taktı abi, söylenmiyor."},{{0,3,0,0,0},{5,0,0,0,0},{-1,3,0,0,0}}},
{G_IC,"3. katın halısına çay döküldü abi, leke çıkmıyor.",{"Profesyonel yıkama çağırın.","Karbonatla deneyin.","O karo halıyı değiştirin."},{"Geldiler abi, yepyeni oldu.","Çıktı abi, annemin yöntemi.","Değişti abi, yedek karo varmış."},{{0,1,-5,0,0},{1,1,0,0,0},{0,1,-2,0,0}}},
{G_IC,"Asansör iki kat arasında durdu abi, içinde iki kişi var!",{"Servisi arayın, konuşup sakinleştirin.","Ben geliyorum.","Tezahürat yapın, moral olsun."},{"Çıktılar abi, içeride ezber yapmışlar.","Sen gelince çalıştı abi.","Gülmekten korkmayı unuttular abi."},{{1,1,-3,0,0},{3,0,0,0,0},{4,-1,-3,0,0}}},
{G_SM,"Yeni çektiğimiz videonun sesi bozuk abi. Akşam yayında olacaktı.",{"Baştan çekin, acele etmeyin.","Altyazıyla kurtarın.","Yayını yarına alın, açıklama yapın."},{"Çektik abi, ikinci daha güzel oldu.","Fena olmadı abi ama içime sinmedi.","Duyurduk abi, anlayışla karşıladılar."},{{0,-2,0,2,20},{0,1,0,-2,10},{1,1,0,1,-5}}},
{G_SM,"Bir takipçi videoyu izleyip babasıyla barışmış abi, uzun uzun yazmış.",{"İzin alıp isimsiz paylaşın.","Arayın, cumartesiye davet edin.","Bize kalsın, mahrem olsun."},{"Çok kişi ağlamış abi.","Babasıyla geliyorlar abi!","Haklısın abi, dua ettik."},{{2,0,0,3,55},{4,0,0,2,15},{2,0,0,2,0}}},
{G_SM,"%s iki gündür kısa video atmıyor abi, sırası onundu.",{"Etiketliyorum, cevap versin.","İşi bölüşün, yükü hafiflesin.","Akşama kadar gelmezse otopark."},{"Hemen yazdı abi, bilgisayarı bozulmuş.","Rahatladı abi, teşekkür etti.","Bir saatte üç video geldi abi."},{{0,2,0,0,10},{3,1,0,0,5},{-2,3,0,0,25}}},
{G_IL,"Bir destekçimiz yanlışlıkla iki kere göndermiş abi.",{"Hemen iade edin, teşekkür edin.","Arayıp soralım.","Gelecek aya sayalım mı diye sorun."},{"Çok şaşırdı abi, 'size güvenim arttı' dedi.","Kalsın dedi abi, hayrına olsun.","Kabul etti abi."},{{0,0,-5,5,0},{0,0,7,2,0},{0,1,0,2,0}}},
{G_IL,"Aylık raporda bir kalem yanlış girilmiş abi. Kimse fark etmedi.",{"Düzeltip açıkça duyurun.","Sessizce düzeltin.","Baştan hazırlayın, iki kişi kontrol etsin."},{"Takdir ettiler abi.","Düzelttik abi, içim pek rahat değil.","Bitti abi, bu sefer kuruşu kuruşuna."},{{1,0,0,4,0},{-1,0,0,-1,0},{0,1,0,2,0}}},
{G_KA,"Üniversitedeki standın yanına bangır bangır müzik kurdular abi.",{"Çay ikram edip tanışın.","Yer değiştirin.","Sabredin, akşama toplarlar."},{"Arkadaş olduk abi, ikisi cumartesi geliyor!","Daha işlek yer bulduk abi.","Sesimiz kısıldı abi."},{{4,0,-1,3,10},{0,1,0,2,10},{0,-2,0,0,0}}},
{G_KA,"%s stant malzemelerini kaybetmiş abi, afişler yok.",{"Beraber yenisini yapın.","Masrafını ekipten değil bizden karşılayın.","Bir daha emanet almasın."},{"Yenisi daha güzel oldu abi.","Çok mahcup oldu abi, teşekkür etti.","Üzüldü abi, biraz ağır oldu galiba."},{{3,0,-1,1,0},{2,0,-3,0,0},{-4,1,0,0,0}}},
{G_IKA,"Misafirlerden biri sürekli fotoğraf çekiyor abi, rahatsız olanlar var.",{"Güzelce rica edin.","Hatıra fotoğrafı çekip gönlünü alın.","Lütfü bu, idare edin."},{"Özür diledi abi, sildi.","Çok mutlu oldu abi, telefonu cebine koydu.","Bir saat daha çekti abi."},{{1,1,0,1,0},{3,0,0,2,0},{-1,0,0,-1,0}}},
{G_IKA,"Anne babasıyla gelen bir genç var abi. Ailesi biraz endişeli.",{"Ofise buyursunlar, ben ağırlayayım.","Katları gezdirin, çay ikram edin.","Mutfakta beraber yemek yesinler."},{"Babası giderken sarıldı abi.","İçleri rahatladı abi.","Annesi tarif istedi abi!"},{{2,-1,0,4,0},{1,0,0,3,0},{4,0,-1,3,0}}},
{G_IKA,"Dersten sonra iki grup tartışmış abi, sesler yükselmiş.",{"İkisini de çağırın, dinleyeyim.","Çayı koyun, aynı masaya oturtun.","Uyarı yazıyorum."},{"Özür dilediler abi.","On dakikada gülüşmeye başladılar abi.","Sustular abi ama soğuklar."},{{3,1,0,0,0},{5,0,0,0,0},{-2,1,0,0,0}}}};
const int NEV=sizeof(EV)/sizeof(EV[0]);
static const char*GN[]={"Selim","Oğuz","Cemil","Rıdvan","Tarık","Okan","Volkan","Sinan","Umut","Kaan"};
static const char*GT[3][3]={{"dersin ortasında hizmeti anlatıyorduk, konuyu yarım saat bardağın hangi elle tutulacağına getirdi.","yeni gelen gencin derdini dinlerken araya girip sakalının boyunu sordu, çocuk çekindi.","kampüs için ne yapabiliriz dedik, 'önce şu terlikler düzelsin' deyip başka konu açtırmadı."},
 {"herkese 'abi sen efsanesin' deyip fotoğraf istiyor. Derste ne anlatıldı dedik, başka şeyden bahsetti.","üç saattir konuşuyor abi, ne dediğini biz de anlamadık. Sürekli hayranım diyor.","'ben de buranın müdürü olurum' dedi, sonra asansörde kayboldu."},
 {"her gün Risale okuyormuş, takıldığı yerleri not almış. Sessiz ama çok dikkatli.","ders videolarını baştan sona dinlemiş. 'Ben ne iş yapabilirim' diye sordu, bardakları yıkadı.","Risale okumak istiyor, nereden başlayacağını sordu. İki arkadaşını da getirecek."}};
static const char*TAGS[3]={"Çok mübarek","Lütfü","Gelecek vaad ediyor"};
static int trayN=0,sohA=0,sohB=0,served=0,mekA=0,mekB=0,outA=0,ct=0,ctQ=0,ctInv=0;static bool cupOn[190],ctOn=false,ctDone=false,ctAsk=false;
static int ilA=0,kaA=0,nmA=0,nmB=0,clA=0,emo[3],pkLv=-1;static int visI();static void visEnd();static void updVis(float);static void updGroups(float);static void info6();static void updChat(float);static bool chatReply(int,int);static void chatDay();static void photoMsg(int,int,const char*,int,int);
static int day=1,lvl=0,evI=-1,evOld[4]={-1,-1,-1,-1},evOn=0,gty=0,vk=0,vkOn=-1,parkI=-1,nob=0,task=0,tf=0,audA,audB,yayA,yayB,cand=9;static bool won=false,sohOn=false,sohDone=false,trip=false,loaded=false,ses=false;
static float para=250000,evT=12,evW=0,vkT=0,parkT=0,shT=0,seatT=0,dayK=1;static V3 pkP;static int pkF,pkPose;static float pkY,pkS;
static char fb[700];static int fn_;static void fs0(){fn_=0;fb[0]=0;}static void fs(const char*s){while(*s&&fn_<698)fb[fn_++]=*s++;fb[fn_]=0;}
static void fnum(int v){if(v<0){fs("-");v=-v;}char t[16];int n=0,k=0;do{if(k&&k%3==0)t[n++]='.';t[n++]='0'+v%10;v/=10;k++;}while(v);char o[2]={0,0};while(n){o[0]=t[--n];fs(o);}}
static const char*rnm(){static const u8 a[]={0,1,6,7,8,9,10,11,12,13,14,15,16,17,18,19};static int l=-1;int r;do r=(int)(rf()*16)%16;while(r==l);l=r;return ppl[a[r]].name;}
static const char*fmt(const char*t){fs0();char o[2]={0,0};while(*t){if(t[0]=='%'&&t[1]=='s'){fs(rnm());t+=2;}else{o[0]=*t++;fs(o);}}return fb;}
static const char*DN[]={"Pazartesi","Salı","Çarşamba","Perşembe","Cuma","Cumartesi","Pazar"};
static void money(float k){para+=k*1000;if(para<0)para=0;stats();}
static void pkBack(int i){Person&q=ppl[i];q.fl=pkF;q.p=pkP;q.yaw=pkY;q.pose=pkPose;q.seat=pkS;q.np=0;}
static void toPark(int i){if(pkLv>=0){pkBack(pkLv);pkLv=-1;}Person&q=ppl[i];parkI=i;parkT=0;pkP=q.p;pkF=q.fl;pkPose=q.pose==WALK?STAND:q.pose;pkY=q.yaw;pkS=q.seat;q.fl=6;q.seat=.45f;q.p={-3.0f,-120,13.6f};q.yaw=0;V3 p[]={{-3,-120,7.2f},{.6f,-120,.5f},{1.5f,-120,-7.2f},{2.4f,-120,-7.5f},{3.0f,-120,-8.12f}};go(q,p,5,SIT,0);}
static void fromPark(bool walk=false){if(parkI<0)return;int i=parkI;parkI=-1;if(!walk){pkBack(i);return;}Person&q=ppl[i];V3 p[]={{2.4f,-120,-7.5f},{1.5f,-120,-7.2f},{.6f,-120,.5f},{-3,-120,7.2f},{-3,-120,14.1f}};go(q,p,5,STAND,3.14f);pkLv=i;}
static void sys(const char*w,const char*t){talking=-2;uiSay(w,t);}
static void sysEnd(){talking=-1;uiSay("","");}
static void crowd(bool on,int lim=99){for(int i=audA;i<audB;i++){ppl[i].on=on&&i-audA<lim;cupOn[i]=false;}trayN=served=0;}
static void circle2(bool on){for(int i=mekA;i<mekB;i++)ppl[i].on=on;}
static int circ(){int d=(day-1)%7;return d==0||d==4?1:d==2?2:0;}
static void namSet(bool on);static void critReset();
static void startDay(){tod=450;vk=0;vkOn=-1;evOn=0;evT=10;sohOn=sohDone=ses=false;trip=false;visEnd();critReset();chatDay();if(pkLv>=0){pkBack(pkLv);pkLv=-1;}task=0;ctOn=ctDone=ctAsk=false;ctInv=0;circle2(false);crowd(false);fromPark();pages=0;phase=-1;uiVakit("");for(int g=0;g<6;g++)uiReplyClear(g);uiObj("Masana geç, sabah okumasını yap (20 sayfa)");uiClock(day,(int)tod);stats();}
static void afterRead(){pT=0;uiMsg(0,ppl[8].name,(day&1)?"[p|Bugün okuma|20 sayfa yaptım:6|Yapacağım:2]\n@herkes":"[p|Bugün okuma|20 sayfa yaptım:5|Yapacağım:1]\n@herkes",0);if(day==1){phase=0;uiObj("Tableti aç, Ana Grup'a düşecek malumatı bekle");return;}
  if(day%7==0){phase=200;sys("Pazar","Bugün pazar. Vakıflarla aramızda yaylaya çıkıyor muyuz?");uiChoice(40,"Çıkıyoruz, minibüsü hazırlayın");uiChoice(41,"Bugün binada kalalım");uiEnd();return;}
  phase=100;ct=circ();uiObj(ct==1?"Bu akşam 21.00'de 4. katta müzakere var":ct==2?"Bu akşam 21.00'de İletişim salonunda mektup okuma var":day%7==6?"Bugün cumartesi: 20.00'de 4. katta sohbet var":"İşler açıldı: malumatları takip et, katları dolaş");}
static void endDay(){float inc=14000+st[3]*16000+subs/1e6f*1500,out=17000+lvl*1200;para+=inc-out;if(para<0)para=0;st[1]=Clamp(st[1]*.90f-.02f,0,1);st[0]=Clamp(st[0]*.90f-.01f,0,1);st[3]=Clamp(st[3]*.92f-.01f,0,1);fromPark();crowd(false);
  fs0();fs("Bağış ve kanal geliri ");fnum((int)inc);fs(" ₺, gider ");fnum((int)out);fs(" ₺. Kasada ");fnum((int)para);fs(" ₺ var. Abone sayısı ");fnum((int)subs);fs(". ");fs(st[1]<.3f?"Ekip çok yoruldu, yayla veya izin iyi gelir.":st[0]<.35f?"Muhabbet azaldı, kişilerle biraz oturmak lazım.":"Ekip iyi, Allah bereket versin.");
  phase=300;stats();static char h[48];int n=0;for(const char*c=DN[(day-1)%7];*c;)h[n++]=*c++;for(const char*c=" bitti";*c;)h[n++]=*c++;h[n]=0;uiFinish(h,fb,"Yeni güne başla");}
EX void nextDay(){if(phase!=300)return;
#ifdef V2
  playReset();
#endif
  day++;pf=0;pl={2.2f,0,4.4f};yaw=.85f;pitch=-.05f;camMode=0;startDay();uiSave();uiToast(DN[(day-1)%7]);}
EX float saveGet(int i){switch(i){case 0:return day;case 1:return (int)(subs/1000);case 2:return (float)(subs-(int)(subs/1000)*1000.0);case 3:return st[0];case 4:return st[1];case 5:return st[3];case 6:return para;case 7:return lvl;case 8:return won;}return 0;}
EX void saveSet(int i,float v){switch(i){case 0:day=(int)v;break;case 1:subs=v*1000.0;break;case 2:subs+=v;break;case 3:st[0]=v;break;case 4:st[1]=v;break;case 5:st[3]=v;break;case 6:para=v;break;case 7:lvl=(int)v;break;case 8:won=v>.5f;break;}}
EX void begin(){startDay();uiStudio(lvl,60000*(lvl+1));}
EX void upgrade(){float c=60000.f*(lvl+1);if(lvl>=8)return;if(para<c){uiToast("Bütçe yetmiyor");return;}para-=c;lvl++;stats();uiStudio(lvl,60000*(lvl+1));uiToast("Stüdyo gelişti, videolar daha çok izlenecek");uiSave();}
EX void joinVakit(){if(drv){uiToast("Önce arabayı durdurup in");return;}if(vkOn<0||pf==7||eleT>0||talking!=-1||rideT>=0||namT>0)return;vkOn=-1;uiVakit("");tod+=12;bump(0,.012f);bump(1,.02f);if(camMode)camMode=0;namT=5;namSet(true);}
static bool namSv[190];static void namSet(bool on){for(int i=audA;i<audB;i++){if(on){namSv[i]=ppl[i].on;ppl[i].on=false;}else ppl[i].on=namSv[i];}for(int i=nmA;i<nmB;i++)ppl[i].on=on;}
static int sndr(int g){int a[]={6,0,8,ilA,13,kaA};return a[g];}
static void chatYield();
static void launch(){chatYield();evOn=0;evW=0;float r=rf();
  if(day%7==6&&!ses&&tod>840){ses=true;evI=1;evOn=1;uiMsg(G_IC,ppl[13].name,"Abi akşamki sohbet için 4. kattaki ses sistemi cızırdıyor.",0);}
  else if(r>.80f){evOn=6;evW=20;info6();}
  else if(r<.17f){evOn=2;gty=(int)(rf()*3)%3;guest=(int)(rf()*10)%10;fs0();fs("Abi bir misafir var, ");fs(GN[guest]);fs(": ");fs(GT[gty][(int)(rf()*3)%3]);fs(" Nasıl yazalım?");{static const u8 gp[3]={2,3,4};photoMsg(G_IKA,seatIka,fb,gp[guest%3],-1);}for(int i=0;i<3;i++)uiReply(G_IKA,i,TAGS[i]);}
  else if(r<.27f&&parkI<0){static const int c[4]={9,10,11,12};cand=c[(int)(rf()*4)%4];evOn=3;fs0();fs("Abi ");fs(ppl[cand].name);fs(" patladı valla. Ödevi üst üste yapmadı. Ne yapalım?");uiMsg(G_ANA,ppl[smLead].name,fb,0);uiReply(G_ANA,0,"Otopark cezası. Bitirmeden Hayalhanem'e girmeyecek.");uiReply(G_ANA,1,"Bir gün daha süre verin.");uiReply(G_ANA,2,"Bana gelsin, önce bir konuşalım.");}
  else{evOn=1;for(int k=0;k<12;k++){evI=(int)(rf()*NEV)%NEV;bool b=false;for(int o:evOld)b|=o==evI;if(!b)break;}for(int k=3;k;k--)evOld[k]=evOld[k-1];evOld[0]=evI;uiMsg(EV[evI].g,ppl[sndr(EV[evI].g)].name,fmt(EV[evI].t),0);}
  if(evOn==1)for(int i=0;i<3;i++)uiReply(EV[evI].g,i,fmt(EV[evI].o[i]));
  snd(0,.7f,0);uiObj(evOn==6?"Ana Grup'a fotoğraflı malumat geldi":"Yeni malumat var: tabletten cevap ver");}

#ifdef V2
static bool playBusy();
#endif
static void evDone(){evOn=0;evT=26+rf()*22;
#ifdef V2
  if(playBusy())return;
#endif
  uiObj(sohOn&&!sohDone?"Cumartesi sohbeti başladı: asansörle 4. kata gel":"Katları dolaş, malumatları takip et");}
static void emoAns(int g,int c);
static bool lifeReply(int g,int c){if(chatReply(g,c))return true;if(phase!=100||!evOn)return false;
  if(evOn==1&&EV[evI].g==g){const Ev&e=EV[evI];uiReplyClear(g);uiMsg(g,"Ofis 1",fmt(e.o[c]),1);uiMsg(g,ppl[sndr(g)].name,fmt(e.r[c]),0);bump(0,e.e[c][0]*.01f);bump(1,e.e[c][1]*.01f);money(e.e[c][2]);bump(3,e.e[c][3]*.01f);subs+=e.e[c][4]*100;evDone();return true;}
  if(evOn==2&&g==G_IKA){uiReplyClear(g);uiMsg(g,"Ofis 1",TAGS[c],1);uiTag(GN[guest],TAGS[c]);static const char*ok[3]={"Aynen abi, çok mübarek.","Lütfü bu ya, tamam abi.","Derslere yazıyorum abi, sahip çıkacağız."};if(c==gty){bump(1,.02f);bump(3,.01f);uiMsg(g,ppl[seatIka].name,ok[c],0);}else{bump(1,-.01f);uiMsg(g,ppl[seatIka].name,"Emin misin abi? Bana öyle gelmedi ama yazıyorum.",0);}evDone();return true;}
  if(evOn==3&&g==G_ANA){uiReplyClear(g);static const char*r[]={"Otopark cezası. Bitirmeden Hayalhanem'e girmeyecek.","Bir gün daha süre verin.","Bana gelsin, önce bir konuşalım."};uiMsg(g,"Ofis 1",r[c],1);if(c==0){toPark(cand);uiTag(ppl[cand].name,"Otoparkta");bump(1,.03f);bump(0,-.015f);uiMsg(g,ppl[smLead].name,"Tamam abi, defterini alıp karşıdaki otoparka gitti.",0);}else if(c==1){uiTag(ppl[cand].name,"Son şans");bump(0,.015f);bump(1,-.015f);uiMsg(g,ppl[smLead].name,"Söyledim abi, son şansı.",0);}else{uiTag(ppl[cand].name,"Görüşüldü");bump(0,.03f);uiMsg(g,ppl[smLead].name,"İyi geldi abi, akşama yapacağım diyor.",0);}evDone();return true;}
  if(evOn==6&&g==G_ANA){uiReplyClear(g);emoAns(g,c);bump(0,.008f);evDone();return true;}
  if(evOn==4&&g==G_ANA){uiReplyClear(g);static const char*r[]={"Gelecek vaad eden iki kişiyi çağırın.","Uzun zamandır destek olan esnaf abileri çağırın.","Geçen günkü Lütfü'yü de alın, renk olsun."},*a[]={"Çok sevinirler abi, haber veriyorum.","Tamam abi, işten çıkıp geliyorlar.","Emin misin abi? Peki, haber verelim."};uiMsg(g,"Ofis 1",r[c],1);uiMsg(g,ppl[leader].name,a[c],0);ctInv=c;evDone();uiObj(ct==1?"21.00'de 4. katta müzakere var":"21.00'de İletişim salonunda mektup okuma var");return true;}
  return false;}
static void goYayla(){pf=7;pl={2.5f,-140,6.0f};yaw=-.25f;pitch=0;tod=630;phase=210;trip=true;task=0;vkOn=-1;uiVakit("");uiObj("Yayladasın: önce ateşi yak");uiClock(day,(int)tod);}
static void goHome(){int n=(task&1)+(task>>1&1)+(task>>2&1);pf=3;pl={-4.4f,-60,1.7f};yaw=3.0f;pitch=0;tod=1050;vk=2;phase=100;evT=14;bump(1,.05f+.06f*n);bump(0,.02f+.03f*n);trip=false;
  float r=rf();const char*s=nob==0?"Hoş geldiniz abi. Her şey yolunda, üç misafir ağırladık.":nob==1?(r<.6f?"Hoş geldiniz abi. Ufak bir su kaçağı vardı, hallettim.":"Abi biri kapıda beklemiş, görmemişim. Hakkınızı helal edin."):"Abi ben biraz uyuyakalmışım... Kapıyı çalanlar olmuş.";
  if(nob==0){bump(3,.02f);bump(1,-.02f);}else if(nob==1&&r>=.6f)bump(3,-.02f);else if(nob==2)bump(3,-.04f);static const int ni[]={0,13,15};uiMsg(G_ANA,ppl[ni[nob]].name,s,0);snd(0,.7f,0);uiObj("Döndünüz: nöbetçinin malumatını oku");}

#ifdef V2
static void evYol();
#endif
static bool lifeChoose(int c){if(talking!=-2)return false;
  if(c==29){sysEnd();return true;}
  if(c>=50&&c<=52){static const char*t[3]={"Davetli gençlerden biri çekinerek söz aldı, öyle güzel bağladı ki herkes sustu.","Esnaf abilerden biri dükkânında yaşadığı bir hatırayı anlattı, konu herkesin içine oturdu.","Lütfü araya girip hiç alakası olmayan bir şey anlattı. Herkes gülmemek için birbirine baktı."};if(c==51)bump(0,.02f);if(c==50)bump(1,.02f);if(c==52)bump(3,.01f);sys(ct==1?"Müzakere":"Mektup okuma",t[ctInv]);uiChoice(53,ctInv==2?"Gülümseyip konuyu toparla, dua ile bitir":"Allah razı olsun, dua ile bitirelim");uiEnd();return true;}
  if(c==53){sysEnd();ctDone=true;static const float m[3]={.05f,.04f,.02f},g[3]={.03f,.01f,-.02f};bump(0,m[ctInv]);bump(1,g[ctInv]);if(ctInv==1)money(12);uiToast(ct==1?"Müzakere bitti, gönüller ısındı":"Mektup okuma bitti, daire biraz daha kenetlendi");uiObj("Masana dönüp günü bitirebilirsin");return true;}
  if(c==41){sysEnd();phase=100;evT=6;bump(1,-.02f);uiObj("Bugün binadasın: malumatları takip et");return true;}
  if(c==40){sys("Nöbetçi","Biri binada kalmalı. Kimi bırakalım?");static char a[3][80];static const char*d[]={": iki gündür nöbette ama işini aksatmaz",": elinden iş gelir, bazen dalgın",": ben kalırım diye ısrar ediyor, dün hiç uyumamış"};static const int ni[]={0,13,15};for(int i=0;i<3;i++){int n=0;for(const char*q=ppl[ni[i]].name;*q;)a[i][n++]=*q++;for(const char*q=d[i];*q&&n<78;)a[i][n++]=*q++;a[i][n]=0;uiChoice(42+i,a[i]);}uiEnd();return true;}
  if(c>=42&&c<=44){nob=c-42;uiFade("Yola çıkıldı");snd(3,.5f,0);sys("Yolda","Minibüs tırmanıyor, camlar buğulandı. Önden biri sordu: \"Abi yolda ne yapalım?\"");uiChoice(45,"Bir ders açın, dinleyelim");uiChoice(46,"Muhabbet edelim, herkes bir hatıra anlatsın");uiChoice(47,"Yorgunlar uyusun, sessiz gidelim");uiEnd();return true;}
  if(c>=45&&c<=47){if(c==45){bump(1,.02f);bump(3,.01f);}if(c==46)bump(0,.04f);if(c==47)bump(1,.04f);sysEnd();
#ifdef V2
    evYol();
#else
    uiFade("Yayla");goYayla();
#endif
    return true;}
  return false;}
static void yaylaAct(int n);
static void standUp();
static void lifeAct(int n){
  if(n==150){standUp();return;}
  if(n==107){pf=6;pl={-3.0f,-120,13.0f};yaw=0;pitch=.0f;vx=vz=0;snd(1,.5f,0);uiFade("Hayalhanem'in önü");return;}
  if(n==108){pf=3;pl={-4.4f,-60,1.5f};yaw=3.0f;pitch=0;vx=vz=0;uiFade("1. Kat");return;}
  if(n==109){static const char*q[3]={"Risale'den bir bölüm okundu. Biri sordu: \"Bu kadar işin arasında insan niyetini nasıl taze tutar?\"","Okunan yer üzerine bir soru geldi: \"Hizmet büyüdükçe kardeşlik zayıflar mı, nasıl koruruz?\"","Okuma bitince biri sordu: \"Yoruldum diyen kardeşimize ne demeliyiz?\""};sys(ct==1?"Müzakere":"Mektup okuma",q[(day/2)%3]);uiChoice(50,"Önce gençler konuşsun, dinleyelim");uiChoice(51,"Vakıflardan biri bir hatırasını anlatsın");uiChoice(52,"Ben kısaca toparlayayım");uiEnd();return;}
  if(n==110){trayN=14;uiToast("Tepsi sende. Oturanlara yaklaşıp çay ver");snd(1,.4f,0);return;}
  if(n==111){int b=-1;float bd=9;for(int i=sohA;i<sohB;i++)if(ppl[i].on&&!cupOn[i]){V3 d=ppl[i].p-pl;d.y=0;float l=len(d);if(l<bd){bd=l;b=i;}}if(b>=0){int g=0;for(int i=sohA;i<sohB&&trayN>0;i++)if(ppl[i].on&&!cupOn[i]&&len(V3{ppl[i].p.x-ppl[b].p.x,0,ppl[i].p.z-ppl[b].p.z})<1.15f&&g<3){cupOn[i]=true;trayN--;served++;g++;}bump(0,.004f*g);snd(4,.6f,0);if(trayN==0)uiToast(served>=24?"Herkese çay yetişti, Allah razı olsun":"Tepsi bitti, asansörün yanından yenisini al");}return;}
  yaylaAct(n);}
static void yaylaAct(int n){if(n==102){task|=1;uiToast("Ateş yandı, bismillah");uiObj("Semavere geç, çayı koy");snd(1,.6f,0);}
  if(n==103){task|=2;uiToast("Çay demlendi, herkese uzatıldı");uiObj("Örtünün başına geç, derse otur");bump(0,.01f);}
  if(n==104){task|=4;seatT=16;pl={0,-140,1.05f};yaw=0;pitch=-.12f;vx=vz=0;uiObj("Ders okunuyor");uiToast("Ağaçların altında halka kuruldu");}
  if(n==105){uiFade("Dönüş yolu");goHome();}}
static int lifeNear(){auto nr=[&](float x,float z,float r){float a=pl.x-x,b=pl.z-z;return a*a+b*b<r*r;};
  if(pf==7){if(seatT>0)return -1;if(!(task&1)&&nr(1.2f,1.7f,1.8f))return 102;if((task&1)&&!(task&2)&&nr(3.3f,2.6f,1.9f))return 103;if((task&3)==3&&!(task&4)&&nr(0,-.6f,2.6f))return 104;if(nr(5.6f,7.4f,3.4f))return 105;return -1;}
  if(ctOn&&!ctDone&&((ct==1&&pf==2&&nr(10.4f,7.5f,3.0f))||(ct==2&&pf==0&&pl.z>9&&nr(6.4f,13.2f,3.0f))))return 109;
  if(sohOn&&pf==2){if(trayN<=0&&nr(-6.4f,6.0f,1.5f))return 110;if(trayN>0)for(int i=sohA;i<sohB;i++)if(ppl[i].on&&!cupOn[i]&&nr(ppl[i].p.x,ppl[i].p.z,1.25f))return 111;}
  if(pf==0&&phase==100&&tod>=(day%7==0?1080:1200)&&!(sohOn&&!sohDone)&&!(ct&&!ctDone)&&nr(4.3f,2.0f,1.7f))return 106;return -1;}
static const char*nearTxt(int n){if(n==150)return "Kalk";static const char*t[]={"Ateşi yak","Çayı koy","Derse otur","Minibüse bin, dön","Günü bitir","Dışarı çık","Binaya gir","Halkaya otur","Çay tepsisini al","Çay ver"};return t[n-102];}

#ifdef V2
static bool playBusy();static bool evOnQ();
#else
static bool evOnQ(){return false;}
#endif
static void updLife(float dt){
  if(phase!=-1&&phase!=200&&phase!=300&&!trip)tod+=dt*1.5f;else if(phase==210)tod+=dt*.8f;
  static int lm=-1;int m=(int)tod/5;if(m!=lm){lm=m;uiClock(day,m*5);}
  float k=tod<1020?1:tod<1175?1-(tod-1020)/155:0;if(pf==7)k=1;dayK=k;
  if(seatT>0){float o=seatT;seatT-=dt;auto at_=[&](float t){return o>t&&seatT<=t;};if(at_(12))uiToast("Sessizce dinliyorlar. Dereden su sesi geliyor.");if(at_(7))uiToast("Biri takıldığı yeri sordu, beraber konuştunuz.");if(at_(1)){bump(0,.03f);uiToast("Ders bitti, dualar edildi");uiObj("Biraz dolaş, hazır olunca minibüse bin");}}
  static const int vt[]={780,960,1080,1170};static const char*vn_[]={"Öğle vakti: cemaate katıl","İkindi vakti: cemaate katıl","Akşam vakti: cemaate katıl","Yatsı vakti: cemaate katıl"};
  if(vkOn>=0&&(vkT-=dt)<=0){vkOn=-1;uiVakit("");}
  if(vk<4&&tod>=vt[vk]){if(!trip&&phase!=300&&!evOnQ()){vkOn=vk;vkT=40;uiVakit(vn_[vk]);snd(0,.4f,0);}vk++;}
  if(pf==6)for(int i=outA+2;i<outA+5;i++){Person&q=ppl[i];if(q.pose!=WALK&&i!=talking){float z=5.2f-((i-outA)&1)*.8f;bool rt=q.p.x<0;V3 p[]={{rt?14.f-(i-outA)*.9f:-13.f-(i-outA)*.9f,-120,rt?z-2.6f:z}};if(rt)p[0].z=q.p.z=z-2.6f;else p[0].z=q.p.z=z-2.6f;go(q,p,1,STAND,0);}}
  updVis(dt);if(phase!=300){updGroups(dt);updChat(dt);}if(pkLv>=0&&ppl[pkLv].pose!=WALK){pkBack(pkLv);pkLv=-1;}
  if(parkI>=0&&ppl[parkI].pose==SIT){parkT+=dt;if(parkT>75&&talking!=parkI){int i=parkI;fromPark(true);uiTag(ppl[i].name,"Ödevini bitirdi");uiMsg(G_ANA,ppl[i].name,"Abi ödevi bitirdim, otoparktan çıktım. Hakkını helal et, bir daha aksatmam.",0);snd(0,.7f,0);}}
  if(phase==100){
    if(evOn){evW+=dt;if(evW>75){int g=evOn==1?EV[evI].g:evOn==2?G_IKA:G_ANA;if(evOn==4)ctInv=1;uiReplyClear(g);if(evOn!=6){uiMsg(g,ppl[0].name,"Abi cevap gelmeyince biz idare ettik.",0);bump(1,-.02f);}evDone();}}
    else if(
#ifdef V2
      !playBusy()&&
#endif
      tod<1230&&!(sohOn&&!sohDone&&pf==2)&&(evT-=dt)<=0)launch();
    if(day%7==6&&!sohOn&&!sohDone&&tod>=1200){sohOn=true;shT=0;crowd(true);snd(0,.8f,0);uiMsg(G_ANA,ppl[recep].name,"Salon doldu abi, sohbet başlıyor. Çay tepsisi asansörün yanında hazır.",0);uiObj("Sohbet başladı: 4. kata gel, istersen tepsiyi alıp çay dağıt");}
    if(sohOn&&!sohDone){if(pf==2&&(shT+=dt)>45){sohDone=true;float g=6000+lvl*1500;subs+=g;bump(0,.05f);bump(3,.04f);money(9);uiToast("Sohbet çok bereketli geçti");uiMsg(G_SM,ppl[smLead].name,"Canlı yayın çok izlendi abi, abone sayısı fırladı!",0);uiObj("Sohbet bitti. Masana dönüp günü bitirebilirsin");}else if(tod>1360){sohDone=true;bump(3,-.02f);uiObj("Sohbete yetişemedin. Masana dönüp günü bitirebilirsin");}}
    if(ct&&!ctAsk&&tod>=1020&&!evOn){ctAsk=true;evOn=4;evW=0;uiMsg(G_ANA,ppl[leader].name,ct==1?"Abi akşam 21.00'de müzakere var. Vakıflar tamam, özel davetli olarak kimleri çağıralım?":"Abi akşam 21.00'de İletişim salonunda mektup okuma var. Dar daire olacak, kimler gelsin?",0);uiReply(G_ANA,0,"Gelecek vaad eden iki kişiyi çağırın.");uiReply(G_ANA,1,"Uzun zamandır destek olan esnaf abileri çağırın.");uiReply(G_ANA,2,"Geçen günkü Lütfü'yü de alın, renk olsun.");snd(0,.7f,0);uiObj("Ana Grup: davetlileri belirle");}
    if(ct&&!ctOn&&!ctDone&&tod>=1260){ctOn=true;if(ct==1)crowd(true,13);else circle2(true);snd(0,.8f,0);uiObj(ct==1?"Müzakere başladı: 4. kata gel ve halkaya otur":"Mektup okuma başladı: 5. kat, İletişim salonuna geç");uiToast(ct==1?"Saat 21.00, müzakere vakti":"Saat 21.00, mektup okuma vakti");}
    if(ctOn&&!ctDone&&tod>1385){ctDone=true;bump(0,-.02f);uiObj("Bu akşamki halkaya yetişemedin. Günü bitirebilirsin");}
    if(tod>=1200&&tod-dt*1.5f<1200&&!sohOn&&!ct)uiObj("Akşam oldu. Masana geçip günü bitirebilirsin");
    if(tod>=1400&&talking==-1&&eleT<=0&&!(ctOn&&!ctDone))endDay();}
  if(phase>=0&&phase<100&&tod>1100)tod=1100;double o=subs;float pd=(2500+1200*lvl)*(.5f+(st[0]+st[1]+st[3])*.45f)*(st[1]<.3f?.5f:1);if(phase!=300&&phase!=-1)subs+=pd*dt/600;if((int)(o/10)!=(int)(subs/10))uiStat(0,subs);
  if(subs>=1e7f&&!won){won=true;uiFinish("10 milyon abone","Elhamdülillah. On milyon kişiye ulaştık. 2013'te Mersin'de küçük bir medreseyle başlayan bu yolda sıra kampüste: şimdikinin tam 15 katı. Kampüsün temeli için hazırlıklar sürüyor. Oyun burada bitiyor, hizmet bitmiyor.","Hizmete devam");uiSave();}}
static void chat(int i);static bool visTalk(int i);
static bool lifeTalk(int i){Person&q=ppl[i];if(visTalk(i))return true;if((i==leader&&phase==4)||(i==lonely&&!comforted&&day==1))return false;chat(i);return true;
  if(i==parkI){uiSay(q.name,"Abi son beş sayfa kaldı. Bitirmeden çıkmıyorum, söz.");uiChoice(30,"Kolay gelsin, bitirince yukarı bekliyorum");uiChoice(31,"Hadi bu seferlik çık, gerisini yukarıda yap");uiEnd();return true;}
  if(i<10||(i<16&&q.fl<2))return false;const char*t="Hoş geldin abi.";
  if(q.fl==2){static const char*s[]={"Abi sessiz mod: üç video aynı anda dışa aktarılıyor.","Gündemden bir konu buldum abi, gruba atıyorum.","Asosyal diyorlar ama burada muhabbet bitmez abi."};t=i>=audA?"(Fısıldayarak) Çok güzel anlatıyor abi, gel otur.":s[i%3];}
  if(q.fl==3)t=i==13?"Akşama kuru fasulye, pilav, turşu abi. Tadına bakar mısın?":i==14?"Çorba birazdan hazır abi. Tuzunu sen söyle.":"Yeni geldim abi, ayakkabıyı koyup yukarı çıkıyorum.";
  if(q.fl==4)t=i%2?"Yatakları topladık abi, bir çarşaf eksik.":"Gece dersten sonra biraz geç yattık abi, şimdi kalktım.";
  if(q.fl==5)t="Buradan şehir çok güzel görünüyor abi. Gel iki dakika otur.";
  if(q.fl==6)t="Selamün aleyküm abi, üniversiteden geliyoruz, yukarıda çay var mı.";
  if(i>=mekA&&i<mekB)t="Gel abi, yer açalım. Mektup yeni başladı.";if(q.fl==7){static const char*s[]={"Abi hava ilaç gibi, iyi ki çıktık.","Mangalı ben hallederim abi, sen otur.","Çayın yanına peynir de getirdik abi.","Keşke her pazar gelsek abi."};t=s[i%4];}
  uiSay(q.name,t);uiChoice(32,"Allah razı olsun");uiEnd();return true;}
#include "talk.h"
#include "life2.h"
#include "chat.h"
static void populate(){
  ppl[10].fl=2;ppl[10].p={23.37f,-40,3.25f};ppl[10].yaw=1.5708f;add(2,23.37f,1.5f,1.5708f,TYPE,.50f);add(2,23.37f,5.0f,1.5708f,TYPE,.50f);
  add(3,3.0f,3.62f,0,STAND);add(3,5.75f,3.6f,1.9f,STAND);add(3,-3.6f,2.9f,-1.5708f,SIT,.45f);ppl[13].shirt=ppl[14].shirt={.035f,.037f,.042f};ppl[13].cap=ppl[14].cap=1;ppl[13].vest=ppl[14].vest=0;
  add(4,-5.82f,2.0f,1.5708f,SIT,.52f);add(4,5.0f,3.2f,-.6f,STAND);
  add(5,2.6f,1.93f,3.14159f,SIT,.43f);add(5,4.1f,4.92f,0,SIT,.43f);add(5,-3.88f,2.6f,1.5708f,SIT,.45f);
  yayA=nP;for(int i=0;i<6;i++){static const float P[6][3]={{-1.5f,-.35f,.9f},{-1.55f,-1.4f,1.4f},{-.75f,-2.3f,2.7f},{.5f,-2.35f,-2.9f},{1.5f,-1.6f,-1.7f},{1.45f,-.5f,-1.0f}};add(7,P[i][0],P[i][1],P[i][2],FLOOR);}add(7,1.2f,4.86f,0,STAND);yayB=nP;
  ilA=nP;add(0,16.4f,11.72f,0,TYPE,.50f);add(0,18.15f,11.72f,0,TYPE,.50f);add(0,16.4f,13.88f,3.14159f,TYPE,.50f);add(0,19.9f,13.88f,3.14159f,TYPE,.50f);
  kaA=nP;add(1,12.24f,2.6f,1.5708f,SIT,.45f);add(1,13.56f,2.6f,-1.5708f,SIT,.45f);add(1,12.9f,1.94f,3.14159f,SIT,.45f);
  add(1,9.0f,1.62f,3.14159f,SIT,.43f);add(1,10.1f,4.38f,0,SIT,.43f);add(1,16.0f,1.62f,3.14159f,SIT,.43f);add(1,17.2f,4.38f,0,SIT,.43f);add(1,16.6f,4.38f,0,SIT,.43f);add(1,20.26f,6.6f,-1.5708f,SIT,.45f);
  clA=nP;add(1,6.2f,12.4f,-1.5708f,SIT,.50f);for(int r=0;r<4;r++)for(int i=0;i<4;i++)if((r*4+i)%5!=3)add(1,2.9f-r*1.45f,10.3f+i*1.4f,1.5708f,SIT,.45f);
  for(int k=0;k<7;k++){static const float D[7][3]={{9.1f,1.9f,3.14159f},{10.0f,1.9f,3.14159f},{10.0f,3.5f,0},{16.7f,3.5f,0},{17.6f,3.5f,0},{11.8f,5.4f,3.14159f},{11.8f,7.0f,0}};add(3,D[k][0],D[k][1],D[k][2],SIT,.45f);}
  add(0,9.1f,1.95f,3.14159f,SIT,.50f);add(0,10.1f,1.95f,3.14159f,SIT,.50f);add(0,10.1f,3.85f,0,SIT,.50f);add(0,15.78f,2.8f,-1.5708f,TYPE,.50f);
  add(4,8.18f,4.2f,1.5708f,SIT,.52f);add(4,17.5f,2.6f,.4f,STAND);add(5,11.5f,7.3f,0,STAND);add(5,11.5f,4.0f,3.14159f,STAND);add(5,16.4f,2.33f,3.14159f,SIT,.43f);
  audA=nP;{int i=add(2,15.13f,7.5f,-1.5708f,TYPE,.50f);ppl[i].p.y=-39.70f;ppl[i].vest=0;ppl[i].cap=0;ppl[i].shirt={.03f,.032f,.038f};ppl[i].beard=.95f;}
  sohA=nP;for(int r=0;r<6;r++)for(int i=0;i<10;i++){float x=11.2f-r*1.05f+.16f*hash2(i,r+70),z=1.9f+i*1.18f+(r&1)*.36f+.2f*hash2(r,i+80);if((r*10+i)%8==5||(Abs(x-11)<.6f&&z<2.4f)||(Abs(x-4)<.6f&&z>12.4f)||(r==0&&(i==3||i==6)))continue;add(2,x,z,1.5708f+(hash2(i,r)-.5f)*.35f-(z-7.5f)*.05f,FLOOR);}sohB=audB=nP;
  mekA=nP;for(int i=0;i<4;i++)add(0,3.9f+i*1.7f,16.35f,0,SIT,.43f);for(int r=0;r<3;r++)for(int i=0;i<5;i++)if(r*5+i!=11)add(0,3.9f+i*1.15f+(r&1)*.4f,14.3f-r*.9f,3.14159f+(hash2(i,r+90)-.5f)*.5f,FLOOR);mekB=nP;circle2(false);
  outA=nP;add(6,-4.6f,4.6f,1.4f,STAND);add(6,-3.7f,4.8f,-1.4f,STAND);for(int i=0;i<3;i++)add(6,-12.f-i*.9f,5.2f-(i&1)*.8f,1.57f,STAND);add(6,5.4f,41.0f,-.6f,STAND);add(6,6.3f,40.4f,-1.6f,STAND);for(int i=outA;i<nP;i++){ppl[i].vest=(i-outA)%2?0:2;ppl[i].cap|=1;}
  nmA=nP;add(2,2.6f,12.7f,3.14159f,NAMAZ);for(int r=0;r<2;r++)for(int i=0;i<8;i++)add(2,-.1f+i*.76f,11.35f-r*1.25f,3.14159f,NAMAZ);nmB=nP;for(int i=nmA;i<nmB;i++)ppl[i].on=false;crowd(false);
  int tl[6]={6,8,ilA,13,kaA,10};for(int i=0;i<6;i++){TL_[i]=tl[i];uiTeam(i,TN[i],ppl[tl[i]].name);}int gm[10][5]={{0,6,8,ilA,13},{6,0,1,7,-1},{8,9,10,11,12},{ilA,ilA+1,ilA+2,ilA+3,-1},{13,14,15,16,17},{kaA,kaA+1,kaA+2,18,19},{12,8,9,0,14},{11,10,9,8,-1},{9,12,11,10,8},{1,kaA+1,18,7,16}};for(int g=0;g<6;g++){for(int i=0;i<5;i++){GM[g][i]=gm[g][i];uiAsk(g,0,i,ASKQ[g][i]);uiAsk(g,1,i,gm[g][i]<0?"":ppl[gm[g][i]].name);}}for(int i=0;i<4;i++){uiAsk(-1,2,i,CRT[i]);uiAsk(-1,3,i,PT[i]);}}
static void chatYield(){if(scP>=0){uiReplyClear(scP);scP=-1;}}
static void critReset(){crit=0;silent=-1;nPe=0;}
static void emoAns(int g,int c){uiMsg(g,"Ofis 1",EMO[emo[c]],1);later(2.2f,g,sndr(0),EMA[pick(14,5)],0);}
