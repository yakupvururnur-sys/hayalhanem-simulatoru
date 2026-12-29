# dokuma halı ve ekran görüntüleri
import numpy as np,os,sys
from PIL import Image,ImageDraw,ImageFont,ImageFilter
P=os.environ['PH'];os.makedirs(P+'/scr',exist_ok=True);r=np.random.default_rng(3)
def halı(n=1024,rows=52,loops=96):
    y,x=np.mgrid[0:n,0:n]/n;row=y*rows;ri=np.floor(row).astype(int)%rows;fr=row%1-.5
    ph=r.random(rows)[ri];lx=(x*loops+ph)%loops;li=np.floor(lx).astype(int)%loops;fl=lx%1-.5
    rnd=r.random((rows,loops))[ri,li];h=np.sqrt(np.clip(1-(fr/.5)**2,0,1))*(.62+.38*np.sqrt(np.clip(1-(fl/.56)**2,0,1)))*(.72+.28*rnd)
    f=r.normal(size=(n,n));F=np.fft.fft2(f);k=np.fft.fftfreq(n)*n;K=np.hypot(*np.meshgrid(k,k));fib=np.real(np.fft.ifft2(F*np.exp(-((K-190)/90)**2)));fib/=fib.std();h=h+.05*fib
    lo=np.real(np.fft.ifft2(F*np.exp(-(K/7)**2)));lo/=lo.std();rt=r.random(rows)[ri]
    d=np.clip((.42+.62*h)*(1+.10*lo*.5)*(.86+.28*rnd)*(.88+.24*rt),0,1.4)/1.4*1.0
    c=np.stack([d]*3,-1)*(1+.05*(r.random((rows,loops,3))[ri,li]-.5)*2);Image.fromarray((np.clip(c,0,1)**(1/2.2)*255).astype('u1')).save(P+'/t/carpet_d.png')
    s=5.5;gx=(np.roll(h,-1,1)-np.roll(h,1,1))*s;gy=(np.roll(h,-1,0)-np.roll(h,1,0))*s;nn=np.stack([-gx,gy,np.ones_like(h)],-1);nn/=np.linalg.norm(nn,axis=-1,keepdims=True);Image.fromarray(((nn*.5+.5)*255).astype('u1')).save(P+'/t/carpet_n.png')
halı()
def notr(k,o,ort,kon):# duvar dokusunu nötr renge ve hedef parlaklığa çek
    a=(np.asarray(Image.open(f'{P}/t/{k}_d.jpg').convert('RGB'),'f4')/255)**2.2;m=a.mean((0,1));l=(a/m).mean(2,keepdims=True);c=(a/m)*.35+l*.65
    Image.fromarray((np.clip((1+(c-1)*kon)*np.array(ort),0,1)**(1/2.2)*255).astype('u1')).save(f'{P}/t/{o}_d.png')
notr('painted_plaster_wall','duvar',(.60,.595,.58),.55);notr('concrete_wall_008','beton',(.40,.405,.41),.85)
F=lambda s,b=1:ImageFont.truetype(next(p for p in(f'/usr/share/fonts/truetype/dejavu/DejaVuSans{"-Bold" if b else ""}.ttf',)if os.path.exists(p)),s)
def shot(i,w,h):
    p=f'{P}/scr/src{i}.png'
    if os.path.exists(p):im=Image.open(p).convert('RGB');k=max(w/im.width,h/im.height);im=im.resize((int(im.width*k)+1,int(im.height*k)+1),3);return im.crop((0,0,w,h))
    y,x=np.mgrid[0:h,0:w];a=np.stack([90+90*x/w+20*i,70+60*y/h,60+50*(1-x/w)],-1);return Image.fromarray(np.clip(a,0,255).astype('u1'))
