# 5. kat: Ofis 1 (x 0..7) ve Sosyal Medya (x -7..0), z 0..6
from kit import *
random.seed(5);H=3.;PI=math.pi
W3=(1,1,1);BK=(.022,.022,.025);WARM=(1,.80,.55)
def mats():
    mat('plaster',**{**tx('painted_plaster_wall'),'d':PH+'/t/duvar_d.png'},col=(1.15,1.15,1.15),tile=2.2,nstr=.7)
    mat('concrete',**{**tx('concrete_wall_008'),'d':PH+'/t/beton_d.png'},col=(1,1,1),tile=2.6,nstr=1.,rmul=.9)
    mat('leather',**{**tx('brown_leather'),'d':PH+'/t/deri_d.png'},col=(1,1,1),tile=.48,nstr=.7,rmul=.85);mat('kitap',d=PH+'/scr/kitap.png',rough=.55)
    mat('wood',**tx('oak_wood_planks'),col=(.60,.62,.66),tile=1.5,nstr=.6,rmul=.85)
    mat('walnut',**tx('fine_grained_wood'),col=(1.9,1.55,1.25),tile=.9,nstr=.5)
    mat('fabric',**tx('poly_wool_herringbone'),col=(1.5,1.5,1.52),tile=.32,nstr=1.)
    mat('knit',**{**tx('knitted_fleece'),'d':PH+'/t/orgu_d.png'},col=(1,1,1),tile=.35)
    mat('carpet',d=PH+'/t/carpet_d.png',nor=PH+'/t/carpet_n.png',r=None,rough=.96,tile=.5,spec=.15)
    mat('black',col=W3,rough=.42,spec=.5);mat('matte',col=W3,rough=.8);mat('gloss',col=W3,rough=.16);mat('steel',col=(.55,.55,.57),rough=.32,metal=1);mat('chrome',col=(.42,.42,.44),rough=.22,metal=1)
    mat('glassy',col=(.9,.95,.95),rough=.03,glass=1);mat('tea',col=(.42,.045,.008),rough=.05)
    mat('lampday',col=(1,.95,.88),emit=16.);mat('ledwarm',col=(1,.66,.30),emit=5.);mat('lampofis',col=(1,.94,.86),emit=42.);mat('ledcool',col=(.55,.75,1),emit=3.);mat('ledneon',col=(1,.30,.05),emit=5.)
    for s in('edit','grade','tube','board','campus','tv'):mat('scr_'+s,d=f'{PH}/scr/{s}.jpg',col=W3,rough=.2,emit=0 if s in('board','campus') else 1.4)
def hexfloor(x0,x1,z0,z1,orange):
    """karo halı: altıgenler üç eşkenar dörtgene bölünür, her parçanın dokuma yönü ve tonu farklı"""
    bm=bmesh.new();uv=bm.loops.layers.uv.new('UV');cl=bm.loops.layers.float_color.new('Col');R=.62;dx=R*math.sqrt(3)
    for j in range(-1,int((z1-z0)/(1.5*R))+3):
        for i in range(-1,int((x1-x0)/dx)+3):
            cx=x0+(i+(j&1)*.5)*dx;cz=z0+j*1.5*R;P=[V((cx+R*math.sin(k*PI/3),0,cz+R*math.cos(k*PI/3))) for k in range(6)];c=V((cx,0,cz))
            for k in range(3):
                q=[c,P[2*k],P[(2*k+1)%6],P[(2*k+2)%6]];m=sum(q,V())/4;g=m+V((noise.noise(m*3)*.0,0,0));o=orange(m.x,m.z)
                h=random.random()
                if o:t=random.choice([(.52,.050,.010),(.60,.115,.016),(.62,.17,.028),(.42,.032,.010)])
                else:b=random.choice([.075,.11,.17,.09,.135]);t=(b*.95,b*1.0,b*1.12)
                f=bm.faces.new([bm.verts.new(p) for p in q[::-1]]);a=k*PI*2/3+PI/6+(PI/2 if h>.72 else 0);ca,sa=math.cos(a),math.sin(a);of=(random.random(),random.random())
                for l in f.loops:p=l.vert.co-c;l[uv].uv=((p.x*ca+p.z*sa)/.5+of[0],(-p.x*sa+p.z*ca)/.5+of[1]);l[cl]=(*t,1)
    for co,no in(((x0,0,0),(-1,0,0)),((x1,0,0),(1,0,0)),((0,0,z0),(0,0,-1)),((0,0,z1),(0,0,1))):bmesh.ops.bisect_plane(bm,geom=bm.verts[:]+bm.edges[:]+bm.faces[:],plane_co=co,plane_no=no,clear_outer=True)
    bm.normal_update()
    for f in bm.faces:
        if f.normal.y<0:f.normal_flip()
    me=bpy.data.meshes.new('floor');bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials['carpet']);return obj('floor',me,2.2,0)
WINS=[(.9,3.1),(3.9,6.1)]
def wallz(x0,x1,z,s,wins,doors,m,tint):
    """z sabit duvar, iç yüz s yönüne bakar; pencere ve kapı boşluklu"""
    z0,z1=(z-.25,z) if s>0 else (z,z+.15);X=sorted({x0,x1,*sum(map(list,wins),[]),*sum(map(list,doors),[])})
    for a,b in zip(X,X[1:]):
        w=any(p[0]<=a and b<=p[1] for p in wins);d=any(p[0]<=a and b<=p[1] for p in doors)
        for y0,y1 in([(0,.9),(2.6,H)] if w else [(2.15,H)] if d else [(0,H)]):box(a,b,y0,y1,z0,z1,m,bev=0,tint=tint,lm=1.6)
