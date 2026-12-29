# kafe, araba, tatlılar, yol binaları, ağaç ve bahçe
from rooms import *
KX,KY,KZ=-300.,-120.,12.      # kafenin oyundaki yeri; iç mekân x -7..7, z 1..11
def pmats():
    P=lambda k:dict(d=f'{PH}/t/{k}_d.jpg',nor=f'{PH}/t/{k}_n.jpg',r=f'{PH}/t/{k}_r.jpg')
    mat('tugla',**P('red_brick_03'),col=(.95,.90,.86),tile=1.6);mat('parke',**P('herringbone_parquet'),col=(1.05,.95,.85),tile=1.5,rmul=.8);mat('asfalt',**P('asphalt_02'),col=(.55,.55,.57),tile=2.5);mat('dal',d=PH+'/t/dal.png',rough=.7,alpha=1)
    mat('boya',col=(.035,.075,.13),rough=.24,spec=.7);mat('lastik',col=(.022,.022,.023),rough=.85);mat('camkoyu',col=(.016,.020,.025),rough=.05,spec=.8);mat('far',col=(1,.98,.92),emit=2.);mat('stop',col=(.7,.02,.015),rough=.15,emit=.5);mat('gosterge',d=PH+'/scr/gosterge.png',rough=.2,emit=1.2);mat('menu',d=PH+'/scr/menu.png',rough=.5,emit=.5);mat('lampkafe',col=(1,.80,.55),emit=60.);mat('yazi',col=(1,.86,.55),emit=6.);mat('serbet',col=(.72,.30,.04),rough=.12);mat('hamur',col=(.70,.42,.14),rough=.45);mat('fistik',col=(.22,.32,.05),rough=.8);mat('krema',col=(.88,.84,.76),rough=.4)
def text(t,h,m,x=0,y=0,z=0,yaw=0,dep=.02,lm=0):
    c=bpy.data.curves.new('t','FONT');c.body=t;c.font=bpy.data.fonts.load('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',check_existing=True);c.size=h;c.align_x='CENTER';c.extrude=dep/2;c.resolution_u=3;o=bpy.data.objects.new('t',c);bpy.context.scene.collection.objects.link(o);me=bpy.data.meshes.new_from_object(o.evaluated_get(bpy.context.evaluated_depsgraph_get()));bpy.data.objects.remove(o);me.materials.clear();me.materials.append(bpy.data.materials[m])
    for u in list(me.uv_layers):me.uv_layers.remove(u)
    boxuv(me,1.);paint(me,W3)
    with at(x,y,z,yaw):return obj('text',me,lm,0)
