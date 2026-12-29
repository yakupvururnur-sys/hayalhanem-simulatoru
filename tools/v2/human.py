# MakeHuman (CC0) verisinden oyun iskeletine uygun insanlar: insan.bin + v2/t/h*.webp
import bpy,gzip,json,os,sys,math,glob,struct,numpy as np
from PIL import Image,ImageFilter
MH=os.environ['MH'];OUT=sys.argv[1];SRC=MH+'/src/mpfb2-master/src/mpfb/data';bpy.ops.wm.read_factory_settings(use_empty=True)
def robj(p):
    v=[];vt=[];F=[];FT=[];G=[];g=''
    for l in open(p):
        s=l.split()
        if not s:continue
        if s[0]=='v':v.append([float(x) for x in s[1:4]])
        elif s[0]=='vt':vt.append([float(x) for x in s[1:3]])
        elif s[0]=='g':g=s[1]
        elif s[0]=='f':q=[t.split('/') for t in s[1:]];F.append([int(t[0])-1 for t in q]);FT.append([int(t[1])-1 if len(t)>1 and t[1] else 0 for t in q]);G.append(g)
    return np.array(v),np.array(vt) if vt else np.zeros((1,2)),F,FT,G
BV,BT_,BF,BFT,BG=robj(SRC+'/3dobjs/base.obj')
def tgt(p,w,V):
    f=glob.glob(f'{SRC}/targets/{p}.target.gz');assert f,p
    for l in gzip.open(f[0],'rt'):
        s=l.split()
        if len(s)==4 and s[0][0]!='#':V[int(s[0])]+=w*np.array([float(x) for x in s[1:]])
JV={}
for f,g in zip(BF,BG):
    if g.startswith('joint-'):JV.setdefault(g[6:],set()).update(f)
WJ=json.load(open(SRC+'/rigs/standard/weights.game_engine.json'))['weights']
def bmap(b):
    b=b.lower();s=0 if b.endswith('_l') else 1;n=b[:-2]
    if b in('pelvis','spine_01','root'):return 0
    if b in('spine_02','spine_03') or n=='clavicle':return 1
    if b in('neck_01','head'):return 2
    if n=='upperarm' or n.startswith('upperarm'):return 3+s
    if n.startswith('thigh'):return 7+s
    if n.startswith('calf'):return 9+s
    if n in('foot','ball'):return 11+s
    return 5+s
BW=np.zeros((len(BV),13))
for b,l in WJ.items():
    k=bmap(b)
    for i,w in l:BW[i,k]+=w
BW/=np.maximum(BW.sum(1,keepdims=True),1e-9)
J=np.array([[0,.95,0],[0,1.10,0],[0,1.47,.005],[-.175,1.41,.01],[.175,1.41,.01],[-.235,1.135,.015],[.235,1.135,.015],[-.09,.92,0],[.09,.92,0],[-.105,.50,.005],[.105,.50,.005],[-.107,.09,.02],[.107,.09,.02]])
def mhclo(p,V):
    dl=set();rows=[];sc=[1,1,1];mode=''
    for l in open(p):
        s=l.split()
        if not s or s[0][0]=='#':continue
        if s[0] in('x_scale','y_scale','z_scale'):
            i='xyz'.index(s[0][0]);a,b,d=int(s[1]),int(s[2]),float(s[3]);sc[i]=abs(V[a,i]-V[b,i])/d;continue
        if s[0]=='verts':mode='v';continue
        if s[0]=='delete_verts':mode='d';continue
        if mode=='v' and s[0].lstrip('-').isdigit():rows.append([float(x) for x in s])
        elif mode=='d':
            t=l.replace('-',' - ').split();i=0
            while i<len(t):
                if i+2<len(t) and t[i+1]=='-':dl.update(range(int(t[i]),int(t[i+2])+1));i+=3
                elif t[i].isdigit():dl.add(int(t[i]));i+=1
                else:mode='';break
    P=np.zeros((len(rows),3));W=np.zeros((len(rows),13))
    for k,r in enumerate(rows):
        if len(r)==1:P[k]=V[int(r[0])];W[k]=BW[int(r[0])]
        else:
            i=[int(x) for x in r[:3]];w=r[3:6];P[k]=sum(w[q]*V[i[q]] for q in range(3))+np.array(r[6:9])*sc;W[k]=np.maximum(sum(w[q]*BW[i[q]] for q in range(3)),0);W[k]/=max(W[k].sum(),1e-9)
    return P,W,dl