def window(a,b,blind):
    f=dict(tint=(.05,.052,.056),lm=.5)
    for x0,x1,y0,y1 in((a,b,.9,.955),(a,b,2.545,2.6),(a,a+.055,.955,2.545),(b-.055,b,.955,2.545),((a+b)/2-.032,(a+b)/2+.032,.955,2.545)):box(x0,x1,y0,y1,-.13,-.06,'black',bev=.006,**f)
    for q in(a+.055,(a+b)/2+.032):
        for y in(.955,2.533):box(q,q+(b-a)/2-.087,y,y+.012,-.115,-.075,'matte',bev=.002,tint=(.01,.01,.01),lm=0)
    cbox((a+b)/2+.055,1.55,-.052,.022,.13,.018,'steel',bev=.004,lm=0);tube([(((a+b)/2+.055),1.62,-.045),((a+b)/2+.055,1.62,-.012),((a+b)/2+.055,1.52,-.008)],.008,'steel',seg=8)
    cbox((a+b)/2,.862,.045,b-a+.18,.038,.34,'gloss',bev=.008,tint=(.80,.80,.78),lm=1.6,seg=3)
    if blind=='roll':
        cbox((a+b)/2,2.60,.055,b-a+.16,.075,.085,'black',bev=.014,tint=(.62,.61,.58),lm=.6)
        bm=bmesh.new();n=10;w=b-a+.10;P=[[bm.verts.new((a-.05+w*i/12,2.61-.50*j/n,.06+.0025*math.sin(i*1.1+j*.4))) for i in range(13)] for j in range(n+1)]
        for j in range(n):
            for i in range(12):bm.faces.new((P[j][i],P[j+1][i],P[j+1][i+1],P[j][i+1]))
        o=fin(bm,'blind','fabric',(1.25,1.2,1.1),1.);q=o.modifiers.new('s','SOLIDIFY');q.thickness=.003
        cbox((a+b)/2,2.098,.06,w,.022,.016,'black',bev=.005,tint=(.62,.61,.58),lm=.4)
        P=[(b+.085,2.6,.06),(b+.085,1.3,.06),(b+.092,1.26,.06),(b+.10,1.3,.06),(b+.10,2.6,.06)];tube(P,.0025,'matte',tint=(.7,.7,.68),seg=6,n=2)
    else:
        cbox((a+b)/2,2.59,.055,b-a+.12,.055,.06,'black',bev=.006,tint=(.5,.5,.5),lm=.5)
        for i in range(17):
            with at((a+b)/2,2.565-i*.0285,.055,rx=.55):box(-(b-a)/2-.04,(b-a)/2+.04,0,.0016,-.017,.017,'steel',bev=0,tint=(1.25,1.25,1.25),lm=.5)
        for q in(.18,.5,.82):
            for s in(-.018,.018):box(a+(b-a)*q-.001,a+(b-a)*q+.001,2.08,2.58,.055+s-.0006,.055+s+.0006,'matte',bev=0,tint=(.6,.6,.6))
        cbox((a+b)/2,2.065,.055,b-a+.08,.02,.03,'black',bev=.004,tint=(.5,.5,.5),lm=.4)
def radiator(x,w=1.5):
    c=(.74,.74,.72);n=int(w/.045)
    for zz in(.045,.115):
        bm=bmesh.new();P=[]
        for i in range(n*6+1):t=i/6;d=.0045*max(-1,min(1,2.2*math.cos(2*PI*t)));P.append([bm.verts.new((x-w/2+w*i/(n*6),y,zz+d*(1 if zz>.08 else -1))) for y in(.153,.25,.45,.62,.733)])
        for a,b in zip(P,P[1:]):
            for q in range(4):bm.faces.new((a[q],b[q],b[q+1],a[q+1]) if zz>.08 else (a[q],a[q+1],b[q+1],b[q]))
        bm.normal_update();up=1 if zz>.08 else -1
        if sum(f.normal.z for f in bm.faces)*up<0:bmesh.ops.reverse_faces(bm,faces=bm.faces)
        fin(bm,'rad','gloss',c,0,smooth=50)
    for y in(.13,.735):cbox(x,y,.08,w+.01,.022,.095,'gloss',bev=.006,tint=c,lm=.7)
    for s in(-1,1):cbox(x+s*(w/2+.004),.13,.08,.012,.625,.09,'gloss',bev=.004,tint=c,lm=.6)
    for i in range(int(w/.04)):cbox(x-w/2+.03+i*.04,.7575,.08,.022,.001,.06,'matte',bev=0,tint=(.08,.08,.08))
    lathe([(0,0),(.011,0),(.011,.05),(.02,.052),(.022,.11),(.016,.118),(0,.118)],'gloss',x+w/2,.68,.08,tint=(.8,.8,.8),axis='x');tube([(x+w/2+.03,.17,.08),(x+w/2+.06,.16,.08),(x+w/2+.06,.05,.08),(x+w/2+.06,-.01,.08)],.009,'gloss',tint=c)
def door(a,z,s):
    """kapı kasası; kayar cam kanadı oyun çizer"""
    zc=z+.075
    for x0,x1,y0,y1 in((a-.06,a,0,2.21),(a+1,a+1.06,0,2.21),(a,a+1,2.15,2.21)):box(x0,x1,y0,y1,z-.022,z+.172,'black',bev=.005,tint=BK,lm=.6)
def skirt(x0,x1,z,s):box(x0,x1,0,.085,min(z,z+.014*s),max(z,z+.014*s),'black',bev=.003,tint=(.045,.046,.05),lm=.7)
def outlet(x,y,z,yaw):
    with at(x,y,z,yaw):
        cbox(0,0,.004,.082,.082,.009,'gloss',bev=.003,tint=(.8,.8,.78));lathe([(0,.004),(.019,.004),(.021,.0105),(.023,.0105),(.023,.006)],'gloss',0,.041,0,axis='z',tint=(.74,.74,.72),seg=24)
def desk(w,d,lm=1.4):
    bm=box(-w/2,w/2,.705,.75,-d/2,d/2,'wood',bev=.004,grain=0,lm=lm*1.4,seg=3)
    for s in(-1,1):
        x=s*(w/2-.09)
        for q in((x-.03,x+.03,0,.03,-d/2+.05,d/2-.05),(x-.03,x+.03,.675,.705,-d/2+.05,d/2-.05),(x-.03,x+.03,.03,.675,-d/2+.05,-d/2+.08),(x-.03,x+.03,.03,.675,d/2-.08,d/2-.05)):box(*q,'black',bev=.003,tint=BK,lm=.6)
    box(-w/2+.12,w/2-.12,.63,.70,-.02,.02,'black',bev=.003,tint=BK,lm=.4);cbox(0,.60,-d/2+.16,w*.6,.012,.11,'black',tint=BK,lm=.3)