def rr(d,b,c,r=8):d.rounded_rectangle(b,r,fill=c)
def edit(grade):
    im=Image.new('RGB',(1536,880),'#141518');d=ImageDraw.Draw(im);d.rectangle((0,0,1536,34),fill='#1f2126')
    for i,t in enumerate(['Dosya','Düzen','Klip','Sıra','Renk','Görünüm']):d.text((20+i*92,8),t,font=F(15,0),fill='#a9afb8')
    rr(d,(10,44,470,500),'#1b1d21')
    for i in range(12):x,y=22+i%3*150,60+i//3*108;im.paste(shot(i%5,138,78),(x,y));d.text((x,y+82),f'Klip {i+1:02d}',font=F(12,0),fill='#9aa0a8')
    rr(d,(480,44,1200,500),'#0d0e10');im.paste(shot(0,700,394),(490,56));d.text((790,464),'00:04:17:09',font=F(20),fill='#f7b21a');rr(d,(1210,44,1526,500),'#1b1d21')
    if grade:
        for k,c in enumerate(['#d2503a','#58b368','#4a86d8']):
            cx=1268+k*100;d.ellipse((cx-44,70,cx+44,158),outline=c,width=6);d.ellipse((cx-30,84,cx+30,144),outline='#3a3e46',width=2);d.ellipse((cx+6-5,108-5,cx+6+5,108+5),fill='#eee')
        q=[(1226+i*3,460-int(110*np.exp(-((i-45)/22)**2)+60*np.exp(-((i-70)/9)**2))) for i in range(96)];d.polygon([(1226,462)]+q+[(1511,462)],fill='#59616d')
    for i in range(6 if not grade else 3):y=(70 if not grade else 190)+i*(34 if grade else 46);d.text((1226,y),['Parlaklık','Kontrast','Doygunluk','Sıcaklık','Netlik','Ses'][i],font=F(13,0),fill='#a9afb8');rr(d,(1330,y+6,1510,y+11),'#33373e',2);d.ellipse((1330+[90,120,70,130,60,100][i]-6,y+2,1330+[90,120,70,130,60,100][i]+6,y+14),fill='#cfd4da')
    rr(d,(10,510,1526,870),'#18191d')
    for t in range(7):
        y=548+t*45;d.rectangle((96,y,1520,y+40),fill='#1f2125');d.text((24,y+12),['V3','V2','V1','S1','S2','S3','S4'][t],font=F(14),fill='#8d949d');x=100
        while x<1480:
            w=int(r.integers(50,230));g=int(r.integers(0,60)) if t in(0,1,5,6) else 2
            if t<3:
                c=['#7a4fd0','#c23b62','#2f6fb8'][t];rr(d,(x,y+2,min(x+w,1518),y+38),c,4)
                if t==2 and w>70:im.paste(shot(int(r.integers(0,5)),54,30),(x+4,y+5))
            else:
                rr(d,(x,y+2,min(x+w,1518),y+38),'#1e6d5a' if t<5 else '#5b6d1e',4)
                for k in range(x+3,min(x+w,1518)-2,3):a=int(abs(r.normal())*8);d.line((k,y+20-a,k,y+20+a),fill='#7fdcc0' if t<5 else '#c8dc7f')
            x+=w+g+2
    d.line((742,520,742,868),fill='#f7b21a',width=3);im.save(f'{P}/scr/{"grade" if grade else "edit"}.jpg',quality=93)
edit(0);edit(1)
def tube():
    im=Image.new('RGB',(1720,760),'#101215');d=ImageDraw.Draw(im);d.rectangle((0,0,1720,60),fill='#181b20');d.text((28,14),'HAYAL',font=F(26),fill='#fff');d.text((132,14),'HANEM',font=F(26),fill='#f7b21a');rr(d,(560,12,1160,48),'#262a31',18)
    for i,t in enumerate(['Panel','İçerik','Analiz','Yorumlar','Altyazı','Ayarlar']):
        if i==0:rr(d,(10,78,210,120),'#2a2f37')
        d.ellipse((24,90+i*50,42,108+i*50),fill='#f7b21a' if i==0 else '#555c66');d.text((56,88+i*50),t,font=F(17,0),fill='#dfe3e8')
    d.text((240,80),'Kanal paneli',font=F(28),fill='#fff')
    for i in range(6):x,y=240+i%3*330,130+i//3*300;im.paste(shot(i%5,310,176),(x,y));d.text((x,y+186),['Cumartesi sohbeti','Gençlik dersi','Kısa: Bir soru','Yayla günlüğü','Çayhanem','Mektup okuma'][i],font=F(18),fill='#fff');d.text((x,y+212),f'{r.integers(40,900)} B görüntüleme',font=F(14,0),fill='#98a0aa')
    rr(d,(1240,130,1690,420),'#1a1d22',12);d.text((1262,146),'Abone',font=F(17,0),fill='#98a0aa');d.text((1262,170),'5,5 milyon',font=F(34),fill='#fff');q=[(1262+i*20,392-int(i*7+r.random()*22)) for i in range(21)];d.line(q,fill='#f7b21a',width=5)
    for i in range(5):y=446+i*56;d.ellipse((1250,y,1290,y+40),fill=['#d0642a','#2f6fd0','#7a4fd0','#1488a6','#8a6a2a'][i]);rr(d,(1306,y+4,1306+int(r.integers(180,360)),y+16),'#4b525c',5);rr(d,(1306,y+24,1306+int(r.integers(120,300)),y+34),'#30353d',5)
    im.save(P+'/scr/tube.jpg',quality=93)
tube();c=Image.open(sys.argv[1]+'/web/campus.jpg').convert('RGB');c.resize((1024,int(1024*c.height/c.width))).crop((0,0,1024,578)).save(P+'/scr/campus.jpg',quality=92);shot(1,1280,720).save(P+'/scr/tv.jpg',quality=92)
im=Image.new('RGB',(1300,797),'#f3f4f5');d=ImageDraw.Draw(im);d.text((40,30),'Haftalık plan',font=F(46),fill='#1d3b6b')
for i,(a,b) in enumerate([('Pzt','Müzakere, 21.00'),('Sal','Çekim'),('Çar','Kurgu, 21.00 mektup okuma'),('Per','Kısa videolar'),('Cum','Yayın, 21.00 müzakere'),('Cmt','Büyük sohbet, 20.00'),('Paz','Yayla, vakıflarla')]):y=120+i*88;d.text((46,y),a,font=F(32),fill='#a8322a' if i>4 else '#1d3b6b');d.text((160,y),b,font=F(30,0),fill='#222');d.line((40,y+58,760,y+58),fill='#9aa',width=2)
d.line([(850,650),(930,560),(1010,585),(1090,430),(1220,240)],fill='#1d3b6b',width=8);d.text((880,150),'Hedef 10 M',font=F(48),fill='#a8322a');im.save(P+'/scr/board.jpg',quality=93)
