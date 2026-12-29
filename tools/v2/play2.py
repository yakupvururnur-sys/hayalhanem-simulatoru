# ikinci paket: 20 etkinliğin modelleri (oda ışığından bağımsız, hepsi hareketli/dinamik)
from play import *
D=lambda n:dyn(n,spawn=False)
def m2():
    mat('cam_',col=(.75,.85,.88),rough=.05,glass=1) if 0 else None
    mat('cim',**dict(d=PH+'/t/cim.png',nor=None,r=None),rough=.95,tile=1.2);mat('kurk',**{**tx('knitted_fleece'),'d':PH+'/t/kurk.png'},col=(1,1,1),tile=.16);mat('yun',**{**tx('knitted_fleece'),'d':PH+'/t/yun.png'},col=(1,1,1),tile=.30);mat('oluk',**dict(d=PH+'/t/corrugated_iron_02_d.jpg',nor=PH+'/t/corrugated_iron_02_n.jpg',r=PH+'/t/corrugated_iron_02_r.jpg'),tile=1.6);mat('ekmek',col=(.62,.36,.13),rough=.65);mat('et',col=(.50,.09,.06),rough=.45);mat('kor',col=(1,.22,.03),emit=4.);mat('su',col=(.55,.72,.80),rough=.05,glass=1);mat('isikli',col=(1,1,1),emit=1.6)
def seatv(x,z,w=.46,t=(.10,.13,.20)):
    with at(x,.34,z):cushion(w,.13,.46,'fabric',r=.045,puff=(0,.012,0),wr=.002,cut=8,tint=t,lm=0)
    with at(x,.46,z+.24,0,rx=.18):cushion(w-.02,.66,.11,'fabric',r=.045,puff=(0,0,.012),wr=.002,cut=8,tint=t,lm=0)
def minibus():
    W=1.98;L=5.5;b=lambda *a,**k:box(*a,**{'lm':0,**k})
    for s in(-1,1):
        x=s*W/2
        for z0,z1 in((-2.62,-2.12),(-1.36,1.36),(2.12,2.72)):b(min(x,x-s*.05),max(x,x-s*.05),.36,1.12,z0,z1,'boya',bev=.02)
        b(min(x,x-s*.05),max(x,x-s*.05),.80,1.12,-2.7,2.74,'boya',bev=.02);b(min(x,x-s*.05),max(x,x-s*.05),1.78,2.02,-1.75,2.74,'boya',bev=.02);b(min(x,x-s*.012)-.002,max(x,x-s*.012)+.002,1.02,1.055,-2.6,2.7,'chrome',bev=0)
        for z in(-1.78,-.72,.42,1.55,2.70):tube([(x-s*.03,1.10,z-(.0 if z>-1.7 else .55)),(x-s*.03,1.80,z)],.035,'boya',seg=8,curve=False)
        zz=[-1.74,-.72,.42,1.55,2.68]
        for a,c in zip(zz,zz[1:]):quad([(x-s*.02,1.12,a),(x-s*.02,1.12,c),(x-s*.02,1.79,c),(x-s*.02,1.79,a)],'glassy')
        quad([(x-s*.02,1.12,-2.28),(x-s*.02,1.12,-1.78),(x-s*.02,1.79,-1.78),(x-s*.02,1.75,-1.80)],'glassy')
        for z in(-1.74,1.74):tube([(s*(W/2+.002),.36+.40*math.sin(t),z+.40*math.cos(t)) for t in np.linspace(0,PI,12)],.022,'matte',tint=(.03,.03,.03),n=2)
        with at(s*.72,.72,-2.70,s*.2):cushion(.36,.20,.10,'gloss',r=.05,puff=(0,0,.01),wr=0,cut=6,tint=(.6,.62,.64),lm=0);cbox(0,.09,-.055,.24,.03,.01,'far',bev=0)
        with at(s*.88,.85,2.74):cushion(.13,.42,.05,'stop',r=.02,puff=(0,0,.005),wr=0,cut=5,lm=0)
        cushion(.09,.28,.18,'matte',s*1.10,1.28,-2.05,r=.035,puff=(0,0,0),wr=0,cut=5,tint=(.03,.03,.03),lm=0);tube([(s*.96,1.30,-2.0),(s*1.08,1.36,-2.05)],.015,'matte',tint=(.03,.03,.03))
    b(-.97,.97,2.0,2.10,-1.72,2.76,'boya',bev=.045);b(-.95,.95,1.99,2.0,-1.7,2.72,'fabric',bev=0,tint=(.8,.8,.78));b(-.97,.97,.36,1.10,2.70,2.76,'boya',bev=.02);b(-.97,.97,1.80,2.02,2.70,2.76,'boya',bev=.02);quad([(-.93,1.10,2.73),(.93,1.10,2.73),(.93,1.80,2.73),(-.93,1.80,2.73)],'glassy')
    cushion(1.94,.50,.66,'boya',0,.62,-2.42,r=.16,puff=(0,.02,.02),wr=0,cut=10,lm=0);b(-.95,.95,.36,.66,-2.74,-2.60,'matte',bev=.03,tint=(.035,.035,.037));b(-.45,.45,.78,.92,-2.775,-2.74,'black',bev=.01,tint=(.012,.012,.013));quad([(-.93,1.10,-2.36),(.93,1.10,-2.36),(.90,1.84,-1.76),(-.90,1.84,-1.76)],'glassy');tube([(-.95,1.84,-1.74),(.95,1.84,-1.74)],.05,'boya',curve=False)
    b(-.95,.95,.30,.36,-2.55,2.72,'matte',bev=0,tint=(.05,.05,.055));cushion(1.86,.26,.42,'matte',0,.93,-2.22,r=.07,puff=(0,.01,0),wr=0,cut=10,tint=(.045,.046,.05),lm=0);quad([(-.66,1.17,-2.02),(-.34,1.17,-2.02),(-.34,1.29,-2.08),(-.66,1.29,-2.08)],'gosterge',uv=((0,.5),(1,.5),(1,1),(0,1)))
    seatv(-.50,-1.42,.50);seatv(.50,-1.42,.50)
    for z in(-.45,.45,1.35,2.2):
        for x in(-.66,-.18,.62):seatv(x,z,.44,(.22,.05,.05) if 0 else (.10,.13,.20))
    for z,s in((-2.79,1),(2.775,-1)):
        with at(0,.46 if s>0 else .62,z,0 if s>0 else PI):cbox(0,0,0,.52,.115,.012,'gloss',bev=.003,tint=(.85,.85,.84));text('33 HYL 020',.072,'matte',0,.032,-.0068,PI,dep=.001)
    text('HAYALHANEM',.20,'krema',-1.0,.62,.0,-PI/2,dep=.004);text('HAYALHANEM',.20,'krema',1.0,.62,.0,PI/2,dep=.004)