def monitor(scr,w=.60,h=.345,curve=0,y=.75,dz=0):
    """ekran +z yönüne bakar"""
    k=dict(tint=(.018,.018,.02));cy=y+.125
    N=16 if curve else 1
    def z(u):return -curve*(1-(2*u-1)**2)
    def grid(x0,x1,y0,y1,o,m,uvs=None,flip=False,lm=0):
        bm=bmesh.new();L=bm.loops.layers.uv.new('UV') if uvs else None;P=[[bm.verts.new((x0+(x1-x0)*i/N,yy,z((x0+(x1-x0)*i/N+w/2)/w)+o)) for yy in(y0,y1)] for i in range(N+1)]
        for i in range(N):
            f=bm.faces.new((P[i][0],P[i+1][0],P[i+1][1],P[i][1]))
            if uvs:
                for l,(u,v) in zip(f.loops,((i/N,0),((i+1)/N,0),((i+1)/N,1),(i/N,1))):l[L].uv=(u,v)
            if flip:f.normal_flip()
        me=bpy.data.meshes.new('scr');bm.normal_update();bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials[m])
        if not uvs:boxuv(me,1)
        paint(me,W3 if uvs else k['tint']);return obj('scr',me,lm,30)
    b=.007;grid(-w/2+b,w/2-b,cy+.014,cy+h-b,.0122+dz,scr,True);o=grid(-w/2,w/2,cy,cy+h,.012+dz,'black');q=o.modifiers.new('s','SOLIDIFY');q.thickness=.014;q.offset=-1
    cushion(w*.62,h*.62,.036,'black',0,cy+h*.19,-curve-.022+dz,r=.016,puff=(0,0,.006),wr=0,cut=6,lm=0,**k)
    cbox(0,cy+h*.30,-curve*.8-.045+dz,.075,.075,.03,'black',bev=.006,**k,lm=0);box(-.022,.022,y+.01,cy+h*.52,-curve*.8-.074+dz,-curve*.8-.056+dz,'black',bev=.004,**k,lm=.4);cbox(0,y,-curve*.8-.03+dz,.25,.012,.19,'black',bev=.005,seg=3,**k,lm=1.)
    tube([(0,y+.10,-curve*.8-.08+dz),(.03,y+.02,-.12+dz),(.04,y+.004,-.2+dz),(.05,y+.004,-.30+dz)],.003,'matte',tint=(.02,.02,.02),seg=6)
def keyboard(rgb=False,w=.43):
    d=.125;cbox(0,0,0,w,.010,d,'black',bev=.004,tint=(.03,.03,.034),lm=.6)
    R=[(15,[1]*13+[2]),(15,[1.5]+[1]*12+[1.5]),(15,[1.75]+[1]*11+[2.25]),(15,[2.25]+[1]*10+[2.75]),(15,[1.25,1.25,1.25,6.25,1.25,1.25,1.25,1.25])]
    U=(w-.075)/15 if w<.4 else (w-.115)/15;z=-d/2+.013;x0=-w/2+.008;bm=bmesh.new();K=[]
    def key(x,z,a,b):
        v=[bm.verts.new((x+px*(a/2-(.0032 if y else .0012)),.010+y,z+pz*(b/2-(.0032 if y else .0012)))) for y in(0,.0072) for px,pz in((-1,-1),(1,-1),(1,1),(-1,1))];bm.faces.new((v[7],v[6],v[5],v[4]))
        for i in range(4):j=(i+1)%4;bm.faces.new((v[i],v[i+4],v[j+4],v[j]))
    for i in range(16):key(x0+U*(i*.94+.5),z,U*.9,U*.75)
    for r,(n,ks) in enumerate(R):
        x=x0
        for k in ks:key(x+k*U/2,z+.022+r*.0192,k*U,.0192);x+=k*U
    if w>=.4:
        for r in range(5):
            for i in range(4):key(x0+15*U+.016+i*U*1.02+U/2,z+.022+r*.0192,U,.0192)
    bmesh.ops.recalc_face_normals(bm,faces=bm.faces);fin(bm,'keys','black',(.028,.028,.031),0,smooth=20)
def mouse(x,z,y=0):
    bm=bmesh.new();bmesh.ops.create_uvsphere(bm,u_segments=28,v_segments=16,radius=1)
    for v in bm.verts:
        c=v.co;yy=max(c.z,-.12);v.co=V((x+c.x*.031*(1-.10*math.cos(c.y*2)),y+.004+(yy+.12)*.031*(1-.25*c.y),z-c.y*.055))
    fin(bm,'mouse','black',(.03,.03,.033),0,smooth=60);cbox(x,y+.031,z-.028,.006,.006,.016,'matte',bev=.002,tint=(.09,.09,.09))
def pad(x,z,w,d,y=.75,tint=(.028,.028,.031)):cbox(x,y,z,w,.003,d,'matte',bev=.0012,tint=tint,lm=1.4)
def mug(x,y,z,c,yaw=0):
    with at(x,y,z,yaw):
        lathe([(0,0),(.034,0),(.039,.004),(.041,.09),(.040,.094),(.0375,.092),(.036,.012),(0,.010)],'gloss',tint=c);tube([(.038,.075,0),(.062,.074,0),(.070,.05,0),(.060,.024,0),(.038,.022,0)],.0052,'gloss',tint=c,flat=1.4);lathe([(0,.074),(.0372,.074)],'tea',tint=(.12,.5,1))
def tea(x,y,z):
    with at(x,y,z,random.random()*6):
        lathe([(0,0),(.028,0),(.032,.003),(.050,.009),(.056,.014),(.055,.0155),(.048,.011),(.030,.006),(0,.005)],'gloss',tint=(.85,.84,.80));lathe([(.0535,.0142),(.0558,.0148)],'steel',tint=(1.4,1.0,.4))
        lathe([(0,.006),(.020,.006),(.0225,.010),(.0245,.028),(.0200,.050),(.0215,.066),(.0265,.086),(.0258,.0862),(.0205,.066),(.0190,.050),(.0232,.028),(.021,.013),(0,.012)],'glassy',seg=36);lathe([(0,.0125),(.0208,.0135),(.0230,.028),(.0188,.050),(.0203,.066),(.0236,.077),(0,.077)],'tea',seg=36)
        tube([(.030,.020,.022),(.0,.0165,.034),(-.03,.016,.036),(-.046,.017,.034)],.0016,'chrome',flat=.6,seg=8);cushion(.022,.004,.014,'chrome',.038,.0215,.019,r=.0019,puff=(0,.001,0),wr=0,cut=4,lm=0)
        for i in range(2):cbox(-.028+.016*i,.013,-.030+.006*i,.013,.011,.013,'matte',bev=.0015,tint=(.92,.91,.88))
def phone(x,z,yaw=0,y=.75):
    with at(x,y,z,yaw):cbox(0,0,0,.074,.008,.155,'gloss',bev=.0035,seg=3,tint=(.012,.012,.014));cbox(0,.0078,0,.068,.0006,.149,'gloss',bev=0,tint=(.006,.007,.009));cbox(-.022,-.0012,-.055,.022,.002,.03,'black',bev=.001,tint=(.03,.03,.03))