def one(d,ext):
    f=[x for x in glob.glob(d+'/*') if x.endswith(ext)];return f[0] if f else None
S1=MH+'/s1'
SKN=lambda n:one(glob.glob(f'{MH}/s*/skins/{n}')[0],'.png') or one(glob.glob(f'{MH}/s*/skins/{n}')[0],'.jpg')
CH=[dict(age='young',skin='young_caucasian_male',suit='male_casualsuit01',hair='short01',shoe='shoes04',beard=.35,hc=(.05,.035,.025),seed=1),
 dict(age='young',skin='young_caucasian_male2',suit='male_casualsuit02',hair='short04',shoe='shoes05',beard=.95,hc=(.03,.022,.018),seed=2),
 dict(age='mid',skin='middleage_caucasian_male',suit='male_casualsuit03',hair='short02',shoe='shoes01',beard=.8,hc=(.07,.05,.035),seed=3),
 dict(age='young',skin='toigo_light_skin_male_bronze',suit='male_casualsuit05',hair='short01',shoe='shoes06',beard=.6,hc=(.02,.016,.014),seed=4),
 dict(age='mid',skin='middleage_caucasian_male',suit='male_elegantsuit01',hair='short04',shoe='shoes03',beard=.9,hc=(.04,.03,.022),seed=5),
 dict(age='old',skin='old_caucasian_male',suit='male_casualsuit05',hair='short02',shoe='shoes03',beard=1.,hc=(.17,.165,.16),seed=6),
 dict(age='young',skin='young_caucasian_male',suit='male_casualsuit02',hair='short02',shoe='shoes06',beard=0,hc=(.10,.06,.035),seed=7),
 dict(age='mid',skin='young_caucasian_male2',suit='male_casualsuit01',hair='short04',shoe='shoes01',beard=.7,hc=(.03,.025,.02),seed=8)]
K=os.environ.get('K');TMP=os.environ['WORK']
AW,AH=2048,1024;EB=['eyebrow012','eyebrow003','eyebrow008','eyebrow002'];MN=[]
ME=[];VB=[];IB=[];HD=[];nv=ni=0
def raster(uv,tri,val,n):
    """uv (0..1) üçgenlerini n*n ızgaraya boyar: val köşe değerleri"""
    o=np.zeros((n,n,val.shape[1]),'f4');m=np.zeros((n,n),bool);p=uv*n
    for a,b,c in tri:
        A,B,C=p[a],p[b],p[c];x0,y0=np.floor(np.minimum(np.minimum(A,B),C)).astype(int);x1,y1=np.ceil(np.maximum(np.maximum(A,B),C)).astype(int);x0=max(x0,0);y0=max(y0,0);x1=min(x1,n-1);y1=min(y1,n-1)
        if x1<x0 or y1<y0:continue
        X,Y=np.meshgrid(np.arange(x0,x1+1)+.5,np.arange(y0,y1+1)+.5);d=(B[0]-A[0])*(C[1]-A[1])-(C[0]-A[0])*(B[1]-A[1])
        if abs(d)<1e-9:continue
        w1=((X-A[0])*(C[1]-A[1])-(C[0]-A[0])*(Y-A[1]))/d;w2=((B[0]-A[0])*(Y-A[1])-(X-A[0])*(B[1]-A[1]))/d;w0=1-w1-w2;q=(w0>-.02)&(w1>-.02)&(w2>-.02)
        if q.any():yy,xx=np.nonzero(q);o[y0+yy,x0+xx]=w0[q][:,None]*val[a]+w1[q][:,None]*val[b]+w2[q][:,None]*val[c];m[y0+yy,x0+xx]=True
    return o,m