def bus():
    b=lambda *a,**k:box(*a,**{'lm':0,**k});b(-1.25,1.25,.40,1.35,-5.2,5.2,'boya',bev=.10,seg=3);b(-1.25,1.25,2.75,3.25,-5.15,5.2,'boya',bev=.14,seg=3);b(-1.21,1.21,1.33,2.78,-5.12,5.15,'camkoyu',bev=.08,seg=3)
    for z in(-3.4,-1.7,0,1.7,3.4):
        for s in(-1,1):b(s*1.22-.015,s*1.22+.015,1.33,2.8,z-.05,z+.05,'black',bev=0,tint=BK)
    for s in(-1,1):
        b(s*.86-.22,s*.86+.22,.66,.86,-5.23,-5.18,'far',bev=.02);b(s*1.0-.12,s*1.0+.12,.9,1.25,5.18,5.23,'stop',bev=.01)
        for z in(-3.2,3.1):tube([(s*1.256,.48+.56*math.sin(t),z+.56*math.cos(t)) for t in np.linspace(0,PI,12)],.03,'matte',tint=(.03,.03,.03),n=2);lathe([(0,-.14),(.30,-.15),(.47,-.12),(.50,-.06),(.50,.10),(0,.10)],'lastik',s*1.13,.50,z,axis='x');lathe([(0,.0),(.24,0),(.28,.03),(.28,-.02)],'chrome',s*1.13+s*.145,.50,z,axis='x')
    b(1.225,1.262,.55,2.70,-4.75,-3.95,'camkoyu',bev=.01);text('YAYLA TURİZM',.42,'krema',1.258,.72,.6,PI/2,dep=.01);text('YAYLA TURİZM',.42,'krema',-1.258,.72,.6,-PI/2,dep=.01);text('KONYA - MERSİN',.24,'isikli',0,2.86,-5.17,PI,dep=.01)
def motor():
    for z in(-.68,.62):
        lathe([(.235,-.05),(.29,-.06),(.315,-.03),(.315,.03),(.29,.06),(.235,.05)],'lastik',0,.315,z,axis='x',seg=40);lathe([(.24,-.03),(.225,-.035),(.225,.035),(.24,.03)],'chrome',0,.315,z,axis='x',seg=40);lathe([(0,-.05),(.05,-.05),(.05,.05),(0,.05)],'steel',0,.315,z,axis='x')
        for i in range(8):a=i*PI/4;tube([(0,.315+.04*math.sin(a),z+.04*math.cos(a)),(0,.315+.23*math.sin(a),z+.23*math.cos(a))],.008,'steel',curve=False,seg=5)
    for s in(-1,1):tube([(s*.075,.315,-.68),(s*.075,.62,-.56),(s*.07,.95,-.44)],.022,'chrome');tube([(s*.09,.315,.62),(s*.10,.36,.20),(s*.09,.40,-.10)],.020,'black',tint=(.05,.05,.055));tube([(s*.10,.34,.55),(s*.13,.66,.36)],.018,'chrome');tube([(s*.05,1.0,-.42),(s*.20,1.04,-.40),(s*.34,1.02,-.26)],.013,'chrome');tube([(s*.25,1.03,-.33),(s*.36,1.015,-.24)],.019,'matte',tint=(.02,.02,.02));tube([(s*.18,1.05,-.42),(s*.26,1.20,-.44)],.007,'black',tint=BK);cushion(.12,.075,.02,'chrome',s*.28,1.20,-.45,r=.01,puff=(0,0,.004),wr=0,cut=4,lm=0)
    cushion(.27,.24,.52,'boya',0,.66,-.16,r=.10,puff=(0,.03,0),wr=0,cut=10,lm=0);cushion(.27,.10,.62,'leather',0,.76,.34,r=.045,puff=(0,.012,0),wr=.002,cut=10,tint=(.12,.12,.13),lm=0);cushion(.26,.30,.36,'steel',0,.30,-.05,r=.05,puff=(0,0,0),wr=0,cut=6,tint=(.4,.4,.42),lm=0)
    cushion(.24,.24,.16,'boya',0,.82,-.56,r=.08,puff=(0,0,.02),wr=0,cut=8,lm=0);lathe([(0,0),(.085,0),(.075,-.03),(0,-.035)],'far',0,.94,-.64,axis='z');cushion(.16,.03,.40,'boya',0,.64,-.70,r=.014,puff=(0,0,0),wr=0,cut=6,lm=0);cbox(0,.98,-.49,.16,.03,.10,'gosterge',bev=.005)
    cushion(.46,.40,.42,'boya',0,.90,.78,r=.05,puff=(0,.01,.01),wr=0,cut=8,lm=0);cbox(0,1.16,1.0,.30,.05,.006,'krema',bev=0);cbox(0,.60,1.0,.18,.11,.01,'gloss',bev=.002,tint=(.85,.85,.84))