def headset(x,z,yaw,y=.75):
    with at(x,y,z,yaw):
        with at(0,.018,0,0,rx=PI/2):
            tube([(-.075,0,0),(-.082,.06,0),(-.06,.13,0),(0,.16,0),(.06,.13,0),(.082,.06,0),(.075,0,0)],.0055,'black',flat=2.2,tint=(.02,.02,.022),seg=12);tube([(-.05,.128,0),(0,.150,0),(.05,.128,0)],.011,'leather',flat=1.5,tint=(.06,.05,.05),seg=12)
            for s in(-1,1):
                with at(s*.078,-.01,0,s*.15,rz=PI/2):
                    lathe([(0,-.014),(.034,-.014),(.040,-.008),(.040,.008),(.036,.012),(0,.012)],'black',tint=(.025,.025,.028));P=[(.030*math.cos(a),s*.017,.036*math.sin(a)) for a in np.linspace(0,2*PI,14)[:-1]];tube(P,.011,'leather',closed=True,tint=(.05,.045,.045),n=3)
def meshchair():
    """fileli yönetici koltuğu, -z yönüne bakar; oturma 0.47"""
    star(.33,'chrome');seat(.52,.50,.455,'black' if 0 else 'knit',(.55,.55,.58))
    def B(u,v):# sırt yüzeyi
        y=.60+.56*v;z=.245+.075*v+.045*math.sin(v*PI*1.05-.45)-.055*(2*u-1)**2*(1-.3*v);w=.245-.035*v**2;return V(((2*u-1)*w,y,z))
    bm=bmesh.new();N=14;Q=[[bm.verts.new(B(.03+.94*i/N,.03+.94*j/N)) for i in range(N+1)] for j in range(N+1)]
    for j in range(N):
        for i in range(N):bm.faces.new((Q[j][i],Q[j][i+1],Q[j+1][i+1],Q[j+1][i]))
    o=fin(bm,'mesh','knit',(.30,.30,.32),.8,smooth=80);o.modifiers.new('s','SOLIDIFY').thickness=.004
    P=[B(u,0) for u in(.12,.5,.88)]+[B(1,v) for v in(.12,.5,.88)]+[B(u,1) for u in(.88,.5,.12)]+[B(0,v) for v in(.88,.5,.12)];tube(P,.0135,'black',closed=True,n=8,tint=(.03,.03,.033),flat=1.25,seg=12,lm=.5)
    for s in(-1,1):tube([(s*.05,.42,.18),(s*.06,.47,.31),(s*.085,.62,.335),(s*.11,.80,.335)],.013,'black',tint=(.03,.03,.033),flat=1.5,seg=12)
    tube([B(.02,.33)+V((0,0,.006)),B(.5,.33)+V((0,0,.012)),B(.98,.33)+V((0,0,.006))],.018,'black',tint=(.03,.03,.033),flat=.6,seg=12)
    arms((.03,.03,.033))
def arms(c):
    for s in(-1,1):
        tube([(s*.15,.435,.05),(s*.27,.43,.05),(s*.305,.47,.05),(s*.305,.62,.03)],.014,'black',tint=c,flat=1.7,seg=12,lm=.3);cushion(.085,.028,.27,'black',s*.305,.63,-.01,r=.013,puff=(0,.003,0),wr=0,cut=6,tint=c,lm=.6)
def star(R,m,tc=(1,1,1)):
    for i in range(5):
        a=i*2*PI/5+.3;c,s=math.cos(a),math.sin(a);tube([(c*.03,.115,s*.03),(c*R*.45,.10,s*R*.45),(c*R*.8,.078,s*R*.8),(c*R,.072,s*R)],.023,m,tint=tc,flat=.7,taper=.62,seg=14)
        with at(c*R,0,s*R,a*1.7):
            for q in(-1,1):lathe([(0,-.009),(.020,-.009),(.026,-.006),(.026,.006),(.020,.009),(0,.009)],'black',q*.014,.026,0,axis='x',tint=(.03,.03,.032),seg=24)
            tube([(0,.052,-.026),(0,.058,0),(0,.045,.024)],.013,'black',tint=(.03,.03,.032),flat=1.6,seg=10);cyl(0,.05,0,.007,.03,'steel')
    lathe([(0,.075),(.036,.075),(.040,.09),(.036,.135),(.028,.145),(.028,.26),(.019,.262),(.019,.40),(0,.40)],'black',tint=(.03,.03,.033));lathe([(.0192,.262),(.0192,.40)],'chrome');cbox(0,.385,.02,.20,.045,.26,'black',bev=.012,tint=(.03,.03,.033));tube([(.09,.405,-.02),(.2,.40,-.03),(.27,.395,-.03)],.006,'steel');cushion(.05,.012,.022,'black',.27,.389,-.03,r=.005,puff=(0,0,0),wr=0,cut=3,tint=(.03,.03,.03),lm=0)
def seat(w,d,y,m,c):cushion(w,.085,d,m,0,y-.045,0,r=.036,puff=(0,.012,0),wr=.0025,cut=14,tint=c,lm=1.2,bend=lambda p:p+V((0,-.55*max(0,-p.z-.13)**2*2.2,0)))
def taskchair(c):
    """kumaş ofis koltuğu"""
    star(.31,'black',(.03,.03,.033));seat(.50,.49,.455,'fabric',c)
    with at(0,.58,.255,0,rx=.10):cushion(.47,.60,.075,'fabric',0,0,0,r=.034,puff=(0,0,.012),wr=.0025,cut=16,tint=c,lm=1.2,bend=lambda p:p+V((0,0,-.45*p.x**2-.10*math.sin((p.y+.3)*4))))
    box(-.035,.035,.40,.80,.300,.322,'black',bev=.006,tint=(.03,.03,.033));box(-.035,.035,.39,.41,.10,.32,'black',bev=.006,tint=(.03,.03,.033));arms((.05,.05,.054))