def plate(r=.095):lathe([(0,0),(r*.62,0),(r*.66,.003),(r,.012),(r+.002,.014),(r*.97,.0145),(r*.64,.006),(0,.005)],'gloss',tint=(.86,.85,.82),seg=40)
def desserts():
    with dyn('tatli0',spawn=False):# künefe
        lathe([(0,0),(.085,0),(.105,.006),(.108,.018),(.105,.019),(.090,.008),(0,.008)],'steel',tint=(.9,.9,.9),seg=40);lathe([(0,.008),(.088,.008),(.090,.014),(.088,.026),(.080,.029),(0,.030)],'hamur',seg=40)
        r=random.Random(2)
        for i in range(260):a=r.random()*6.28;q=.084*math.sqrt(r.random());tube([(q*math.cos(a),.0295,q*math.sin(a)),(q*math.cos(a)+.012*math.cos(i),.032,q*math.sin(a)+.012*math.sin(i))],.0011,'hamur',seg=3,n=1,tint=(1.1+.4*r.random(),1.1,.9),curve=False)
        for i in range(70):a=r.random()*6.28;q=.034*math.sqrt(r.random());cbox(q*math.cos(a),.030,q*math.sin(a),.006,.004,.005,'fistik',bev=0,tint=(1+r.random(),)*3)
        cushion(.045,.028,.045,'krema',.0,.032,.0,r=.013,puff=(0,.006,0),wr=.002,cut=6,lm=0)
    with dyn('tatli1',spawn=False):# baklava
        plate(.10)
        for i,(x,z) in enumerate(((-.034,-.026),(.030,-.030),(-.030,.034),(.036,.030))):
            with at(x,.006,z,.3+i*.4):
                for k in range(7):cbox(0,k*.0042,0,.050-.0007*k,.0036,.036-.0006*k,'hamur',bev=0,tint=(1.15-.06*k,)*3)
                cbox(0,.029,0,.045,.001,.031,'serbet',bev=0)
                for k in range(9):cbox(-.012+.012*(k%3),.030,-.008+.008*(k//3),.007,.003,.006,'fistik',bev=0,tint=(1+.1*k,)*3)
    with dyn('tatli2',spawn=False):# sütlaç
        lathe([(0,0),(.045,0),(.050,.004),(.060,.045),(.063,.047),(.060,.048),(.056,.044),(.047,.008),(0,.008)],'hamur',tint=(.75,.55,.6),seg=36);lathe([(0,.0415),(.030,.0415),(.0565,.040)],'krema',seg=36);r=random.Random(4)
        for i in range(16):a=r.random()*6.28;q=.042*math.sqrt(r.random());lathe([(0,0),(.006+.009*r.random(),0),(0,.0012)],'hamur',q*math.cos(a),.0414,q*math.sin(a),seg=9,tint=(.45,.30,.2))
        with at(0,-.0,0):plate(.085)
    with dyn('tatli3',spawn=False):plate(.10);wedge('strawberry_chocolate_cake')
    with dyn('tatli4',spawn=False):plate(.10);wedge('carrot_cake')
    with dyn('catal',spawn=False):
        tube([(0,0,.09),(0,.003,.03),(0,-.001,-.02),(0,.001,-.05)],.0032,'chrome',flat=.45,seg=8,tint=(1.6,1.6,1.6))
        for i in range(4):tube([(-.006+.004*i,.001,-.05),(-.0075+.005*i,-.003,-.066),(-.0066+.0044*i,.003,-.090)],.0011,'chrome',seg=5,tint=(1.6,1.6,1.6))
def dilim(bm,n,mi,c):
    # kes ve kesik yüzü kek katlarıyla kapat
    r=bmesh.ops.bisect_plane(bm,geom=bm.verts[:]+bm.edges[:]+bm.faces[:],plane_co=(0,0,0),plane_no=n,clear_inner=True);t=n.cross(V((0,1,0))).normalized();P=[v.co for v in r['geom_cut'] if isinstance(v,bmesh.types.BMVert)];L=bm.loops.layers.float_color.get('Col')
    if not P:return
    lo,hi=min(p.dot(t) for p in P),max(p.dot(t) for p in P);h=max(p.y for p in P if p.y<.085);lo=max(lo,0) if abs(hi)>abs(lo) else lo;hi=hi if abs(hi)>abs(lo) else min(hi,0);ys=[.002,h*.30,h*.36,h*.64,h*.70,h*.93]
    for i,(a,b) in enumerate(zip(ys,ys[1:])):
        f=bm.faces.new([bm.verts.new(t*x*.97+V((0,y,0))+n*.0006) for x,y in((lo,a),(hi,a),(hi,b),(lo,b))]);f.material_index=mi
        for l in f.loops:l[L]=((.95,.92,.86) if i&1 else c)+(1,)
def wedge(k):
    pre=set(bpy.data.objects);asset(k,sc=.95);new=[o for o in bpy.data.objects if o not in pre]
    for o in new:
        dg=bpy.context.evaluated_depsgraph_get();me=bpy.data.meshes.new_from_object(o.evaluated_get(dg),preserve_all_data_layers=True,depsgraph=dg);me.materials.append(bpy.data.materials['krema']);mi=len(me.materials)-1;bm=bmesh.new();bm.from_mesh(me)
        for a in(.0,2.35):n=V((math.sin(a),0,math.cos(a))) if a==0 else V((math.sin(a),0,math.cos(a)));dilim(bm,n,mi,(.16,.07,.045) if k[0]=='s' else (.62,.36,.17))
        bmesh.ops.translate(bm,verts=bm.verts,vec=(-.045,.006/.95,-.035) if 0 else (-.05,.006,-.02));bm.to_mesh(me);bm.free();o.modifiers.clear();o.data=me
def wheel():
    lathe([(.185,-.095),(.29,-.10),(.318,-.085),(.325,-.05),(.325,.05),(.318,.085),(.29,.10),(.185,.095)],'lastik',axis='x',seg=48)
    for i in range(36):
        with at(0,0,0,0,rx=i*PI/18):cbox(0,.3235,0,.15,.003,.012,'lastik',bev=0,tint=(.5,.5,.5))
    lathe([(.0,-.02),(.17,-.02),(.19,-.06),(.205,-.092),(.212,-.096),(.205,-.075),(.205,.09)],'steel',axis='x',seg=40,tint=(.35,.35,.36));lathe([(0,-.085),(.028,-.085),(.034,-.07),(.034,-.03)],'chrome',axis='x',seg=24)
    for i in range(5):
        for s in(-.17,.17):
            a=i*2*PI/5+s*.6;b=i*2*PI/5+s;tube([(-.068,.03*math.cos(a),.03*math.sin(a)),(-.080,.11*math.cos(a),.11*math.sin(a)),(-.086,.202*math.cos(b),.202*math.sin(b))],.013,'steel',flat=.7,seg=8,tint=(1.25,1.25,1.28))
def car():
    """dört kapılı binek; ön -z, direksiyon solda (x<0)"""
    L=2.18;NS=48;NR=20
    def top(z):# kaput, kuşak, bagaj üst çizgisi
        q=[(-2.18,.60),(-2.05,.70),(-1.7,.80),(-.85,.925),(1.45,.955),(1.95,.945),(2.12,.88),(2.18,.72)]
        for (a,b),(c,d) in zip(q,q[1:]):
            if z<=c:t=max(0,(z-a)/(c-a));t=t*t*(3-2*t);return b+(d-b)*t
        return q[-1][1]
    def wid(z):t=abs(z)/L;return .895*(1-.15*t**7-.055*t**2)
    def ring(z):
        w=wid(z);h=top(z);lo=.20+.14*max(0,(abs(z)-1.75)/.43)**2;o=[]
        for i in range(NR+1):
            u=i/NR
            if u<.10:o.append((w*.80*u/.10,lo))
            elif u<.701:t=(u-.10)/.60;y=lo+(h-lo)*t;x=w*(.90+.10*math.sin(min(1,t*1.5)*PI/2)-.055*max(0,t-.55)**1.4*2.2)+.007*math.exp(-((t-.62)/.05)**2);o.append((x,y))
            else:t=(u-.70)/.30;x=o[int(.70*NR)][0]*(1-t);o.append((x,h+.045*(1-(1-t)**2)*(1 if abs(z)<2.0 else .5)))
        return o
    bm=bmesh.new();Z=[-L+2*L*i/NS for i in range(NS+1)];R=[]
    for z in Z:
        r=ring(z);full=r+[(-x,y) for x,y in r[-2:0:-1]];R.append([bm.verts.new((x,y,z)) for x,y in full])
    n=len(R[0])
    for a,b in zip(R,R[1:]):
        for i in range(n):bm.faces.new((a[i],a[(i+1)%n],b[(i+1)%n],b[i]))
    bm.faces.new(R[0]);bm.faces.new(R[-1][::-1]);bmesh.ops.recalc_face_normals(bm,faces=bm.faces)
    o=fin(bm,'govde','boya',W3,0,smooth=38)
    cut=[]
    for z in(-1.36,1.32):
        c=lathe([(0,-1.2),(.375,-1.2),(.375,1.2),(0,1.2)],'boya',0,.325,z,axis='x',seg=48);cut.append(c)
        for s in(-1,1):tube([(s*.872,.325+.376*math.sin(t),z+.376*math.cos(t)) for t in np.linspace(-.05,PI+.05,16)],.006,'matte',tint=(.03,.03,.03),seg=8,n=2);lathe([(.372,0),(.372,.26),(0,.26)],'matte',-.80 if s<0 else .54,.325,z,axis='x',tint=(.012,.012,.012),seg=32)
    c=box(-.70,.70,.42,1.2,-.62,1.42,'boya',bev=0);cut.append(c)
    for c in cut:
        q=o.modifiers.new('b','BOOLEAN');q.object=c;q.solver='EXACT';q.operation='DIFFERENCE'
    dg=bpy.context.evaluated_depsgraph_get();me=bpy.data.meshes.new_from_object(o.evaluated_get(dg),preserve_all_data_layers=True,depsgraph=dg);o.modifiers.clear();o.data=me
    for c in cut:bpy.data.objects.remove(c)
    # üst kabin: direkler, tavan, camlar
    def roof(u,v):z=-.10+1.10*v;return V(((2*u-1)*(.585-.03*abs(2*v-1)),1.405+.045*(1-(2*u-1)**2)-.055*(2*v-1)**2*(1.2 if v<.5 else 1),z))
    def patch(f,m,nu=14,nv=8,th=0,tint=W3):
        bm=bmesh.new();P=[[bm.verts.new(f(i/nu,j/nv)) for i in range(nu+1)] for j in range(nv+1)]
        for j in range(nv):
            for i in range(nu):bm.faces.new((P[j][i],P[j+1][i],P[j+1][i+1],P[j][i+1]))
        o=fin(bm,'yama',m,tint,0,smooth=60)
        if th:o.modifiers.new('s','SOLIDIFY').thickness=th
    patch(roof,'boya',th=.022);patch(lambda u,v:roof(u*.96+.02,v)-V((0,.034,0)),'fabric',tint=(.75,.74,.72))
    lerp=lambda a,b,t:V(a)+(V(b)-V(a))*t
    def quadp(a,b,c,d,bow=(0,0,0)):return lambda u,v:lerp(lerp(a,b,u),lerp(d,c,u),v)+V(bow)*(1-(2*u-1)**2)*(1 if 1 else v)
    A0,A1,B1,C1,C0,W0=(.735,.935,-.74),(.555,1.365,-.10),(.575,1.385,.42),(.555,1.365,.98),(.70,.955,1.50),(.735,.945,.42)
    mir=lambda p:(-p[0],p[1],p[2])
    patch(quadp(mir(A0),A0,A1,mir(A1),(0,.03,-.06)),'glassy');patch(quadp(C0,mir(C0),mir(C1),C1,(0,.02,.05)),'glassy')
    for f in(lambda p:p,mir):
        patch(quadp(f(A0),f(W0),f(B1),f(A1)),'glassy',6,4);patch(quadp(f(W0),f(C0),f(C1),f(B1)),'glassy',6,4)
        for P,r in(([A0,lerp(A0,A1,.5),A1],.026),([W0,B1],.020),([C1,lerp(C1,C0,.5)+V((.012,0,.0)),C0],.040),([A1,B1,C1],.024)):tube([f(tuple(p)) for p in P],r,'boya',flat=1.1,seg=10)
        tube([f(p) for p in((.752,.938,-.74),(.757,.948,.4),(.722,.962,1.46))],.008,'chrome',seg=6)
        s=f((1,0,0))[0]
        for z in(-.70,.44,1.10):tube([(s*(wid(z)+.0015),y_,z+(0 if z<1 else (.60-y_)*.0)) for y_ in(.30,.55,.80,.93)],.0035,'matte',tint=(.004,.004,.004),seg=5)
        tube([(s*(wid(z)*.985+.002),.285,z) for z in(-.70,.0,.44,1.10)],.0035,'matte',tint=(.004,.004,.004),seg=5)
        for z in(.27,.96):cushion(.022,.026,.17,'boya',s*(wid(z)+.004),.765,z,r=.010,puff=(0,0,0),wr=0,cut=5,lm=0)
        cushion(.12,.115,.17,'boya',s*.955,.965,-.60,r=.045,puff=(0,0,.01),wr=0,cut=8,lm=0);quad([(s*(.90),.985,-.512),(s*1.005,.985,-.512),(s*1.005,1.06,-.512),(s*.90,1.06,-.512)][::int(s)],'chrome',tint=(1.7,1.7,1.7));tube([(s*.80,.955,-.62),(s*.92,.99,-.62)],.015,'boya',seg=8)
        # farlar ve stoplar
        with at(s*.60,.605,-1.985,s*.36):cushion(.30,.085,.20,'gloss',0,0,0,r=.035,puff=(0,0,.01),wr=0,cut=8,tint=(.5,.52,.54),lm=0);cbox(0,.062,-.103,.22,.010,.010,'far',bev=0);lathe([(0,0),(.034,0),(.030,-.012),(0,-.014)],'far',.055,.036,-.099,axis='z',seg=20);lathe([(0,0),(.030,0),(.028,-.012),(0,-.014)],'far',-.055,.036,-.099,axis='z',seg=20)
        with at(s*.62,.73,2.03,-s*.34):cushion(.30,.10,.14,'stop',0,0,0,r=.03,puff=(0,0,.008),wr=0,cut=8,lm=0)
        for a in(-.36,.60):# koltuklar
            with at(s*.36,.30,a):
                m,t=('leather',(.34,.36,.42));cushion(.50,.15,.50,m,0,0,0,r=.05,puff=(0,.015,.01),wr=.003,cut=12,tint=t,lm=0)
                with at(0,.12,.25,0,rx=.32):cushion(.48,.56,.12,m,0,0,0,r=.05,puff=(0,0,.015),wr=.003,cut=12,tint=t,lm=0);cushion(.26,.16,.09,m,0,.59,.0,r=.035,puff=(0,0,.01),wr=.002,cut=8,tint=t,lm=0)
        box(s*.70-.02,s*.70+.02,.40,.93,-.62,1.42,'matte',bev=.008,tint=(.05,.05,.054));cushion(.07,.05,.36,'leather',s*.655,.68,-.05,r=.02,puff=(0,0,0),wr=0,cut=6,tint=(.32,.34,.40),lm=0)
    box(-.70,.70,.24,.30,-.95,1.45,'matte',bev=0,tint=(.035,.035,.038));box(-.72,.72,.30,.80,1.36,1.44,'matte',bev=.01,tint=(.05,.05,.054));box(-.72,.72,.30,.86,-.98,-.90,'matte',bev=0,tint=(.03,.03,.03))
    cushion(1.42,.22,.42,'matte',0,.735,-.70,r=.06,puff=(0,.01,.01),wr=0,cut=14,tint=(.045,.046,.05),lm=0);box(-.70,.70,.795,.81,-.492,-.484,'chrome',bev=0);cushion(.36,.12,.16,'matte',-.36,.905,-.62,r=.04,puff=(0,.01,0),wr=0,cut=8,tint=(.03,.03,.033),lm=0)
    quad([(-.50,.905,-.535),(-.22,.905,-.535),(-.22,1.0,-.555),(-.50,1.0,-.555)],'gosterge',uv=((0,.5),(1,.5),(1,1),(0,1)));quad([(-.10,.86,-.484),(.16,.86,-.484),(.16,1.02,-.50),(-.10,1.02,-.50)],'gosterge',uv=((0,0),(1,0),(1,.5),(0,.5)));box(-.108,.168,.852,1.028,-.515,-.503,'gloss',bev=.004,tint=(.01,.01,.012))
    for x in(-.60,.24,.60):cbox(x,.86,-.488,.15,.045,.01,'black',bev=.003,tint=(.015,.015,.016))
    box(-.11,.11,.30,.50,-.55,.85,'matte',bev=.02,tint=(.04,.04,.043));tube([(0,.50,-.18),(0,.60,-.20)],.012,'chrome');cushion(.05,.07,.05,'leather',0,.59,-.20,r=.022,puff=(0,0,0),wr=0,cut=6,tint=(.2,.2,.22),lm=0)
    cushion(.22,.06,.03,'matte',0,1.285,-.13,r=.013,puff=(0,0,0),wr=0,cut=6,tint=(.02,.02,.02),lm=0);quad([(.10,1.292,-.112),(-.10,1.292,-.112),(-.10,1.338,-.112),(.10,1.338,-.112)][::-1],'chrome',tint=(1.7,1.7,1.7))
    # ızgara, tampon, plaka
    box(-.42,.42,.46,.60,-2.185,-2.12,'black',bev=.01,tint=(.012,.012,.013));[box(-.40,.40,.475+k*.026,.483+k*.026,-2.195,-2.18,'chrome',bev=0) for k in range(5)]
    box(-.62,.62,.24,.36,-2.17,-2.08,'matte',bev=.02,tint=(.03,.03,.03));box(-.66,.66,.26,.40,2.08,2.17,'matte',bev=.02,tint=(.03,.03,.03))
    for z,s in((-2.20,1),(2.185,-1)):
        with at(0,.40 if s>0 else .60,z,0 if s>0 else PI):cbox(0,0,0,.52,.115,.012,'gloss',bev=.003,tint=(.85,.85,.84));cbox(.238,.003,-.0062,.044,.109,.001,'gloss',bev=0,tint=(.02,.08,.45));text('33 HYL 010',.072,'matte',-.0,.032,-.0068,PI,dep=.001)
def street():
    r=random.Random(9)
    for v in range(5):
        with dyn(f'bina{v}',spawn=False):building(v,r)
    for v in range(2):
        with dyn(f'agac{v}',spawn=False):tree(v)
    with dyn('direk',spawn=False):tube([(0,0,0),(0,4.8,0),(0,5.5,-.25),(0,5.75,-1.3)],.055,'black',tint=(.10,.11,.12),taper=.6,seg=10);cushion(.16,.06,.5,'black',0,5.70,-1.45,r=.025,puff=(0,0,0),wr=0,cut=5,tint=(.12,.13,.14),lm=0);cbox(0,5.692,-1.45,.11,.006,.40,'far',bev=0)
def building(v,r):
    fl=(4,5,6,4,7)[v];w=(14,16,13,18,15)[v];d=12;h=3.6+fl*2.95;col=[(.62,.50,.36),(.66,.62,.54),(.58,.34,.24),(.68,.66,.62),(.50,.52,.50)][v];M_=lambda x0,x1,y0,y1,z0,z1,m,t=W3:box(x0,x1,y0,y1,z0,z1,m,bev=0,tint=t)
    M_(-w/2,w/2,3.4,h,0,d,'plaster',col);M_(-w/2,w/2,0,3.4,.5,d,'plaster',(.35,.34,.33));M_(-w/2-.3,w/2+.3,h,h+.3,-.3,d+.3,'plaster',(.42,.13,.07));M_(-w/2,w/2,3.3,3.55,-.15,.6,'plaster',(.7,.7,.68))
    n=3;sw=w/n;sg=[(.55,.05,.04),(.05,.20,.40),(.05,.30,.16),(.60,.35,.03),(.25,.08,.30),(.06,.06,.07)]
    for i in range(n):
        x=-w/2+sw*i;c=r.choice(sg);M_(x+.25,x+sw-.25,.35,2.55,.42,.52,'camdis' if 0 else 'camkoyu');M_(x+.15,x+sw-.15,2.6,3.2,.25,.52,'black',c)
        t=r.choice(['Market','Fırın','Kitabevi','Eczane','Manav','Terzi','Kırtasiye','Berber','Kasap','Tatlıcı','Çiçekçi','Lokanta']);text(t,.36,'krema',x+sw/2,2.76,.245,PI,dep=.01)
        for q in(x+.25,x+sw/2,x+sw-.25):M_(q-.04,q+.04,0,2.6,.38,.5,'black',BK)
        if r.random()<.6:
            for k in range(8):a=x+.2+k*(sw-.4)/8;quad([(a,2.62,.25),(a+(sw-.4)/8,2.62,.25),(a+(sw-.4)/8,2.25,-1.0),(a,2.25,-1.0)],'fabric',tint=[c,(.8,.8,.77)][k&1])
    nb=int(w/3.2);bw=w/nb
    for f in range(fl):
        for s in range(3):
            m=nb if s==0 else 3
            for i in range(m):
                y=3.6+f*2.95
                if s==0:x=-w/2+bw*(i+.5);B_=lambda u0,u1,y0,y1,o0,o1,mm,t=W3:M_(x+u0,x+u1,y0,y1,-o1,-o0,mm,t)
                else:
                    zz=d*(i+.5)/3;q=1 if s==1 else -1;B_=lambda u0,u1,y0,y1,o0,o1,mm,t=W3:M_(*sorted((q*(w/2+o0),q*(w/2+o1))),y0,y1,zz+u0,zz+u1,mm,t)
                bal=s==0 and i%3==v%3;ww=1.0 if bal else .70;y0,y1=(y+.05,y+2.35) if bal else (y+.9,y+2.35);B_(-ww-.07,ww+.07,y0-.07,y1+.07,0,.05,'gloss',(.75,.75,.73));B_(-ww,ww,y0,y1,.05,.06,'camkoyu');B_(-.03,.03,y0,y1,.06,.075,'gloss',(.75,.75,.73))
                if r.random()<.4:B_(-ww+.02,-ww*.2,y0+.02,y1-.02,.061,.063,'fabric',(.7,.66,.58))
                if bal:
                    B_(-1.35,1.35,y-.12,y+.02,0,1.15,'gloss',(.7,.7,.68));B_(-1.35,1.35,y+.95,y+1.0,1.10,1.15,'black',(.1,.1,.11))
                    for k in range(8):B_(-1.33+k*.38,-1.31+k*.38,y,y+.96,1.12,1.14,'black',(.1,.1,.11))
                elif s==0 and r.random()<.3:B_(ww+.1,ww+.8,y+.3,y+.85,0,.3,'gloss',(.7,.7,.68))
def tree(v):
    r=random.Random(20+v);H_=4.6+v*1.1;tube([(0,0,0),(.05,H_*.25,.04),(-.04,H_*.5,.02),(.03,H_*.8,-.03)],.13,'walnut',taper=.35,seg=9,tint=(1.5,1.3,1.1));C=[]
    for i in range(7):
        a=i*2.4+r.random();y=H_*(.38+.07*i);l=1.0+.5*r.random();e=(l*math.cos(a),y+.75+.3*r.random(),l*math.sin(a));tube([(0,y,0),(e[0]*.5,y+.28,e[2]*.5),e],.045,'walnut',taper=.35,seg=6,n=3,tint=(1.5,1.3,1.1));C.append(e)
    C+=[(0,H_*.95,0),(0,H_*1.08,.2)];bm=bmesh.new();U=bm.loops.layers.uv.new('UV');CL=bm.loops.layers.float_color.new('Col')
    for i in range(330):
        c=V(r.choice(C));d=V((r.gauss(0,1),r.gauss(0,.8),r.gauss(0,1))).normalized();p=c+d*(.15+.75*r.random()**.6);n=(d+V((r.gauss(0,.35),.5,r.gauss(0,.35)))).normalized();t=n.cross(V((r.random(),r.random(),r.random()))).normalized();b=n.cross(t);s=.36+.22*r.random();f=bm.faces.new([bm.verts.new(p+t*x*s+b*y*s) for x,y in((-1,-1),(1,-1),(1,1),(-1,1))]);k=.55+.55*max(0,min(1,(p.y-H_*.5)/(H_*.6)))+.12*r.random()
        for l,q in zip(f.loops,((0,0),(1,0),(1,1),(0,1))):l[U].uv=q;l[CL]=(k,k*1.02,k*.8,1)
    me=bpy.data.meshes.new('yaprak');bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials['dal']);obj('yaprak',me,0,0)
def cafechair():asset('dining_chair_02',yaw=PI,lm=0)
TBL=[(-2.8,4.6,2.2,.9),(-4.9,8.2,.8,.8),(2.6,3.6,.8,.8),(4.9,6.2,.8,.8)]
SEAT=[(-1.35,4.6,-PI/2),(-3.45,3.85,PI),(-2.15,3.85,PI),(-3.45,5.35,0),(-2.15,5.35,0),(-4.9,7.45,PI),(-4.9,8.95,0),(2.6,2.85,PI),(2.6,4.35,0),(4.9,5.45,PI),(4.9,6.95,0)]
def cafe():
    H_=3.6;S=lambda *a,**k:box(*a,**{'lm':1.,**k})
    S(-7,7,-.05,0,1,11,'parke',lm=1.8,skip='-x +x -y -z +z');S(-9,9,-.06,-.012,-5.2,1,'concrete',tint=(1.1,1.1,1.1),lm=1.,skip='-y')
    S(-7.25,-7,0,H_,.8,11.2,'tugla',bev=0,lm=1.5);S(7,7.25,0,H_,.8,11.2,'plaster',bev=0,tint=(.70,.67,.60),lm=1.4);S(-7.25,7.25,0,H_,11,11.25,'plaster',bev=0,tint=(.10,.17,.15),lm=1.4);S(-7.25,7.25,H_,H_+.35,.6,11.25,'plaster',bev=0,tint=(.10,.10,.105),lm=1.);S(-7.4,7.4,H_-.55,H_+.75,.62,.95,'wood',bev=.01,grain=0,tint=(.7,.65,.6),lm=1.)
    text('Muhabbet Kafe',.62,'yazi',0,H_-.32,.60,PI,dep=.05);text('muhabbet',.42,'ledwarm',-6.96,2.35,4.6,PI/2,dep=.02);text('bir tatlı, bir çay',.20,'ledwarm',-6.96,1.98,4.6,PI/2,dep=.015)
    for x in(-7,-4.67,-2.33,-1.05,1.05,2.33,4.67,7):S(x-.04,x+.04,0,H_-.5,.96,1.04,'black',tint=BK,lm=.5)
    for y in(0,2.35):
        for a,b in((-7,-1.05),(1.05,7)):S(a,b,y,y+.07,.96,1.04,'black',tint=BK,lm=.5)
    S(-1.05,1.05,2.35,2.42,.96,1.04,'black',tint=BK,lm=.5)
    for a,b in((-7,-4.67),(-4.67,-2.33),(-2.33,-1.05),(1.05,2.33),(2.33,4.67),(4.67,7)):quad([(a+.04,.07,1.0),(b-.04,.07,1.0),(b-.04,3.1,1.0),(a+.04,3.1,1.0)],'glassy')
    # tezgâh ve vitrin
    S(-1,6.4,0,1.02,8.9,9.5,'wood',bev=.006,tint=(.75,.68,.62),grain=0,lm=1.2);S(-1.06,6.46,1.02,1.07,8.84,9.56,'gloss',bev=.01,tint=(.62,.61,.58),lm=1.4,seg=3);[S(-1+.26*i,-.94+.26*i,.08,.96,8.875,8.9,'walnut',lm=.6) for i in range(29)]
    for x0,x1 in((.2,3.0),):
        S(x0,x1,1.07,1.10,8.95,9.45,'black',tint=BK,lm=.6);S(x0,x1,1.36,1.372,9.0,9.45,'gloss',bev=0,tint=(.6,.65,.65),lm=.6);S(x0,x1,1.66,1.69,8.95,9.45,'black',tint=BK,lm=.5);quad([(x0,1.10,8.95),(x1,1.10,8.95),(x1,1.66,8.95),(x0,1.66,8.95)],'glassy');[S(x-.015,x+.015,1.1,1.66,8.94,8.97,'black',tint=BK,lm=.3) for x in(x0,x1)];box(x0+.05,x1-.05,1.655,1.66,9.0,9.05,'lampday',bev=0,lm=0)
        for i in range(5):asset(['strawberry_chocolate_cake','carrot_cake','strawberry_chocolate_cake','carrot_cake','strawberry_chocolate_cake'][i],x=x0+.30+i*.54,y=1.10,z=9.2,yaw=i)
        for i in range(12):asset('croissant',x=x0+.22+i*.215,y=1.372,z=9.12+.16*(i&1),yaw=.4*i,sc=.8)
    # kahve makinesi, fincanlar, raf, menü
    with at(4.6,1.07,9.2,PI):
        cushion(.85,.42,.45,'steel',0,.05,0,r=.05,puff=(0,0,0),wr=0,cut=8,tint=(1.3,1.3,1.3),lm=0);cbox(0,.0,-.12,.8,.05,.5,'black',tint=BK,lm=0);[(cyl(x,.10,-.29,.03,.06,'black',tint=BK),tube([(x,.14,-.26),(x,.13,-.42)],.012,'black',tint=BK)) for x in(-.2,.2)]
        for i in range(10):cyl(-.36+.18*(i%5),.47+.0,-.08+.15*(i//5),.035,.05,'gloss',tint=(.8,.79,.76))
    for y in(1.75,2.25):
        S(3.6,6.6,y,y+.035,10.7,11,'walnut',grain=0,lm=1.)
        for i in range(12):
            q=3.8+i*.235;random.choice([lambda:asset('ceramic_vase_03',x=q,y=y+.035,z=10.84,sc=.5),lambda:cyl(q,y+.035,10.84,.05,.14,'gloss',tint=random.choice([(.55,.2,.05),(.1,.25,.2),(.75,.73,.68)])),lambda:cyl(q,y+.035,10.84,.045,.10,'krema'),lambda:asset('potted_plant_04',x=q,y=y+.035,z=10.84,sc=.6)])()
    quad([(3.0,1.55,10.985),(-1.0,1.55,10.985),(-1.0,3.0,10.985),(3.0,3.0,10.985)],'menu');S(-1.05,3.05,1.50,3.05,10.99,11.0,'black',bev=0,tint=BK,lm=.3)
    for x,z,w,d in TBL:
        S(x-w/2,x+w/2,.72,.76,z-d/2,z+d/2,'wood',bev=.012,grain=0,lm=2.4,seg=3)
        for px in((-w/2+.35,w/2-.35) if w>1 else (0,)):S(x+px-.035,x+px+.035,.02,.72,z-.035,z+.035,'black',tint=BK,lm=.5);S(x+px-.25,x+px+.25,0,.022,z-.25,z+.25,'black',tint=BK,lm=.6)
        if w<1:asset('potted_plant_04',x=x,y=.76,z=z,sc=.5)
        asset('modern_ceiling_lamp_01',x=x,y=2.25,z=z,sc=1.25,lm=0) if w<1 else [asset('modern_ceiling_lamp_01',x=x+q,y=2.25,z=z,sc=1.25) for q in(-.6,.6)]
        for q in((0,) if w<1 else(-.6,.6)):lathe([(0,2.30),(.10,2.32),(.13,2.40),(0,2.46)],'lampkafe',x+q,0,z,seg=20)
    for x,z,a in SEAT:
        with at(x,0,z,-a):cafechair()
    for x,z in((-6.3,1.7),(6.3,1.7),(6.3,10.3)):
        plantbig(x,z,'d',1.0,1.0,yaw=x)
    asset('potted_plant_02',x=-6.3,z=10.2,sc=1.2)
    for i in range(3):quad([(-6.985,1.3,6.2+i*1.3),(-6.985,1.3,7.2+i*1.3),(-6.985,2.0,7.2+i*1.3),(-6.985,2.0,6.2+i*1.3)],['scr_campus','scr_tv','scr_campus'][i] if 0 else 'scr_campus',lm=.6)
    for x in(-6,-3.4,3.4,6):asset('planter_box_01',x=x,z=.2,sc=1.0);asset('calathea_orbifolia_01',['calathea_orbifolia_01_a'],x=x,y=.34,z=.2,sc=.9,yaw=x)
def garden():
    # bahçe parçaları: masa, ışık direği, tabela
    with dyn('piknik',spawn=False):asset('wooden_picnic_table')
    with dyn('saksib',spawn=False):asset('planter_box_01',sc=1.2);asset('calathea_orbifolia_01',['calathea_orbifolia_01_a'],y=.42,sc=1.2)
def playobjs():
    with dyn('araba',spawn=False):car()
    with dyn('teker',spawn=False):wheel()
    with dyn('direksiyon',spawn=False):
        tube([(.185*math.cos(a),.185*math.sin(a),0) for a in np.linspace(0,2*PI,19)[:-1]],.0155,'leather',closed=True,n=3,seg=12,tint=(.14,.15,.17));cushion(.13,.10,.05,'matte',0,-.055,-.02,r=.02,puff=(0,0,.006),wr=0,cut=8,tint=(.03,.03,.033),lm=0)
        for a in(0,PI,-PI/2):tube([(.05*math.cos(a),.05*math.sin(a),-.015),(.178*math.cos(a),.178*math.sin(a),0)],.014,'matte',flat=.6,tint=(.05,.05,.054),seg=8)
    desserts();street();garden()
def buildplay():
    pmats();playobjs()
    with at(KX,KY,KZ):cafe()
    g=box(KX-60,KX+60,KY-.4,KY-.08,-60,60,'matte',bev=0,tint=(.20,.20,.19));g['aux']=1