def terminal():
    b=lambda *a,**k:box(*a,**{'lm':0,**k});b(-13,13,0,4.6,4,12,'plaster',bev=0,tint=(.68,.66,.62));b(-13.4,13.4,4.6,5.2,-3.2,12.4,'plaster',bev=.03,tint=(.10,.16,.24));b(-13.2,13.2,-.05,.12,-2.8,4,'concrete',bev=0,tint=(1.2,1.2,1.2))
    for x in(-12,-6,0,6,12):b(x-.14,x+.14,.1,4.6,-2.4,-2.12,'black',bev=.02,tint=(.12,.13,.15))
    for x in(-9,-3,3,9):b(x-2.2,x+2.2,.3,3.2,3.94,4.0,'camkoyu',bev=0);b(x-.04,x+.04,.3,3.2,3.90,4.0,'black',bev=0,tint=BK);b(x-1.3,x+1.3,3.55,4.05,-2.6,-2.45,'black',bev=.01,tint=(.02,.03,.05));text('PERON '+str(int((x+9)/6)+1),.26,'yazi',x,3.70,-2.62,PI)
    text('OTOGAR',1.1,'krema',0,5.35,-2.9,PI,dep=.12)
    for x in(-6,0,6):
        for k in(-1,1):b(x-1,x+1,.50,.55,1.2+k*.2,1.55+k*.2,'wood',bev=.01,grain=0)
        for k in(-.8,.8):b(x+k-.04,x+k+.04,.1,.5,1.0,1.8,'black',bev=.005,tint=BK)
def station():
    b=lambda *a,**k:box(*a,**{'lm':0,**k});b(-6.5,6.5,4.6,5.3,-3.6,3.6,'gloss',bev=.03,tint=(.8,.8,.78));b(-6.55,6.55,4.75,5.15,-3.65,3.65,'black',bev=.01,tint=(.60,.30,.02))
    for x in(-3.6,3.6):
        b(x-.18,x+.18,0,4.6,-.18,.18,'gloss',bev=.02,tint=(.75,.75,.73));b(x-1.1,x+1.1,0,.16,-.6,.6,'concrete',bev=.02)
        for q in(-.62,.62):b(x+q-.28,x+q+.28,.16,1.75,-.22,.22,'gloss',bev=.03,tint=(.80,.80,.78));b(x+q-.23,x+q+.23,1.15,1.60,-.235,-.22,'black',bev=0,tint=(.02,.03,.04));b(x+q-.18,x+q+.18,1.36,1.52,-.24,-.23,'isikli',bev=0,tint=(.55,.75,.35));b(x+q-.285,x+q+.285,.3,.9,-.23,.23,'black',bev=0,tint=(.60,.30,.02));tube([(x+q+.29,1.3,0),(x+q+.42,.8,-.05),(x+q+.36,.45,0),(x+q+.31,1.0,.1)],.018,'lastik')
    b(-4,4,0,3.4,6.5,11,'plaster',bev=0,tint=(.7,.69,.66));b(-3.4,3.4,.3,2.6,6.44,6.5,'camkoyu',bev=0);b(-4.2,4.2,3.4,3.9,6.2,11.2,'black',bev=.02,tint=(.60,.30,.02));text('BENZİN',.55,'krema',0,4.78,-3.68,PI,dep=.06);text('MARKET',.32,'krema',0,3.52,6.16,PI,dep=.03);b(6.8,7.0,0,5.6,-3.2,-3.0,'black',bev=0,tint=BK);b(6.0,7.8,3.6,5.6,-3.25,-2.95,'isikli',bev=.02,tint=(.45,.22,.02));text('48,60',.42,'krema',6.9,4.5,-3.3,PI,dep=.02)
def scat(ks,x0,x1,z0,z1,y,n,sc=1,seed=0,lay=2,tint=W3):
    r=random.Random(seed)
    for l in range(lay):
        for i in range(n):asset(ks if isinstance(ks,str) else ks[i%len(ks)],x=r.uniform(x0,x1),z=r.uniform(z0,z1),y=y+l*.055*sc,yaw=r.random()*6.3,sc=sc,rx=r.random()*2,tint=tint)