def sofa(w,m,c,n=3,D=.88,arm=.19,leg='walnut'):
    """alçak deri koltuk, -z yönüne bakar"""
    cushion(w-.04,.21,D-.06,m,0,.10,.02,r=.03,puff=(0,0,.004),wr=.003,tint=c,lm=1.)
    cw=(w-2*arm)/n
    for i in range(n):
        x=-w/2+arm+cw*(i+.5);cushion(cw-.006,.17,D-.24,m,x,.285,-.105,r=.05,puff=(0,.030,.014),wr=.0065,cut=22,tint=c,lm=1.7)
        with at(x,.42,.235,0,rx=.20):cushion(cw-.012,.44,.20,m,0,0,0,r=.075,puff=(.004,.014,.045),wr=.0085,cut=22,tint=c,lm=1.5)
    for s in(-1,1):cushion(arm,.53,D-.02,m,s*(w/2-arm/2),.10,0,r=.05,puff=(.012,.014,.010),wr=.0055,cut=22,tint=c,lm=1.4)
    cushion(w-.03,.66,.15,m,0,.10,D/2-.085,r=.05,puff=(0,.008,.012),wr=.006,cut=22,tint=c,lm=1.1)
    for a in(-1,1):
        for b in(-1,1):lathe([(0,0),(.018,0),(.026,.10),(0,.10)],leg,a*(w/2-.12),0,b*(D/2-.12),seg=20)
def shelf(w,rows,seed,items):
    rnd=random.Random(seed);d=.30;rh=.36;h=rows*rh+.10
    for s in(-1,1):
        for zz in(-d/2+.015,d/2-.015):cbox(s*(w/2),0,zz,.03,h,.03,'black',bev=.003,tint=BK,lm=.5)
    nm=max(0,round(w/1.7)-1)
    for k in range(nm):cbox(-w/2+w*(k+1)/(nm+1),0,d/2-.015,.03,h,.03,'black',bev=.003,tint=BK,lm=.4)
    for r in range(rows+1):cbox(0,.05+r*rh,0,w-.03,.028,d,'walnut',bev=.003,lm=1.1,grain=0)
    for r in range(rows):
        y=.078+r*rh;x=-w/2+.05
        while x<w/2-.12:
            t=rnd.random()
            if t<.62:
                n=rnd.randint(5,12);kul=rnd.random()<.5;c=0 if kul else rnd.randrange(4,32);hh=rnd.uniform(.20,.255);same=kul or rnd.random()<.35
                for q in range(n):
                    bw=.034 if kul else rnd.uniform(.016,.042);cc=q%4 if kul else (c if same else rnd.randrange(4,32));bh=hh if same else rnd.uniform(.185,.265);bd=.165 if same else rnd.uniform(.13,.19)
                    if x+bw>w/2-.05:break
                    with at(x+bw/2,y,-d/2+.035+bd/2+rnd.random()*.006):book(bw,bh,bd,cc)
                    x+=bw+.0012
                x+=.03+rnd.random()*.1
            elif t<.72 and x<w/2-.3:asset('ceramic_vase_03',x=x+.09,y=y,z=0,sc=.62,yaw=rnd.random()*6);x+=.24
            elif t<.82 and x<w/2-.3:asset('potted_plant_04',x=x+.1,y=y,z=0,sc=.95,yaw=rnd.random()*6);x+=.26
            elif t<.90 and x<w/2-.3:asset('standing_picture_frame_01',x=x+.1,y=y,z=.02,yaw=PI/2,sc=1.);x+=.26
            else:x+=.16
def book(w,h,d,c):
    """kendi kitabımız: sırt -z yönünde, kapak, sayfa bloğu; tek dokudan (kitap.png)"""
    bm=bmesh.new();U=bm.loops.layers.uv.new('UV')
    def f(P,uv):
        g=bm.faces.new([bm.verts.new(p) for p in P])
        for l,t in zip(g.loops,uv):l[U].uv=t
    def bx(a,b,uv):
        x0,y0,z0=a;x1,y1,z1=b
        for q in(((x0,y0,z0),(x0,y1,z0),(x1,y1,z0),(x1,y0,z0)),((x1,y0,z1),(x1,y1,z1),(x0,y1,z1),(x0,y0,z1)),((x0,y0,z1),(x0,y1,z1),(x0,y1,z0),(x0,y0,z0)),((x1,y0,z0),(x1,y1,z0),(x1,y1,z1),(x1,y0,z1)),((x0,y1,z0),(x0,y1,z1),(x1,y1,z1),(x1,y1,z0)),((x0,y0,z1),(x0,y0,z0),(x1,y0,z0),(x1,y0,z1))):f(q,uv(q))
    cu=((c*64+32)/2048,1-1600/2048);cv=lambda q:[cu]*4;pg=lambda q:[(.05+p[0]*6+p[2]*2+.4,.02+.12*(p[1]/h)) for p in q];t=.0028
    bx((-w/2,0,-d/2+.004),(-w/2+t,h,d/2),cv);bx((w/2-t,0,-d/2+.004),(w/2,h,d/2),cv);bx((-w/2+t,.004,-d/2+.004),(w/2-t,h-.004,d/2-.005),pg)
    n=6;x0=(c%16)*128/2048;y0=1-(c//16)*768/2048;S=[(-w/2+w*i/n,-d/2+.004-.0055*math.sin(PI*i/n)) for i in range(n+1)]
    for i in range(n):
        (a,za),(b,zb)=S[i],S[i+1];ua,ub=x0+.0625*(1-i/n),x0+.0625*(1-(i+1)/n);f([(a,0,za),(a,h,za),(b,h,zb),(b,0,zb)],[(ua,y0-.375),(ua,y0),(ub,y0),(ub,y0-.375)]);f([(a,h,za),(a,h,-d/2+.006),(b,h,-d/2+.006),(b,h,zb)],[cu]*4)
    me=bpy.data.meshes.new('book');bm.normal_update();bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials['kitap']);paint(me,W3);return obj('book',me,0,30)