for ci,c in enumerate(CH):
    if K is None:
        z=np.load(f'{TMP}/h{ci}.npz');l=z['l'].tolist();VB.append(z['v']);IB.append(z['i']+nv);HD.append([[a+ni,b] for a,b in l]);ME.append(float(z['m']));nv+=len(z['v']);ni+=len(z['i']);continue
    if int(K)!=ci:continue
    r=np.random.default_rng(c['seed']*7);V=BV.copy()
    a={'young':(('caucasian-male-young',1),),'mid':(('caucasian-male-young',.5),('caucasian-male-old',.5)),'old':(('caucasian-male-old',.8),('caucasian-male-young',.2))}[c['age']]
    for n,w in a:tgt('macrodetails/'+n,w,V);tgt('macrodetails/universal-male-'+n.split('-')[-1]+'-averagemuscle-averageweight',w,V)
    fat=[.0,.25,.35,.0,.45,.3,.0,.15][ci]
    if fat:tgt('macrodetails/universal-male-young-averagemuscle-maxweight',fat,V);tgt('macrodetails/universal-male-young-averagemuscle-averageweight',-fat,V)
    ft=[os.path.relpath(x,SRC+'/targets')[:-10] for x in glob.glob(SRC+'/targets/*/*.target.gz')];ft=[x for x in ft if x.split('/')[0] in('nose','chin','head','cheek','eyes','forehead','ears') and not any(k in x for k in('age','caucasian','african','asian','l-','r-','angle','trans','open'))]
    for x in r.choice(sorted(ft),9,replace=False):tgt(x,.15+.35*r.random(),V)
    for x,w in(('mouth-corner-puller',.55),('mouth-elevation',.15),('eyebrows-left-inner-up',.8),('eyebrows-right-inner-up',.8),('eyebrows-left-up',.25),('eyebrows-right-up',.25)):tgt('expression/units/caucasian/'+x,w*(.8+.4*r.random()),V)
    suitd=f'{S1}/clothes/'+c['suit'];P_=[]
    SP,SW,sd=mhclo(one(suitd,'.mhclo'),V);HP,HW,_=mhclo(one(f"{S1}/hair/{c['hair']}",'.mhclo'),V);FP,FW,fd=mhclo(one(f"{S1}/clothes/{c['shoe']}",'.mhclo'),V);EP,EW,_=mhclo(one(f'{S1}/eyes/low-poly','.mhclo'),V);RP,RW,_=mhclo(one(f'{S1}/eyebrows/{EB[ci%4]}','.mhclo'),V)
    HW[:]=0;HW[:,2]=1;EW[:]=0;EW[:,2]=1;RW[:]=0;RW[:,2]=1
    jt=lambda n:np.mean(V[list(JV[n])],0)
    # MH (+z bakar, dm) -> oyun (-z bakar, m)
    lo=FP[:,1].min();ht=V[[i for i,g in zip(range(len(V)),range(len(V))) if i<13380],1].max()-lo;sc=1.755/ht
    X=lambda p:np.stack([-p[...,0]*sc,(p[...,1]-lo)*sc,-p[...,2]*sc],-1)
    q=lambda n:X(jt(n));L='l','r'
    A=[None]*13;D=[None]*13
    pel=q('pelvis');A[0]=(pel,J[0]-pel);sp=q('spine-2');A[1]=(sp,None);nk=q('neck');A[2]=(nk,None)
    def seg(a0,a1,b0,b1,f=np.array([0,0,-1.])):
        def bs(y):y=y/np.linalg.norm(y);z=f-y*f.dot(y);z/=np.linalg.norm(z);return np.stack([np.cross(y,z),y,z],1)
        R0,R1=bs(a1-a0),bs(b1-b0);k=np.linalg.norm(b1-b0)/np.linalg.norm(a1-a0);return R1@np.diag([1,k,1])@R0.T
    T=[None]*13
    for i,(s,sg) in enumerate(((0,-1),(1,1))):
        n=L[i];sh,el,ha=q(f'{n}-shoulder'),q(f'{n}-elbow'),q(f'{n}-hand');hp,kn,an=q(f'{n}-upper-leg'),q(f'{n}-knee'),q(f'{n}-ankle')
        wr=np.array([sg*.272,.885,0.]);T[3+i]=(seg(sh,el,J[3+i],J[5+i]),sh,J[3+i]);T[5+i]=(seg(el,ha,J[5+i],wr),el,J[5+i]);T[7+i]=(seg(hp,kn,J[7+i],J[9+i]),hp,J[7+i]);T[9+i]=(seg(kn,an,J[9+i],J[11+i]),kn,J[9+i]);T[11+i]=(np.eye(3),an,J[11+i])
    T[0]=(np.eye(3),pel,np.array([0,.95+.0,pel[2]*0+.0]));shm=(q('l-shoulder')+q('r-shoulder'))/2;k1=(1.41-1.10)/(shm[1]-sp[1]);T[1]=(np.diag([1,k1,1]),sp,np.array([0,1.10,.01]));dz=(T[1][0]@(nk-sp)+T[1][2]);T[2]=(np.eye(3),nk,np.array([0,dz[1],dz[2]]))
    def pose(P,W):
        p=X(P);o=np.zeros_like(p)
        for k in range(13):R,a0,b0=T[k];o+=W[:,k:k+1]*((p-a0)@R.T+b0)
        return o
    dele=sd|fd;vis=[i for i,(f,g) in enumerate(zip(BF,BG)) if g=='body' and not all(v in dele for v in f)];bp=pose(V,BW)
    ye=bp[list(JV['l-eye']),1].mean();ze=bp[list(JV['l-eye']),2].mean();nky=bp[list(JV['neck']),1].mean()
    # parçalar: (P,W,F,FT,VT,rect,flag)
    head=[i for i in vis if bp[BF[i]][:,1].mean()>1.2];hl=[i for i in vis if bp[BF[i]][:,1].mean()<=1.2 and bp[BF[i]][:,0].mean()<0];hr=[i for i in vis if bp[BF[i]][:,1].mean()<=1.2 and bp[BF[i]][:,0].mean()>0]
    parts=[];at=Image.new('RGBA',(AW,AH),(128,100,80,255));nm=Image.new('RGB',(AW//2,AH//2),(128,128,210));sk=Image.open(SKN(c['skin'])).convert('RGB');sw=sk.width
    if 'bronze' in c['skin']:
        a=np.asarray(sk,'f4');g=a.mean(-1,keepdims=True);sk=Image.fromarray(np.clip((g+(a-g)*.62)*np.array([.97,1.,1.02]),0,255).astype('u1'))
    def lum(im,col,k):
        a=np.asarray(im,'f4')/255;l=(a[...,:3]**2.2).mean(-1);l=l/max(l[a[...,3]>.5].mean() if a.shape[-1]>3 else l.mean(),1e-3);c_=np.clip(l[...,None]*np.array(col)*k,0,1)**(1/2.2);return Image.fromarray((np.dstack([c_,a[...,3:]]) *255).astype('u1'),'RGBA')
    for nme,ids,rc in(('bas',head,(1024,0,704,704)),('l',hl,(1732,0,300,300)),('r',hr,(1732,304,300,300))):
        ti=sorted({t for i in ids for t in BFT[i]});uv=BT_[ti];lo2,hi2=uv.min(0)-.004,uv.max(0)+.004;s_=max(hi2-lo2);crop=sk.crop((int(lo2[0]*sw),int((1-lo2[1]-s_)*sw),int((lo2[0]+s_)*sw),int((1-lo2[1])*sw))).resize((rc[2],rc[3]),3)
        # görünen üçgenler dışında kalan ten dokusunu ortalama renge boya
        mp={t:k for k,t in enumerate(ti)};uvn=(uv-lo2)/s_;tri=[];val=np.zeros((len(ti),3))
        for i in ids:
            f=[mp[t] for t in BFT[i]];
            for v,t in zip(BF[i],f):val[t]=bp[v]
            tri+=[(f[0],f[j],f[j+1]) for j in range(1,len(f)-1)]
        uvi=np.stack([uvn[:,0],1-uvn[:,1]],1);pos,msk=raster(uvi,tri,val,rc[2]);a=np.asarray(crop,'f4').copy();g=np.asarray(Image.fromarray((msk*255).astype('u1')).filter(ImageFilter.MaxFilter(9)))>0;a[~g]=a[msk].mean(0)
        if nme=='bas' and c['beard']>0:
            x,y,z=pos[...,0],pos[...,1]-ye,pos[...,2];ax=np.abs(x);zf=z-ze
            top=np.where(ax<.034,-.040-.10*np.maximum(0,.012-ax)*0,-.060+np.clip((zf-.012)/.075,0,1)*.075);low=-.150+np.clip(zf/.09,0,1)*.045
            n1=np.random.default_rng(3).random(msk.shape)*.010-.005;m=np.clip((top-y+n1)/.012,0,1)*np.clip((y-low+n1)/.018,0,1)*np.clip((.092-zf)/.02,0,1);lip=np.clip((np.sqrt((ax/.029)**2+((y+.071)/.0125)**2)-1)/.25,0,1);phil=1-.75*np.clip((.006-ax)/.004,0,1)*np.clip((y+.058)/.006,0,1);m=m*lip*phil*msk
            st=np.random.default_rng(5).normal(size=msk.shape);st=np.asarray(Image.fromarray(((np.clip(st*.25+.5,0,1))*255).astype('u1')).filter(ImageFilter.GaussianBlur(.7)),'f4')/255;st=np.clip((st-.5)*3+.62,0,1);m=(m*(.35+.65*st)*c['beard'])[...,None]*.93;hc=(np.array(c['hc'])**(1/2.2))*255;a=a*(1-m)+hc*m*(.7+.6*st[...,None])
        at.paste(Image.fromarray(np.clip(a,0,255).astype('u1')),(rc[0],rc[1]));VT=np.zeros((len(BT_),2));VT[ti]=uvn
        parts.append((bp,BW,[BF[i] for i in ids],[BFT[i] for i in ids],VT,rc,0))
    def add(ob,P,W,rc,flag):_,vt,F,FT,_g=robj(ob);parts.append((pose(P,W),W,F,FT,vt,rc,flag))
    st=Image.open(one(suitd,'_diffuse.png')).convert('RGB').resize((1024,1024),3)
    if c['suit'] in('male_casualsuit02','male_casualsuit04'):
        a=np.asarray(st,'f4').copy();b=(a[...,0]>a[...,2]*.85)&(a.max(-1)>70);b|=(a[...,0]>115);yy,xx=np.mgrid[:1024,:1024];b&=~((xx<800)&(yy>416));g=np.asarray(Image.fromarray((b*255).astype('u1')).filter(ImageFilter.MaxFilter(9)))>0;bl=np.asarray(st.filter(ImageFilter.MedianFilter(5)).filter(ImageFilter.GaussianBlur(28)),'f4');ys,xs=np.nonzero(g)
        if len(ys):ref=np.median(a[max(0,ys.min()-30):ys.min()+1,xs.min():xs.max()+1].reshape(-1,3),0);a[g]=ref
        st=Image.fromarray(a.astype('u1'))
    ao=one(suitd,'_ao.png')
    if ao:st=Image.fromarray((np.asarray(st,'f4')*(.35+.65*np.asarray(Image.open(ao).convert('L').resize((1024,1024),3),'f4')/255)[...,None]).astype('u1'))
    # üst giysi örtüsü: alfa 128 = renk verilebilir
    _,vt,F,FT,_g=robj(one(suitd,'.obj'));sp_=pose(SP,SW);pa=list(range(len(vt)))
    def fi(x):
        while pa[x]!=x:pa[x]=pa[pa[x]];x=pa[x]
        return x
    for t in FT:
        for k in t[1:]:pa[fi(k)]=fi(t[0])
    lo_={};val=np.zeros((len(vt),1));tri=[]
    for f,t in zip(F,FT):
        k=fi(t[0]);lo_[k]=min(lo_.get(k,9),min(sp_[v][1] for v in f));tri+=[(t[0],t[j],t[j+1]) for j in range(1,len(t)-1)]
    for t in range(len(vt)):val[t]=lo_.get(fi(t),0)>.55
    o_,m_=raster(np.stack([vt[:,0]%1.0001,1-vt[:,1]%1.0001],1),tri,val,1024);tm=(o_[...,0]>.5)&m_;tm=np.asarray(Image.fromarray((tm*255).astype('u1')).filter(ImageFilter.MaxFilter(5)))>0;tm&=~(m_&(o_[...,0]<.5))
    al_=np.where(tm,128,255).astype('u1');A3=np.asarray(st);mean=float(((A3[tm&m_]/255.)**2.2).mean()) if (tm&m_).any() else .2;print('üst oran',round(tm.mean(),2),'ort',round(mean,3))
    st=Image.fromarray(np.dstack([A3,al_]),'RGBA');at.paste(st,(0,0));no=one(suitd,'_normal.png')
    if no:nm.paste(Image.open(no).convert('RGB').resize((512,512),3),(0,0))
    add(one(suitd,'.obj'),SP,SW,(0,0,1024,1024),1)
    at.paste(Image.open(one(f"{S1}/clothes/{c['shoe']}",'_diffuse.png')).convert('RGB').resize((316,316),3),(1024,708));add(one(f"{S1}/clothes/{c['shoe']}",'.obj'),FP,FW,(1024,708,316,316),0)
    h=Image.open(one(f"{S1}/hair/{c['hair']}",'_diffuse.png')).convert('RGBA').resize((384,316),3);at.paste(lum(h,c['hc'],1.25),(1344,708));add(one(f"{S1}/hair/{c['hair']}",'.obj'),HP,HW,(1344,708,384,316),2)
    ey=glob.glob(f'{S1}/eyes/materials/*brown*');ey=[x for x in ey if x.endswith('.png')][0];at.paste(Image.open(ey).convert('RGB').resize((160,160),3),(1732,608));add(one(f'{S1}/eyes/low-poly','.obj'),EP,EW,(1732,608,160,160),3)
    bd=f'{S1}/eyebrows/{EB[ci%4]}';at.paste(lum(Image.open(one(bd,'.png')).convert('RGBA').resize((250,250),3),c['hc'],1.),(1732,770));add(one(bd,'.obj'),RP,RW,(1732,770,250,250),2)
    at.save(f'{OUT}/t/h{ci}c.webp',quality=88,method=4,exact=True);nm.save(f'{OUT}/t/h{ci}n.webp',quality=88)
    # tek ağ
    vs=[];fs=[];uvs=[];wt=[];fl=[]
    for pi_,(P,W,F,FT,vt,rc,flag) in enumerate(parts):
        if flag==1: # üst giysinin altında kalan pantolon parçasını at (otururken dışarı taşmasın)
            tops=[v for f,t in zip(F,FT) if lo_[fi(t[0])]>.55 for v in f if abs(P[v][0])<.13 and P[v][1]<1.2]
            if tops:
                hem=min(P[v][1] for v in tops);keep=[i for i,(f,t) in enumerate(zip(F,FT)) if lo_[fi(t[0])]>.55 or min(P[v][1] for v in f)<hem+.03]
                print('etek',round(float(hem),3),'atılan',len(F)-len(keep));F=[F[i] for i in keep];FT=[FT[i] for i in keep]
        u=sorted({v for f in F for v in f});m={v:i+len(vs) for i,v in enumerate(u)};vs+=[tuple(P[v]) for v in u];wt+=[W[v] for v in u]
        for f,t in zip(F,FT):
            fs.append([m[v] for v in f]);fl.append(flag);uvs+=[((rc[0]+vt[k][0]*rc[2])/AW,1-(rc[1]+(1-vt[k][1])*rc[3])/AH) for k in t]
    me=bpy.data.meshes.new('h');me.from_pydata(vs,[],fs);ul=me.uv_layers.new(name='UV');ul.data.foreach_set('uv',np.array(uvs,'f').ravel());me.polygons.foreach_set('material_index',np.array(fl,'i'))
    for k in range(4):me.materials.append(bpy.data.materials.new('m'))
    me.polygons.foreach_set('use_smooth',np.ones(len(fs),bool));o=bpy.data.objects.new('h',me);bpy.context.scene.collection.objects.link(o);gs=[o.vertex_groups.new(name=str(k)) for k in range(13)]
    for i,w in enumerate(wt):
        for k in np.nonzero(w>.004)[0]:gs[k].add([i],float(w[k]),'REPLACE')
    lods=[];full=sum(len(f)-2 for f in fs)
    for tg in(11000,3400,1000):
        md=o.modifiers.new('d','DECIMATE');md.ratio=min(1,tg/full);dg=bpy.context.evaluated_depsgraph_get();e=o.evaluated_get(dg);q=bpy.data.meshes.new_from_object(e,preserve_all_data_layers=True,depsgraph=dg);o.modifiers.remove(md);q.calc_loop_triangles();n=len(q.loops);g=lambda cc,aa,mm,tt='f':(lambda x:(cc.foreach_get(aa,x),x)[1])(np.empty(mm,tt));co=g(q.vertices,'co',len(q.vertices)*3).reshape(-1,3);vi=g(q.loops,'vertex_index',n,'i');N=g(q.corner_normals,'vector',n*3).reshape(-1,3);u=g(q.uv_layers[0].data,'uv',n*2).reshape(-1,2);tl=g(q.loop_triangles,'loops',len(q.loop_triangles)*3,'i').reshape(-1,3);mi=g(q.loop_triangles,'material_index',len(q.loop_triangles),'i');W=np.zeros((len(q.vertices),13))
        for v in q.vertices:
            for gg in v.groups:W[v.index,gg.group]=gg.weight
        id4=np.argsort(-W,1)[:,:4];w4=np.take_along_axis(W,id4,1);w4/=np.maximum(w4.sum(1,keepdims=True),1e-9);wb=np.round(w4*255);wb[:,0]+=255-wb.sum(1);A_=np.zeros(n,dtype=[('p','<f4',3),('n','i1',4),('uv','<f4',2),('b','u1',4),('w','u1',4)]);A_['p']=co[vi];A_['n'][:,:3]=np.round(N*127);lm=np.zeros(n);lm[tl]=mi[:,None];A_['n'][:,3]=lm*30;A_['uv']=u;A_['b']=id4[vi];A_['w']=wb[vi];U,inv=np.unique(A_[tl.ravel()],return_inverse=True);VB.append(U);IB.append((inv+nv).astype('<u4'));lods.append([ni,len(inv)]);MN=mean;nv+=len(U);ni+=len(inv)
    HD.append(lods);print(ci,c['suit'],'tam',full,'lod',[l[1]//3 for l in lods],'göz y',round(float(ye),3),'tepe',round(float(np.array(vs)[:,1].max()),3),flush=True)
v=np.concatenate(VB);i=np.concatenate(IB)
if K is not None:np.savez(f'{TMP}/h{K}.npz',v=v,i=i,l=np.array(HD[0]),m=MN);sys.exit()
i=np.concatenate(IB);h=json.dumps(dict(nv=nv,ni=ni,st=v.dtype.itemsize,c=HD,m=ME)).encode();h+=b' '*(-len(h)%4);open(OUT+'/insan.bin','wb').write(struct.pack('<I',len(h))+h+v.tobytes()+i.tobytes());print('bitti',nv,ni//3)