def stall(k):
    b=lambda *a,**q:box(*a,**{'lm':0,**q});c=[(.45,.20,.05),(.08,.34,.10),(.07,.16,.40),(.50,.05,.05)][k];n=['FIRIN','MANAV','MARKET','KASAP'][k]
    for s in(-1,1):tube([(s*1.7,0,-.65),(s*1.7,2.25,-.65)],.025,'black',curve=False,tint=(.1,.1,.11));tube([(s*1.7,0,.9),(s*1.7,2.7,.9)],.025,'black',curve=False,tint=(.1,.1,.11))
    for i in range(10):a=-1.75+i*.35;quad([(a,2.72,.92),(a+.35,2.72,.92),(a+.35,2.22,-.95),(a,2.22,-.95)],'fabric',tint=[c,(.85,.85,.82)][i&1]);quad([(a,2.22,-.95),(a+.35,2.22,-.95),(a+.35,2.02,-.96),(a,2.02,-.96)],'fabric',tint=[c,(.85,.85,.82)][i&1])
    b(-1.6,1.6,0,.72,-.4,.7,'wood',bev=.01,grain=0,tint=(.6,.52,.45));b(-1.65,1.65,2.76,3.14,.80,.86,'black',bev=.01,tint=[x*.7 for x in c]);text(n,.28,'krema',0,2.86,.79,PI,dep=.02)
    X=[-1.2,-.4,.4,1.2]
    if k==1:
        for i,(x,f) in enumerate(zip(X,('food_apple_01','lemon','sweet_potato','yellow_onion'))):
            with at(x,.74,.12,0,rx=.0):b(-.37,.37,0,.03,-.42,.42,'wood',tint=(.8,.7,.55));[b(*q,'wood',tint=(.8,.7,.55)) for q in((-.38,-.36,0,.16,-.43,.43),(.36,.38,0,.16,-.43,.43),(-.38,.38,0,.16,-.44,-.42),(-.38,.38,0,.16,.42,.44))];scat(f,-.28,.28,-.33,.33,.04,14,1.15 if i!=0 else 1,i)
    elif k==0:
        for i,x in enumerate(X[:3]):
            b(x-.38,x+.38,.72,.76,-.35,.6,'wood',tint=(.8,.7,.55))
            for j in range(7):
                with at(x-.24+.24*(j%3),.78+.085*(j//3),-.1+.2*(j%2),.2*j):ekmek()
        for j in range(10):asset('croissant',x=.95+.22*(j%3),y=.76+.05*(j//6),z=-.2+.18*(j//3%4),yaw=j)
    elif k==2:
        r=random.Random(4)
        for x in X:
            for z in(-.15,.12,.38):
                t=[(.75,.70,.10),(.65,.08,.06),(.10,.30,.55),(.80,.78,.72),(.15,.45,.15)][r.randrange(5)]
                for j in range(4):
                    if r.random()<.5:cyl(x-.27+.18*j,.72,z,.045,.13,'gloss',tint=t)
                    else:cbox(x-.27+.18*j,.72,z,.13,.22,.07,'gloss',bev=.004,tint=t)
    else:
        for i in range(9):
            with at(-1.3+.33*i,.80,.0+.2*(i&1),i):cushion(.22,.09,.16,'et',r=.04,puff=(0,.01,0),wr=.012,cut=8,lm=0,tint=(1,.9+.1*(i&1),.9))
        for i in range(5):tube([(-1.2+.6*i,2.2,.6),(-1.2+.6*i,1.9,.62),(-1.1+.6*i,1.65,.62),(-1.25+.6*i,1.5,.62)],.022,'et',tint=(.8,.5,.5))
def ekmek():
    cushion(.13,.085,.34,'ekmek',r=.042,puff=(0,.012,0),wr=.004,cut=10,lm=0)
    for q in(-.08,.0,.08):tube([(-.035,.085,q-.03),(.035,.088,q+.03)],.006,'krema',seg=5,tint=(1,.9,.7))
def small():
    with D('ekmek'):ekmek()
    with D('poset'):cushion(.26,.30,.16,'gloss',r=.05,puff=(.01,0,.02),wr=.02,cut=10,tint=(.80,.80,.76),lm=0);[tube([(-.06,.29,s*.03),(-.04,.40,s*.03),(.04,.40,s*.03),(.06,.29,s*.03)],.008,'gloss',tint=(.8,.8,.76)) for s in(-1,1)]
    with D('koli'):asset('cardboard_box_01',sc=.72,dec=.12)
    with D('bavul0'):cushion(.44,.58,.22,'boya',0,.05,0,r=.05,puff=(0,0,.01),wr=0,cut=8,lm=0);[tube([(-.15+.06*i,.10,-.116),(-.15+.06*i,.58,-.116)],.006,'boya',curve=False,seg=5) for i in range(6)];[lathe([(0,-.015),(.028,-.015),(.028,.015),(0,.015)],'lastik',a*.17,.028,c*.07,axis='x',seg=16) for a in(-1,1) for c in(-1,1)];tube([(-.10,.62,0),(-.10,.98,0),(.10,.98,0),(.10,.62,0)],.011,'steel')
    with D('bavul1'):asset('vintage_suitcase',dec=.12,sc=1.15)
    with D('pompa'):tube([(0,.0,.12),(0,.03,.02),(0,.02,-.08),(0,-.04,-.20)],.018,'steel');cushion(.05,.10,.14,'black',0,-.03,.06,r=.02,puff=(0,0,0),wr=0,cut=5,tint=(.6,.3,.02),lm=0)
    with D('sunger'):cushion(.18,.07,.12,'yun',r=.025,puff=(0,.006,0),wr=.004,cut=6,tint=(1,.75,.15),lm=0)
    with D('bicak'):box(-.012,.012,0,.026,.02,.14,'walnut',bev=.004,lm=0);quad([(0,.0,.02),(0,.028,.02),(0,.030,-.16),(0,.012,-.19)],'chrome',tint=(1.8,1.8,1.8))
    with D('tahta'):box(-.22,.22,0,.025,-.15,.15,'wood',bev=.006,grain=0,lm=0)
    with D('sebze'):
        r=random.Random(3)
        for i in range(46):q=.11*math.sqrt(r.random());a=r.random()*6.3;cbox(q*math.cos(a),.0+.012*r.randrange(3),q*math.sin(a),.022,.016,.022,'gloss',bev=.002,tint=[(.75,.28,.03),(.20,.45,.08),(.70,.60,.42),(.60,.05,.04)][i%4])
    with D('sogan'):asset('yellow_onion',dec=.25)
    with D('tencere'):lathe([(0,0),(.20,0),(.215,.012),(.22,.24),(.228,.245),(.212,.245),(.205,.02),(0,.02)],'steel',tint=(1.2,1.2,1.2),seg=44);lathe([(0,.17),(.209,.17)],'tea',tint=(1.9,2.6,1.2),seg=40);[tube([(s*.215,.17,-.05),(s*.265,.18,-.04),(s*.265,.18,.04),(s*.215,.17,.05)],.010,'black',tint=BK) for s in(-1,1)]
    with D('kepce'):tube([(0,.0,0),(0,.20,.05),(0,.36,.13)],.007,'chrome',flat=.6);lathe([(0,0),(.03,.006),(.045,.03),(.041,.03),(.028,.010),(0,.004)],'chrome',0,-.02,-.02)
    with D('corba'):lathe([(0,0),(.05,0),(.055,.006),(.095,.045),(.098,.05),(.090,.046),(.05,.010),(0,.008)],'gloss',tint=(.85,.84,.80),seg=36);lathe([(0,.034),(.080,.036)],'tea',tint=(1.9,2.8,1.2),seg=32);cbox(.02,.036,.01,.02,.004,.012,'fistik',bev=0);cbox(-.03,.036,-.02,.016,.004,.012,'fistik',bev=0)
    with D('minder'):cushion(.52,.09,.52,'boya',r=.044,puff=(0,.012,0),wr=.004,cut=12,lm=0)
    with D('mikrofon'):lathe([(0,0),(.12,0),(.12,.012),(.02,.018),(.010,.03),(.010,1.35),(0,1.35)],'black',tint=BK);tube([(0,1.33,0),(0,1.42,-.10)],.009,'black',tint=BK);lathe([(0,0),(.016,.0),(.024,.09),(.028,.12),(.022,.145),(0,.15)],'steel',0,1.40,-.11,tint=(.5,.5,.5))
    with D('terlik'):[(cushion(.10,.024,.27,'boya',x,0,0,r=.011,puff=(0,0,0),wr=0,cut=6,lm=0),tube([(x-.05,.02,-.02),(x-.03,.07,-.05),(x+.03,.07,-.05),(x+.05,.02,-.02)],.022,'boya',flat=.35)) for x in(-.07,.07)]
    with D('tuz'):lathe([(0,0),(.022,0),(.024,.05),(.018,.065)],'glassy');lathe([(0,.003),(.020,.003),(.021,.04),(0,.04)],'krema');lathe([(.019,.062),(.020,.08),(.012,.088),(0,.088)],'chrome')
    with D('raket'):lathe([(0,-.006),(.078,-.006),(.080,0),(.078,.006),(0,.006)],'et',0,.16,0,axis='z',tint=(.9,.3,.3),seg=30);box(-.013,.013,-.02,.09,-.012,.012,'wood',bev=.005,lm=0,tint=(1.4,1.2,1))
    with D('ptop'):lathe([(0,-.02),(.0141,-.0141),(.02,0),(.0141,.0141),(0,.02)],'gloss',tint=(1,.9,.75),seg=14)
    with D('salter'):box(-.45,.45,0,1.3,-.09,.09,'gloss',bev=.012,tint=(.55,.56,.57),lm=0);box(-.38,.38,.10,1.2,-.10,-.085,'black',bev=.004,tint=(.03,.03,.035),lm=0);text('ELEKTRİK',.09,'yazi',0,1.08,-.105,PI)
    with D('kol'):box(-.05,.05,-.07,.07,-.02,.01,'gloss',bev=.006,tint=(.4,.4,.4),lm=0);tube([(0,0,-.02),(0,.03,-.09)],.016,'matte',tint=(.6,.03,.03),curve=False);lathe([(0,-.02),(.02,-.015),(.026,0),(.02,.015),(0,.02)],'matte',0,.035,-.10,tint=(.7,.04,.03))
    with D('vana'):tube([(0,-.4,0),(0,.4,0)],.035,'steel',curve=False);tube([(0,0,0),(0,0,-.12)],.02,'steel',curve=False);tube([(.10*math.cos(a),.10*math.sin(a),-.12) for a in np.linspace(0,2*PI,13)[:-1]],.012,'boya',closed=True,n=2);[tube([(0,0,-.12),(.10*math.cos(a),.10*math.sin(a),-.12)],.009,'boya',curve=False,seg=6) for a in(0,2.09,4.19)]
def garden2():
    with D('mangal'):
        lathe([(0,.62),(.10,.63),(.26,.70),(.33,.82),(.335,.84),(.32,.84),(.25,.72),(.0,.66)],'black',tint=(.05,.05,.055),seg=40);[tube([(.20*math.cos(a),.68,.20*math.sin(a)),(.34*math.cos(a),0,.34*math.sin(a))],.014,'steel',curve=False) for a in(0,2.09,4.19)]
        r=random.Random(5)
        for i in range(44):q=.24*math.sqrt(r.random());a=r.random()*6.3;cbox(q*math.cos(a),.745+.02*r.random(),q*math.sin(a),.045,.03,.035,'kor' if r.random()<.55 else 'matte',bev=.008,tint=(1,1,1) if 0 else ((.8,.8,.8) if r.random()<.5 else (.3,.3,.3)))
        for i in range(15):
            x=-.28+.04*i;h=math.sqrt(max(0,.32**2-x*x));tube([(x,.865,-h),(x,.865,h)],.004,'chrome',curve=False,seg=5)
        tube([(.32*math.cos(a),.865,.32*math.sin(a)) for a in np.linspace(0,2*PI,25)[:-1]],.007,'chrome',closed=True,n=2)
    with D('kofte'):cushion(.085,.026,.055,'boya',r=.0125,puff=(0,.003,0),wr=.004,cut=8,lm=0)
    with D('kale'):
        for s in(-1,1):tube([(s*1.5,0,0),(s*1.5,2,0)],.05,'gloss',curve=False,tint=(.85,.85,.85));tube([(s*1.5,2,0),(s*1.5,1.9,.7),(s*1.5,0,1.1)],.02,'gloss',curve=False,tint=(.8,.8,.8))
        tube([(-1.5,2,0),(1.5,2,0)],.05,'gloss',curve=False,tint=(.85,.85,.85));tube([(-1.5,0,1.1),(1.5,0,1.1)],.02,'gloss',curve=False,tint=(.8,.8,.8))
        for i in range(16):x=-1.5+i*.2;tube([(x,2,0),(x,1.9,.7),(x,0,1.1)],.005,'gloss',curve=False,seg=4,tint=(.85,.85,.85))
        for i in range(10):t=i/10;y=1.9*(1-t);z=.7+.4*t;tube([(-1.5,y,z),(1.5,y,z)],.005,'gloss',curve=False,seg=4,tint=(.85,.85,.85))
    with D('saha'):
        box(-15.6,15.6,-.10,.012,-9.6,9.6,'cim',bev=0,lm=0);w=lambda x0,x1,z0,z1:box(x0,x1,.012,.016,z0,z1,'gloss',bev=0,lm=0,tint=(.85,.86,.85))
        for z in(-9,9):w(-15,15,z-.04,z+.04)
        for x in(-15,0,15):w(x-.04,x+.04,-9,9)
        for s in(-1,1):w(min(s*15,s*11.5),max(s*15,s*11.5),-4,-3.92);w(min(s*15,s*11.5),max(s*15,s*11.5),3.92,4);w(s*11.5-.04,s*11.5+.04,-4,4)
        P=[(2.5*math.cos(a),2.5*math.sin(a)) for a in np.linspace(0,2*PI,41)]
        for a,c in zip(P,P[1:]):quad([(a[0],.0145,a[1]),(c[0],.0145,c[1]),(c[0]*1.032,.0145,c[1]*1.032),(a[0]*1.032,.0145,a[1]*1.032)],'gloss',tint=(.85,.86,.85))
    with D('cit'):
        for s in(-2,2):tube([(s,0,0),(s,3.2,0)],.035,'black',curve=False,tint=(.10,.25,.15))
        for y in(.05,1.6,3.2):tube([(-2,y,0),(2,y,0)],.018,'black',curve=False,tint=(.10,.25,.15),seg=6)
        for i in range(-16,17):
            for s in(-1,1):
                a=(i*.25,0);c=(i*.25+s*3.2,3.2);t0=0;pts=[]
                for t in(0,1):pts.append((a[0]+(c[0]-a[0])*t,3.2*t))
                (x0,y0),(x1,y1)=pts
                if s>0:
                    if x0<-2:y0+=(-2-x0);x0=-2
                    if x1>2:y1-=(x1-2);x1=2
                else:
                    if x0>2:y0+=(x0-2);x0=2
                    if x1<-2:y1-=(-2-x1);x1=-2
                if y1>y0+.05:quad([(x0-.004,y0,0),(x0+.004,y0,0),(x1+.004,y1,0),(x1-.004,y1,0)],'black',tint=(.10,.25,.15))
    with D('projektor'):tube([(0,0,0),(0,6.5,0)],.08,'black',curve=False,tint=(.12,.13,.14),taper=.7);[box(x-.28,x+.28,6.3,6.75,-.10,0,'black',bev=.01,tint=(.1,.1,.11),lm=0) for x in(-.4,.4)];[box(x-.23,x+.23,6.36,6.69,-.115,-.10,'far',bev=0,lm=0) for x in(-.4,.4)]
    with D('iftar'):
        r=random.Random(8);box(-2.4,2.4,.70,.75,-.45,.45,'gloss',bev=.01,tint=(.85,.84,.80),lm=0);[box(x-.04,x+.04,0,.7,-.35,.35,'black',bev=0,tint=BK,lm=0) for x in(-2,0,2)]
        for i in range(6):
            for s in(-1,1):
                with at(-2+.8*i,.752,s*.27):
                    with at(0,0,0):lathe([(0,0),(.05,0),(.095,.045),(.09,.045),(.05,.010),(0,.008)],'gloss',tint=(.8,.8,.78),seg=20);lathe([(0,.034),(.080,.036)],'tea',tint=(1.9,2.8,1.2),seg=20)
        for i in range(5):
            with at(-1.6+.8*i,.76,0,i):
                if i%2==0:ekmek()
                else:lathe([(0,0),(.10,0),(.14,.03),(.0,.03)],'gloss',tint=(.8,.8,.78));scat('yellow_onion' if 0 else 'food_lime_01',-.05,.05,-.05,.05,.03,4,.6,i,1,(1.0,.5,.4))
def animals():
    fur=lambda *a,**k:cushion(*a,**{'lm':0,'wr':.004,'cut':12,**k});T=(1.05,.62,.30);K=(1.0,.95,.88)
    with D('kedi_govde'):
        fur(.15,.16,.36,'kurk',0,.15,0,r=.074,puff=(.008,.004,0),tint=T);fur(.10,.05,.26,'kurk',0,.145,-.02,r=.024,puff=(0,0,0),tint=K);[tube([(-.060,.24,z),(0,.315,z),(.060,.24,z)],.011,'kurk',flat=.5,tint=(.55,.28,.10)) for z in(-.06,.0,.06,.12)]
    with D('kedi_kafa'):
        fur(.125,.110,.115,'kurk',0,-.055,-.03,r=.052,puff=(.004,.004,0),tint=T);fur(.060,.040,.040,'kurk',0,-.045,-.085,r=.019,puff=(0,0,0),tint=K,cut=6)
        for s in(-1,1):
            bm=bmesh.new();v=[bm.verts.new(p) for p in((s*.058,.040,-.01),(s*.014,.052,-.02),(s*.044,.110,-.012),(s*.038,.040,.016))];[bm.faces.new([v[i] for i in f]) for f in((0,1,2),(1,3,2),(3,0,2))];bmesh.ops.recalc_face_normals(bm,faces=bm.faces);fin(bm,'kulak','kurk',T,0,smooth=10);lathe([(0,0),(.013,0),(.011,-.006),(0,-.009)],'isikli',s*.028,.012,-.086,axis='z',tint=(.35,.42,.05),seg=16);lathe([(0,0),(.0045,0),(0,-.0015)],'black',s*.028,.012,-.0955,axis='z',tint=(0,0,0),seg=10);[tube([(s*.02,-.025,-.10),(s*.08,-.022+.012*q,-.098)],.0009,'gloss',curve=False,seg=3) for q in(-1,0,1)]
        lathe([(0,0),(.008,0),(0,-.007)],'et',0,-.012,-.104,axis='z',tint=(1.2,1.5,1.5),seg=10)
    with D('kedi_bacak'):tube([(0,0,0),(0,-.08,.008),(0,-.155,-.002)],.021,'kurk',taper=.8,tint=T);fur(.040,.024,.056,'kurk',0,-.172,-.010,r=.011,puff=(0,0,0),tint=K,cut=5)
    with D('kedi_kuyruk'):tube([(0,0,0),(0,0,.055),(0,0,.11)],.016,'kurk',curve=False,tint=T);lathe([(0,-.016),(.0113,-.0113),(.016,0),(.0113,.0113),(0,.016)],'kurk',0,0,.11,tint=T,seg=12)
    with D('mama'):lathe([(0,0),(.09,0),(.075,.045),(.068,.045),(.06,.012),(0,.012)],'boya',seg=30);lathe([(0,.030),(.066,.032)],'ekmek',seg=24)
    with D('koyun'):
        fur(.42,.42,.80,'yun',0,.36,0,r=.19,puff=(.02,.02,.01),wr=.03,cut=14,tint=(1.0,.97,.88));fur(.17,.20,.26,'kurk',0,.62,-.50,r=.07,puff=(0,0,0),tint=(.13,.12,.11));[fur(.10,.03,.05,'kurk',s*.12,.74,-.44,r=.014,puff=(0,0,0),tint=(.13,.12,.11),cut=4) for s in(-1,1)];[tube([(x,.42,z),(x,.0,z)],.030,'kurk',curve=False,tint=(.12,.11,.10)) for x in(-.12,.12) for z in(-.26,.26)]
def road():
    with D('cam'):
        r=random.Random(3);tube([(0,-.3,0),(.02,2.6,0),(0,6.2,0)],.16,'walnut',taper=.25,seg=8,tint=(1.4,1.1,.9));bm=bmesh.new();U=bm.loops.layers.uv.new('UV');CL=bm.loops.layers.float_color.new('Col')
        for i in range(230):
            t=(i/230)**.8;y=1.0+5.4*t;R=(1.75*(1-t)+.12);a=i*2.399;d=V((math.cos(a),-.28-.1*r.random(),math.sin(a)));s=.30+.36*(1-t)*r.random()+.12;p=V((0,y,0))+d*R*(.45+.55*r.random());tn=V((-math.sin(a),0,math.cos(a)));k=.42+.40*r.random()+.2*t;f=bm.faces.new([bm.verts.new(p+tn*x*s+d*yy*s*1.25) for x,yy in((-1,-1),(1,-1),(1,1),(-1,1))])
            for l,q in zip(f.loops,((0,0),(1,0),(1,1),(0,1))):l[U].uv=q;l[CL]=(k*.55,k*.85,k*.60,1)
        me=bpy.data.meshes.new('igne');bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials['dal']);obj('igne',me,0,0)
    with D('kaya'):cushion(1.6,1.1,1.3,'concrete',0,-.25,0,r=.5,puff=(.1,.12,.1),wr=.22,cut=10,lm=0,tint=(.85,.80,.72),seed=3)
    with D('bariyer'):[tube([(x,-.2,0),(x,.72,0)],.05,'steel',curve=False,seg=8,tint=(.8,.8,.8)) for x in(-1.5,1.5)];cushion(4.05,.26,.05,'steel',0,.46,-.06,r=.02,puff=(0,0,.01),wr=0,cut=4,tint=(1.1,1.1,1.1),lm=0)
    with D('cesme'):
        box(-1.3,1.3,0,2.2,0,.5,'concrete',bev=.03,lm=0,tint=(1.1,1.02,.9));box(-1.5,1.5,2.2,2.4,-.12,.6,'concrete',bev=.03,lm=0,tint=(.8,.75,.68));box(-1.1,1.1,0,.55,-.75,-.65,'concrete',bev=.02,lm=0);[box(x,x+.1,0,.55,-.75,0,'concrete',bev=.02,lm=0) for x in(-1.1,1.0)];quad([(-1,.45,-.65),(1,.45,-.65),(1,.45,0),(-1,.45,0)],'camkoyu');[tube([(x,1.05,0),(x,1.08,-.18),(x,1.02,-.26)],.022,'brass' if 0 else 'steel',tint=(1.2,.9,.4)) for x in(-.5,.5)];text('MAŞALLAH',.22,'yazi',0,1.62,-.012,PI)
    for k,t in enumerate(('YAYLA 5 km','MOLA','YAYLA')):
        with D(f'tabela{k}'):tube([(0,0,0),(0,2.3,0)],.04,'steel',curve=False);box(-.8,.8,1.6,2.3,-.05,-.02,'gloss',bev=.01,lm=0,tint=(.05,.20,.45) if k<2 else (.35,.18,.04));text(t,.26 if k<1 else .36,'krema',0,1.84,-.056,PI,dep=.004)
def campus():
    b=lambda *a,**k:box(*a,**{'lm':0,**k})
    with D('kiris'):[b(*q,'boya',bev=.004) for q in((-.10,.10,0,.02,-2,2),(-.10,.10,.20,.22,-2,2),(-.012,.012,.02,.20,-2,2))]
    with D('vinc_kule'):
        for s in(-1,1):
            for q in(-1,1):tube([(s*.7,0,q*.7),(s*.7,20,q*.7)],.07,'boya',curve=False,seg=6)
        for i in range(10):
            y=i*2
            for a,c in(((-.7,-.7),(.7,-.7)),((.7,-.7),(.7,.7)),((.7,.7),(-.7,.7)),((-.7,.7),(-.7,-.7))):tube([(a[0],y,a[1]),(c[0],y+2,c[1])],.035,'boya',curve=False,seg=5);tube([(a[0],y+2,a[1]),(c[0],y+2,c[1])],.035,'boya',curve=False,seg=5)
        b(-1.4,1.4,-.1,.5,-1.4,1.4,'concrete',bev=.03)
    with D('vinc_kol'):
        for s in(-1,1):tube([(s*.45,0,9),(s*.45,0,-24)],.05,'boya',curve=False,seg=6)
        tube([(0,.9,9),(0,.9,-24)],.05,'boya',curve=False,seg=6)
        for i in range(22):z=9-i*1.5;[tube([(s*.45,0,z),(0,.9,z-.75),(s*.45,0,z-1.5)],.025,'boya',curve=False,seg=4) for s in(-1,1)]
        b(-1,1,-1.2,.6,6.5,9,'concrete',bev=.05);b(.5,1.8,-2.0,.0,-1.2,.4,'gloss',bev=.05,tint=(.8,.8,.78));b(.55,1.75,-1.4,-.2,-1.23,-1.18,'camkoyu',bev=0);tube([(0,.9,-20),(0,4,0),(0,.9,7)],.03,'steel',curve=False);tube([(0,0,0),(0,4,0)],.08,'boya',curve=False)
    with D('kanca'):b(-.18,.18,0,.4,-.12,.12,'boya',bev=.03);tube([(0,0,0),(0,-.15,0),(.10,-.28,0),(0,-.38,0),(-.10,-.28,0)],.03,'steel')
    WD=(.72,.52,.36)
    def blk(x0,x1,z0,z1,fl,wood):
        H_=fl*3.4;b(x0,x1,0,H_,z0,z1,'plaster',bev=0,tint=(.82,.81,.79));b(x0-.3,x1+.3,H_,H_+.35,z0-.3,z1+.3,'black',bev=.02,tint=(.09,.09,.10))
        for f in range(fl):
            y=f*3.4
            for i in range(int((x1-x0)/2.4)):
                x=x0+.5+i*2.4;b(x,x+1.7,y+.5,y+2.9,z0-.04,z0,'camkoyu',bev=0);b(x,x+1.7,y+.5,y+2.9,z1,z1+.04,'camkoyu',bev=0)
                if (i+f)%2==0:b(x+1.74,x+2.36,y+.3,y+3.1,z0-.12,z0,'wood',bev=0,tint=WD)
            for i in range(int((z1-z0)/2.6)):
                z=z0+.6+i*2.6
                for x,s in((x0,-1),(x1,1)):b(min(x,x+s*.04),max(x,x+s*.04),y+.5,y+2.9,z,z+1.6,'camkoyu',bev=0)
        if wood:b(x0,x1,H_-1.1,H_-.05,z0-.16,z0,'wood',bev=0,grain=0,tint=WD)
    with D('kamp0'):blk(-11,11,-6,6,3,True);b(-3,3,0,3.6,-8,-6,'black',bev=.03,tint=(.1,.1,.11));b(-2.6,2.6,.2,3.2,-8.05,-8,'camkoyu',bev=0);text('DERSLİKLER',.7,'krema',0,9.1,-6.2,PI,dep=.05)
    with D('kamp1'):
        blk(-8,8,-8,8,2,False);bm=bmesh.new();bmesh.ops.create_uvsphere(bm,u_segments=32,v_segments=16,radius=6);[setattr(v,'co',V((v.co.x,max(0,v.co.z)*.75+6.9,v.co.y))) for v in bm.verts];fin(bm,'kubbe','steel',(.9,.95,1.0),0,smooth=60);text('KONFERANS SALONU',.6,'krema',0,5.6,-8.1,PI,dep=.05)
    with D('kamp2'):blk(-9,9,-5,5,4,True);text('MİSAFİRHANE',.7,'krema',0,12.5,-5.2,PI,dep=.05)
    with D('kamp3'):blk(-7,7,-5,5,2,True);[b(-7+i*2.8,-5.6+i*2.8,6.9,8.2,-4,4,'wood',bev=.05,tint=WD) for i in range(5)];text('ÇOCUK ALANI',.6,'krema',0,5.6,-5.2,PI,dep=.05)
    with D('temel'):b(-1,1,-.3,.25,-1,1,'concrete',bev=0,tint=(1.1,1.1,1.1))
    with D('iskele'):
        for x in(-2,0,2):[tube([(x,0,z),(x,6,z)],.03,'steel',curve=False,seg=5,tint=(1,.8,.3)) for z in(-.6,.6)]
        for y in(2,4,6):b(-2,2,y-.05,y,-.6,.6,'wood',bev=0,grain=0);[tube([(-2,y,z),(2,y,z)],.025,'steel',curve=False,seg=5,tint=(1,.8,.3)) for z in(-.6,.6)]
    with D('kampkapi'):[b(s*4-.5,s*4+.5,0,5,-.5,.5,'plaster',bev=.03,tint=(.8,.79,.76)) for s in(-1,1)];b(-4.6,4.6,5,6,-.4,.4,'black',bev=.03,tint=(.08,.08,.09));text('HAYALHANEM KAMPÜS',.58,'yazi',0,5.25,-.42,PI,dep=.04)
def furn():
    with D('mob0'):sofa(1.9,'leather',W3,2)
    with D('mob1'):asset('mid_century_lounge_chair',dec=.6,sc=.9,yaw=PI)
    with D('mob2'):desk(1.4,.7);tea(.3,.75,.1)
    with D('mob3'):asset('ceramic_pot',sc=.6);asset('pachira_aquatica_01',['pachira_aquatica_01_bark_c','pachira_aquatica_01_leaves_c'],y=.18)
    with D('mob4'):lathe([(0,0),(.16,0),(.16,.02),(.02,.03),(.012,.05),(.012,1.5),(0,1.5)],'black',tint=BK);lathe([(.12,1.42),(.20,1.42),(.14,1.72),(.13,1.72)],'fabric',tint=(1.3,1.1,.8));lathe([(0,1.46),(.05,1.48),(.05,1.56),(0,1.6)],'far')
    with D('mob5'):shelf(1.5,5,21,1)
    with D('mob6'):hexfloor(-1.1,1.1,-.8,.8,lambda x,z:True);box(-1.1,1.1,-.002,.012,-.8,.8,'matte',bev=0,tint=(.05,.05,.05),lm=0)
    with D('mob7'):asset('round_wooden_table_01',sc=.55,dec=.4)
def build2():
    mats();pmats();m2()
    with D('minibus'):minibus()
    with D('otobus'):bus()
    with D('motor'):motor()
    with D('otogar'):terminal()
    with D('benzinlik'):station()
    for k in range(4):
        with D(f'tezgah{k}'):stall(k)
    small();garden2();animals();road();campus();furn()
if __name__=='__main__':
    import time;bpy.ops.wm.read_factory_settings(use_empty=True);t0=time.time();DEC.update({k:.05 for k in('food_apple_01','food_lime_01','lemon','sweet_potato','yellow_onion')});DEC['cardboard_box_01']=.15;build2();bpy.context.view_layer.update();dg=bpy.context.evaluated_depsgraph_get();D_={}
    for o in [o for o in bpy.context.scene.objects if o.type=='MESH' and o.get('dyn')]:
        me=bpy.data.meshes.new_from_object(o.evaluated_get(dg),preserve_all_data_layers=True,depsgraph=dg);mw=o.matrix_world.copy();me.transform(mw)
        if mw.determinant()<0:me.flip_normals()
        if me.uv_layers.get('LMc'):me.uv_layers.remove(me.uv_layers['LMc'])
        q=bpy.data.objects.new('g',me);D_.setdefault(o['dyn'],[]).append(q)
    for o in list(bpy.context.scene.objects):bpy.data.objects.remove(o)
    tot=0
    for n,l in D_.items():
        for o in l:bpy.context.scene.collection.objects.link(o)
        bpy.ops.object.select_all(action='DESELECT');[o.select_set(True) for o in l];bpy.context.view_layer.objects.active=l[0];bpy.ops.object.join();j=bpy.context.view_layer.objects.active;j.name='D_'+n;j.hide_render=True;c=sum(len(p.vertices)-2 for p in j.data.polygons);tot+=c
        if c>9000:print(n,c)
    json_=__import__('json');json_.dump(dict(dyn=list(D_),spawn=[]),open(os.environ['WORK']+'/esya.json','w'));json_.dump(MATS,open(os.environ['WORK']+'/mats.json','w'));bpy.ops.wm.save_as_mainfile(filepath=os.environ['WORK']+'/prep.blend');print('model',len(D_),'üçgen',tot,'süre',time.time()-t0)