def loadbooks():pass
def tripod(h,cam=True):
    for i in range(3):
        a=i*2*PI/3+.4;c,s=math.cos(a),math.sin(a);P=lambda r,y:V((c*r,y,s*r))
        tube([P(.05,h*.92),P(.05+.38*.55,h*.42)],.013,'black',curve=False,tint=BK);tube([P(.05+.38*.5,h*.46),P(.44,.02)],.009,'black',curve=False,tint=(.05,.05,.055));cyl(c*.44,0,s*.44,.016,.028,'matte',tint=(.02,.02,.02),seg=14);tube([P(.02,h*.5),P(.05+.38*.52,h*.44)],.006,'black',curve=False,tint=BK);cyl(c*.255,h*.42,s*.255,.018,.04,'black',tint=(.05,.05,.055),seg=14)
    cyl(0,h*.46,0,.014,h*.54,'black',tint=(.05,.05,.055));cyl(0,h*.88,0,.052,.05,'black',tint=BK);cyl(0,h,0,.034,.05,'black',tint=BK);cbox(0,h+.05,0,.05,.025,.10,'black',bev=.004,tint=BK);tube([(.02,h+.03,.02),(.06,h-.02,.12),(.07,h-.06,.24)],.007,'black',tint=(.05,.05,.055));tube([(.066,h-.045,.20),(.071,h-.066,.26)],.012,'matte',tint=(.02,.02,.02))
    if cam:
        y=h+.075;cbox(0,y,.02,.125,.095,.085,'black',bev=.012,seg=3,tint=(.02,.02,.022));cbox(0,y+.09,.02,.06,.026,.07,'black',bev=.010,seg=3,tint=(.02,.02,.022));cushion(.03,.09,.05,'knit',.063,y+.002,.015,r=.014,puff=(0,0,0),wr=0,cut=4,tint=(.2,.2,.2),lm=0)
        lathe([(0,.0),(.036,0),(.037,-.02),(.034,-.022),(.034,-.03),(.039,-.032),(.039,-.075),(.036,-.078),(.036,-.088),(.041,-.09),(.041,-.13),(.037,-.13),(.035,-.115),(0,-.112)],'black',0,y+.045,-.02,axis='z',tint=(.02,.02,.022),seg=40);lathe([(.0,-.1125),(.034,-.1145)],'gloss',0,y+.045,-.02,axis='z',tint=(.02,.01,.05));lathe([(.0412,-.093),(.0412,-.097)],'matte',0,y+.045,-.02,axis='z',tint=(.5,.05,.03))
        for q in(-.04,.045):cyl(q,y+.095,.02,.010,.009,'steel',seg=20)
def softbox(h):
    for i in range(3):
        a=i*2*PI/3;c,s=math.cos(a),math.sin(a);tube([(c*.02,.42,s*.02),(c*.40,.02,s*.40)],.008,'black',curve=False,tint=BK);tube([(c*.02,.20,s*.02),(c*.21,.22,s*.21)],.005,'black',curve=False,tint=BK)
    cyl(0,.12,0,.012,h-.1,'black',tint=(.06,.06,.065))
    with at(0,h,0,0,rx=-.25):
        cyl(0,-.03,0,.03,.09,'black',tint=BK);lathe([(0,.09),(.05,.09),(.055,.0),(.055,-.02),(0,-.02)],'black',0,.03,0,axis='z',tint=BK);w,q=.30,.42
        F=[(-w,-q),(w,-q),(w,q),(-w,q)];B=[(-.05,-.05),(.05,-.05),(.05,.05),(-.05,.05)];bm=bmesh.new();f=[bm.verts.new((a,b+.03,-.34)) for a,b in F];b_=[bm.verts.new((a,b+.03,-.02)) for a,b in B]
        for i in range(4):j=(i+1)%4;bm.faces.new((f[i],f[j],b_[j],b_[i]))
        g=[bm.verts.new((a*1.0,b+.03,-.385)) for a,b in F]
        for i in range(4):j=(i+1)%4;bm.faces.new((g[i],g[j],f[j],f[i]))
        o=fin(bm,'sb','knit',(.10,.10,.11),0,smooth=20);o.modifiers.new('s','SOLIDIFY').thickness=.004
        quad([(w-.005,-q+.035,-.36),(-w+.005,-q+.035,-.36),(-w+.005,q+.025,-.36),(w-.005,q+.025,-.36)],'lampday',tint=(.42,.42,.42))
def plantbig(x,z,part,sc,pot=.9,yaw=0,tint=W3):
    asset('ceramic_pot',x=x,z=z,sc=pot*.75,yaw=yaw,tint=tint);p=[f'pachira_aquatica_01_bark_{part}',f'pachira_aquatica_01_leaves_{part}'];asset('pachira_aquatica_01',p,x=x,y=.24*pot,z=z,sc=sc,yaw=yaw)
    cyl(x,.20*pot,z,.17*pot,.045*pot,'matte',tint=(.028,.018,.012),bev=0)
def deskset(i):
    r=random.Random(i);S=['tube','edit','grade','edit'][i];monitor('scr_'+S,dz=-.17)
    with at(0,.753,.13):keyboard()
    pad(.36,.14,.24,.21);mouse(.36,.13,.753)
    if i in(1,3):
        with dyn('kulaklik',-.42,.75,.02,.5+i):headset(0,0,0,0)
    c=[(.72,.70,.64),(.60,.20,.05),(.70,.69,.66),(.05,.055,.07)][i];
    with dyn(f'kupa{i}',.62,.75,.02,r.random()*6):mug(0,0,0,c)
   
    phone(-.58,.18,.2+.1*i);
    with dyn(f'defter{i&1}',.60,.75,-.20,.2*i-.2):asset('binder_notebook',['binder_notebook_closed'],tint=[(.3,.33,.4),W3][i&1])
    if i%2==0:
        with dyn('cay',-.46,.75,-.10):tea(0,0,0)
   
    penset(-.34 if i%2 else .46,-.25)
def penset(x,z,y=.75):
    asset('stationery_supplies',['stationery_supplies_pencilcup'],x=x,y=y,z=z)
    for k,n in enumerate(['pen_red','pen_blue','pencil_new_a','pencil_new_b','pen_fancy']):
        a=k*1.26;asset('stationery_supplies',['stationery_supplies_'+n],x=x+.016*math.cos(a),y=y+.008,z=z+.016*math.sin(a),rz=PI/2-.16,yaw=-a+PI,center=True) if 0 else None
        with at(x+.012*math.cos(a),y+.085,z+.012*math.sin(a),-a,rz=PI/2-.17):asset('stationery_supplies',['stationery_supplies_'+n],y=0)
def office():
    P=(1,1,1)
    hexfloor(0,7,0,6,lambda x,z:noise.noise(V((x*.42+3.1,z*.42+1.2,4.4)))+.32-.16*abs(x-4.0)-.18*abs(z-2.3)>.02)
    wallz(-.05,7.25,0,1,WINS,[],'plaster',(.86,.85,.83));wallz(0,7,6,-1,[],[(.7,1.7)],'plaster',(.86,.85,.83));door(.7,6,1)
    # beton duvar levhaları ve kalıp delikleri
    zs=[0,1.0,2.5,4.0,5.5,6.0];ys=[0,.98,2.0,3.0]
    box(7.02,7.25,0,3,0,6,'concrete',bev=0,tint=(.10,.10,.10),lm=.3)
    for a,b in zip(zs,zs[1:]):
        for c,d in zip(ys,ys[1:]):
            t=.92+random.random()*.16;box(6.985,7.03,c+.003,d-.003,a+.003,b-.003,'concrete',bev=.004,tint=(t,t,t),lm=1.6)
            if b-a>.9:
                for zz in(a+.25,b-.25):
                    for yy in(c+.22,d-.22):lathe([(.0,.0006),(.009,.0006),(.014,.0008)],'matte',6.985,yy,zz,axis='x',tint=(.05,.05,.05),seg=16).data.transform(M.Translation((0,0,0)))
    for i in range(3):
        for j in range(5):
            t=.80+random.random()*.12;box(i*2.4-.1+.003,i*2.4+2.3-.003,H,H+.05,j*1.25-.1+.003,j*1.25+1.15-.003,'concrete',bev=.004,tint=(t,t,t*.98),lm=1.)
    box(-.1,7.1,H+.03,H+.08,-.1,6.1,'matte',bev=0,tint=(.02,.02,.02),lm=.2)
    for a,b in WINS:window(a,b,'roll')
    radiator(2.0);radiator(5.0);skirt(0,7,0,1);skirt(0,.64,6,-1);skirt(1.76,7,6,-1);box(6.972,6.986,0,.085,0,6,'black',bev=.003,tint=(.045,.046,.05),lm=.7)
    for x,z in((2,1.9),(5,1.9),(2,4.3),(5,4.3)):
        box(x-.75,x+.75,2.62,2.70,z-.055,z+.055,'black',bev=.006,tint=BK,lm=.6);box(x-.735,x+.735,2.612,2.622,z-.044,z+.044,'lampofis',bev=0,lm=0)
        for s in(-.6,.6):tube([(x+s,2.70,z),(x+s,3.0,z)],.0022,'steel',curve=False,seg=6)
        cyl(x-.6,2.985,z,.035,.015,'black',tint=BK)
    outlet(3.4,.28,.001,0);outlet(3.5,.28,.001,0);outlet(2.6,.28,5.999,PI)
    # masa: kalın ahşap, doğal kenar
    with at(4.3,0,1.75):
        bm=bmesh.new();bmesh.ops.create_cube(bm,size=1);bmesh.ops.subdivide_edges(bm,edges=bm.edges[:],cuts=30,use_grid_fill=True);Q0,SD=sides(bm)
        for v in bm.verts:
            x,y,z=v.co.x*2.2,v.co.y,v.co.z;s=1 if z>0 else -1;e=.030*noise.noise(V((x*2.3,s*7,0)))+.012*noise.noise(V((x*8,s*3,1)));v.co=V((x*(1-.010*(abs(y)*2)**6),.7125+y*.075,z*(.92+2*s*e*0)+(2*abs(z))**3*(s*e+s*.018*-(abs(y)*2)**2.2-s*.010*(y+.5))))
        charts(bm,Q0,SD,MATS['wood']['tile'],0);fin(bm,'top','wood',(1.0,.90,.80),2.6,smooth=50)
        for s in(-1,1):
            for q in((.675,.6749,-.38,.38),):pass
            X=s*.88
            for a in((0,.05,-.37,.37),(.625,.675,-.37,.37),(.05,.625,-.37,-.31),(.05,.625,.31,.37)):box(X-.04,X+.04,*a,'black',bev=.004,tint=(.05,.05,.052),lm=.7)
        with at(-.10,0,-.10):monitor('scr_tube',w=.82,h=.36,curve=.035,dz=-.05)
        pad(-.02,.20,.92,.34,tint=(.035,.022,.018))
        with at(-.10,.753,.20):keyboard()
        mouse(.30,.20,.753);
        with dyn('cay',-.78,.75,.02):tea(0,0,0)
        phone(.62,-.16,.3);asset('binder_notebook',['binder_notebook'],x=-.72,y=.75,z=.26,yaw=.15);penset(.58,-.32)
        with dyn('defter0',-.92,.75,-.18,1.4):pass
       
        asset('desk_lamp_arm_01',x=.86,y=.70,z=-.26,sc=.78,yaw=2.4,tint=(.22,.22,.24));asset('office_notepads',['office_notepads_sticky_stack'],x=.52,y=.75,z=.22,yaw=.2);cyl(-.60,.75,-.20,.042,.006,'wood',tint=(.6,.5,.4))
    with dyn('koltuk',4.15,0,2.72,.22):meshchair()
    with dyn('sandalye0',2.55,0,2.75,-PI/2-.25):taskchair((.16,.17,.19))
    with at(4.35,0,4.35):sofa(2.25,'leather',W3)
    for k,(cc,bw) in enumerate(((1,.036),(12,.028),(24,.03))):
        with dyn(f'kitap{k}',6.72,.49+[0,.036,.064][k],3.62,.12*k-PI/2):
            with at(0,bw/2,0,0,rz=PI/2):
                with at(0,-.11,0):book(bw,.225-.01*k,.155,cc)
    with at(5.86,0,4.35):
        lathe([(0,.50),(.215,.50),(.222,.504),(.222,.516),(.215,.52),(0,.52)],'walnut',lm=1.2,seg=48);lathe([(0,0),(.15,0),(.152,.008),(.02,.014),(.011,.03),(.011,.50),(0,.50)],'black',tint=BK,lm=.5,seg=40)
        with dyn('cay',-.07,.52,.06):tea(0,0,0)
        with dyn('kitap1',.07,.52,-.05,.6):pass
    # TV ve dolap
    box(6.925,6.965,1.115,2.185,2.275,4.125,'black',bev=.006,tint=(.012,.012,.014),lm=.5);box(6.965,6.985,1.3,2.0,2.7,3.7,'black',bev=0,tint=BK,lm=.2)
    quad([(6.9245,1.125,2.285),(6.9245,1.125,4.115),(6.9245,2.175,4.115),(6.9245,2.175,2.285)],'scr_tv')
    for a in((1.13,1.14,2.32,4.08),(2.16,2.17,2.32,4.08),(1.14,2.16,2.32,2.33),(1.14,2.16,4.07,4.08)):box(6.966,6.974,*a,'ledcool',bev=0,lm=0)
    asset('modern_wooden_cabinet',x=6.76,z=3.2,yaw=-PI/2,sc=(.80,.72,.80),lm=1.);y=.49
    asset('standing_picture_frame_01',x=6.74,y=y,z=2.55,yaw=PI-.2,sc=1.);
    with dyn('saksi',6.78,y,2.80):asset('potted_plant_04',sc=.62)
    with dyn('vazo',6.78,y,3.95):asset('ceramic_vase_03',sc=.62)
    plantbig(6.35,.62,'d',1.12,1.0);asset('ceramic_pot',x=5.72,z=.52,sc=.46,yaw=1,tint=(.8,.78,.74));asset('calathea_orbifolia_01',['calathea_orbifolia_01_a'],x=5.72,y=.13,z=.52,sc=1.25,yaw=1.2);cyl(5.72,.12,.52,.09,.03,'matte',tint=(.028,.018,.012),bev=0)
    asset('potted_plant_02',x=.50,z=5.45,sc=1.05,yaw=2)
    with dyn('cop',6.55,0,1.62):lathe([(0,0),(.115,0),(.135,.30),(.130,.30),(.112,.012),(0,.012)],'steel',tint=(.12,.12,.13),lm=0)
    with dyn('yastik0',4.98,.46,4.30):
        with at(0,.02,0,0,rx=.30):cushion(.40,.38,.12,'fabric',r=.05,puff=(0,0,.05),wr=.004,cut=12,tint=(1.1,.24,.05),lm=0)
    with at(4.6,0,5.83):shelf(3.4,6,7,1)
    box(2.02,2.68,1.53,1.92,5.972,5.998,'black',bev=.004,tint=BK,lm=.3);quad([(2.66,1.55,5.971),(2.04,1.55,5.971),(2.04,1.90,5.971),(2.66,1.90,5.971)],'scr_campus')
def partition():
    for z in[.03,1.2,2.4,3.6,4.8,5.97]:cbox(0,0,z,.05,H,.05,'black',bev=.004,tint=BK,lm=.5)
    for y,h in((0,.08),(2.25,.05),(2.94,.06)):box(-.03,.03,y,y+h,0,6,'black',bev=.004,tint=BK,lm=.5)
def social():
    hexfloor(-7,0,0,6,lambda x,z:noise.noise(V((x*.5+9.7,z*.5+3.2,1.4)))+.42-.20*abs(x+6.0)-.12*abs(z-4.2)>.05)
    L=[(-3.1,-.9),(-6.1,-3.9)];g=(.80,.79,.77);wallz(-7.25,-.05,0,1,L,[],'plaster',g);wallz(-7,0,6,-1,[],[(-1.7,-.7)],'plaster',g);door(-1.7,6,1)
    box(-7.25,-7,0,H,0,6,'plaster',bev=0,tint=(.055,.057,.064),lm=1.4)
    for a,b in L:window(a,b,'ven')
    radiator(-2.0);radiator(-5.0);skirt(-7,0,0,1);skirt(-7,-1.76,6,-1);skirt(-.64,0,6,-1);box(-7,-6.986,0,.085,0,6,'black',bev=.003,tint=(.045,.046,.05),lm=.7)
    lm={(2,2),(2,7),(8,2),(8,7)}
    for i in range(12):
        for j in range(10):
            x,z=-7.1+i*.6,j*.6
            if any(i in(a,a+1) and j==b for a,b in lm):continue
            t=.80+random.random()*.05;box(x+.004,x+.596,H-.012,H+.004,z+.004,z+.596,'plaster',bev=.004,tint=(t,t,t),lm=.9)
    for a,b in lm:x,z=-7.1+a*.6,b*.6;box(x+.03,x+1.17,H-.003,H+.004,z+.03,z+.57,'lampday',bev=0,lm=0)
    for i in range(13):box(-7.112+i*.6,-7.088+i*.6,H-.006,H+.003,0,6,'gloss',bev=0,tint=(.75,.75,.74),lm=.4)
    for j in range(11):box(-7,0,H-.0055,H+.003,j*.6-.012,j*.6+.012,'gloss',bev=0,tint=(.75,.75,.74),lm=.4)
    box(-7.1,.1,H+.02,H+.06,-.1,6.1,'matte',bev=0,tint=(.3,.3,.3),lm=.2)
    # stüdyo köşesi
    box(-6.985,-6.93,.0,2.62,1.35,4.65,'fabric',bev=.01,tint=(.045,.155,.095),lm=1.5,seg=3)
    for i,z in enumerate((1.75,2.95,4.15)):
        with at(-6.92,1.32,z,rx=(-.10,.05,-.05)[i]):cbox(0,-1.0,0,.018,2.0,.036,'black',bev=.003,tint=(.3,.3,.3),lm=0);box(.009,.013,-.99,.99,-.013,.013,'ledwarm',bev=0,lm=0)
    for z in(2.35,3.45):
        with at(-6.25,0,z,-PI/2):sofa(.92,'fabric',(.62,.62,.62),1,.84,.17)
    with at(-4.95,0,4.55,1.1):tripod(1.25)
    with at(-5.0,0,1.05,PI*1.30):softbox(1.75)
    for i in range(4):
        x=-1.9 if i&1 else -3.5
        with at(x,0,3.62 if i&2 else 2.8,0 if i&2 else PI):desk(1.55,.80);deskset(i)
        with dyn('sandalye'+'1212'[i],x+(.12,0,.0,-.08)[i],0,4.35 if i&2 else 2.07,(0 if i&2 else PI)+(.0,.0,.0,.5)[i]):taskchair([(.12,.125,.135),(.075,.10,.135)][i&1])
    box(-5.0,-3.0,.95,2.2,5.965,5.998,'steel',bev=.006,tint=(1.1,1.1,1.1),lm=.4);quad([(-3.03,.98,5.964),(-4.97,.98,5.964),(-4.97,2.17,5.964),(-3.03,2.17,5.964)],'scr_board',lm=.8);box(-4.5,-3.5,.925,.95,5.90,5.97,'steel',bev=.003,lm=.3)
    for k in range(4):lathe([(0,0),(.007,0),(.007,.11),(0,.12)],'gloss',-4.3+k*.16,.957,5.93,axis='x',tint=[(.02,.02,.02),(.6,.03,.03),(.03,.1,.5),(.03,.35,.1)][k],seg=14)
    with at(-6.2,0,5.8):shelf(1.2,3,99,1)
    plantbig(-.55,.62,'c',1.15,.85,2);asset('potted_plant_02',x=-6.45,z=.62,sc=1.2,yaw=.6)
    with dyn('cop',-.5,0,4.9):pass
    with dyn('top',-5.7,0,4.9):asset('football',['football_inflated'])
    outlet(-3.5,.28,.001,0);outlet(-3.6,.28,.001,0)
