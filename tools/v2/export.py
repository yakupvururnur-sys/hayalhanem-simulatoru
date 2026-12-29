# prep.blend + pişmiş ışık -> v2/oda.bin + v2/t/*.webp
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import bpy,sys,os,json,numpy as np,struct
from PIL import Image,ImageFilter
W,OUT=os.environ['WORK'],sys.argv[1];MT=json.load(open(W+'/mats.json'));os.makedirs(OUT+'/t',exist_ok=True)
bpy.ops.wm.open_mainfile(filepath=W+'/prep.blend')
BIG={'plaster','concrete','leather','wood','carpet'}
def enc(l):return np.sqrt(np.clip(l/16,0,1))   # ışık: karekök, azami 16
def ld(p):return np.load(p).astype('f4')
T={};VB=[];IB=[];BT=[];nv=0;ni=0
def tex(n,m):
    key=(m['d'],m['n'],m['r']);
    if key in T:return T[key]
    i=len(T);S=2048 if n in BIG else 1024 if any(k in n for k in('leaves','cabinet','fabric','knit','walnut','calathea','scr_','bark')) else 512;f=[0,0]
    if m['d']:
        im=Image.open(m['d']);al=m['alpha'] and im.mode in('RGBA','LA','P')
        if al:
            im=im.convert('RGBA');a=im.split()[3];c=im.convert('RGB');bl=np.asarray(c,'f4')*(np.asarray(a,'f4')[...,None]/255);w=np.asarray(a,'f4')/255
            q=Image.fromarray(np.clip(bl,0,255).astype('u1')).filter(ImageFilter.GaussianBlur(12));qa=np.asarray(Image.fromarray((w*255).astype('u1')).filter(ImageFilter.GaussianBlur(12)),'f4')/255
            fill=np.asarray(q,'f4')/np.maximum(qa,.02)[...,None];g=np.where(w[...,None]>.5,np.asarray(c,'f4'),np.clip(fill,0,255)).astype('u1');im=Image.fromarray(np.dstack([g,np.asarray(a)]),'RGBA')
        else:im=im.convert('RGB')
        im.thumbnail((S,S),3)
        im.save(f'{OUT}/t/{i}c.webp',quality=90,method=4,exact=True);f[0]=1
    if m['n'] or m['r']:
        sz=None;nn=rr=None
        if m['n']:q=Image.open(m['n']).convert('RGB');q.thumbnail((S,S),3);sz=q.size;nn=np.asarray(q,'f4')
        if m['r']:
            q=Image.open(m['r']).convert('RGB');q=q.resize(sz,3) if sz else q;sz=q.size;rr=np.asarray(q,'f4')/255
        r=(rr[...,1] if m.get('arm') else rr[...,0]) if rr is not None else np.full(sz[::-1],1.,'f4');me=rr[...,2] if (rr is not None and m.get('arm')) else 0*r
        b=np.where(me>.5,.53+.47*r,.47*r)*255
        o=np.dstack([nn[...,0],nn[...,1],b]) if nn is not None else np.dstack([0*r+128,0*r+128,b]);Image.fromarray(np.clip(o,0,255).astype('u1')).save(f'{OUT}/t/{i}n.webp',quality=92,method=4);f[1]=1
    T[key]=(i,f);return T[key]
BK=sorted({m.name for k in(0,1,2) for m in bpy.data.objects[f'J{k}'].data.materials if m.name.startswith('book_')});BM=MT.get(BK[0]) if BK else None
if BK: # kitap kapakları tek dokuda
    q=8;Z=256;A=Image.new('RGB',(q*Z,q*Z));B=Image.new('RGB',(q*Z,q*Z),(128,128,90))
    for i,n in enumerate(BK[:64]):
        m=MT[n];b=(i%q*Z,i//q*Z)
        if m['d']:A.paste(Image.open(m['d']).convert('RGB').resize((Z,Z),3),b)
        if m['n']:
            r=np.full((Z,Z),.6) if not m['r'] else np.asarray(Image.open(m['r']).convert('RGB').resize((Z,Z),3),'f4')[...,1 if m.get('arm') else 0]/255
            a=np.asarray(Image.open(m['n']).convert('RGB').resize((Z,Z),3)).copy();a[...,2]=(r*.47*255).astype('u1');B.paste(Image.fromarray(a),b)
    A.save(W+'/bk_d.png');B.save(W+'/bk_n.png');A.save(f'{OUT}/t/999c.webp',quality=90);B.save(f'{OUT}/t/999n.webp',quality=90)
def lift(P,tl,a):
    # yastığa gömülü biye gibi yarı kapalı köşeler kararmasın: komşusundan ışık al
    _,iv=np.unique(np.round(P*4000).astype('i4'),axis=0,return_inverse=True);iv=iv.ravel();n=iv.max()+1;c=np.bincount(iv,minlength=n);v=np.stack([np.bincount(iv,a[:,i],n)/c for i in range(3)],1);t=iv[tl];e=np.concatenate([t[:,[0,1]],t[:,[1,2]],t[:,[2,0]]]);dg=np.maximum(np.bincount(e.ravel(),minlength=n),1);v0=v
    for _ in range(5):
        m=np.stack([(np.bincount(e[:,0],v[e[:,1],i],n)+np.bincount(e[:,1],v[e[:,0],i],n))/dg for i in range(3)],1);v=np.maximum(v,.82*m)
    return np.maximum(a,v[iv])
def smooth(P,N,d,l,u):
    # aynı köşe ve yöndeki ışığı ortala: hem gürültü hem köşe sayısı azalır
    key=np.concatenate([np.round(P*2000),np.round(N*3)],1).astype('i4');_,inv,cnt=np.unique(key,axis=0,return_inverse=True,return_counts=True);inv=inv.ravel()
    av=lambda a:np.stack([np.bincount(inv,np.minimum(a[:,i],16.))/cnt for i in range(3)],1)[inv]
    return np.clip(av(u).mean(1)/8.,0,1),enc(av(d)),enc(av(l))
for k in(0,1,2):
    o=bpy.data.objects[f'J{k}'];me=o.data;me.calc_loop_triangles();me.uv_layers.active=me.uv_layers['UV'];me.calc_tangents(uvmap='UV') if all(len(p.vertices)<5 for p in me.polygons) else None;L=len(me.loops)
    g=lambda c,a,n,t='f':(lambda x:(c.foreach_get(a,x),x.reshape(-1,n))[1])(np.empty(L*n,t))
    co=np.empty(len(me.vertices)*3,'f');me.vertices.foreach_get('co',co);co=co.reshape(-1,3);vi=g(me.loops,'vertex_index',1,'i')[:,0];P=co[vi];Q=lambda a:np.stack([a[:,0],a[:,2],-a[:,1]],1);P=Q(P);N=Q(g(me.corner_normals,'vector',3))
    ta=Q(g(me.loops,'tangent',3)) if any(len(p.vertices)<5 for p in me.polygons) else N*0;bs=g(me.loops,'bitangent_sign',1)[:,0]
    uv=g(me.uv_layers['UV'].data,'uv',2);lu=g(me.uv_layers['LM'].data,'uv',2);cl=g(me.color_attributes['Col'].data,'color',4)[:,:3]
    if k==0:s0,b0,l0,u0=(ld(f'{W}/{p}0.npy') for p in('sky','bounce','lamp','sun'));day=enc(s0+b0);la=enc(l0);su=np.clip(u0.mean(1)/8.,0,1);lu=lu*0-1;q_=np.empty(len(me.loop_triangles)*3,'i');me.loop_triangles.foreach_get('loops',q_);q_=q_.reshape(-1,3);su,day,la=smooth(P,N,lift(P,q_,np.minimum(s0+b0,16)),lift(P,q_,np.minimum(l0,16)),u0)
    else:day=la=np.zeros((L,3),'f');su=np.zeros(L,'f')
    tl=np.empty(len(me.loop_triangles)*3,'i');me.loop_triangles.foreach_get('loops',tl);tl=tl.reshape(-1,3);mi=np.empty(len(me.loop_triangles),'i');me.loop_triangles.foreach_get('material_index',mi)
    ml=np.empty(L,'i');ml[tl]=mi[:,None];uv=uv.copy()
    for m,mm in enumerate(me.materials):
        if mm.name in BK[:64]:
            c=BK.index(mm.name);q=ml==m;x=np.clip(uv[q],.004,.996);uv[q,0]=(c%8+x[:,0])/8;uv[q,1]=1-(c//8+1-x[:,1])/8
            mi[mi==m]=1000
    V=np.zeros(L,dtype=[('p','<f4',3),('n','i1',4),('t','i1',4),('uv','<f4',2),('l','<u2',2),('c','u1',4),('d','u1',4),('a','u1',4)])
    V['p']=np.round(P,4);V['n'][:,:3]=np.round(N*127);V['t'][:,:3]=np.round(np.nan_to_num(ta)*127);V['t'][:,3]=np.where(bs<0,-127,127);V['uv']=np.round(uv*4096)/4096
    if k:V['l']=np.round(np.clip(lu,0,1)*65535);V['n'][:,3]=k*40
    V['c'][:,:3]=np.round(np.sqrt(np.clip(cl/2,0,1))*255);V['d'][:,:3]=np.round(day*255);V['d'][:,3]=np.round(su*255);V['a'][:,:3]=np.round(la*255)
    for m in [*range(len(me.materials)),1000]:
        n=me.materials[m].name if m<1000 else (BK[0] if BK else '');t=tl[mi==m]
        if not len(t):continue
        M=MT[n];u,inv=np.unique(V[t.ravel()],return_inverse=True);VB.append(u);IB.append((inv+nv).astype('<u4'));ti,f=tex(n,M) if m<1000 else (999,[1,1]);kd=1 if n=='scr_tv' else 0
        BT.append(dict(n=n,o=ni,c=len(inv),t=ti,f=f,col=M['col'],ro=M['rough']*(1 if not M['r'] else 1),rm=M['rmul'] if M['r'] else M['rough'],me=M['metal'],e=M['emit'],g=M['glass'],a=M['alpha'],ns=M['nstr'],tv=kd,k=k,s=1 if M['tile']!=1 or n in('plaster','concrete') else 0));nv+=len(u);ni+=len(inv)
v=np.concatenate(VB);i=np.concatenate(IB);BT.sort(key=lambda b:(b['g'],b['a'],b['t']))
hd=json.dumps(dict(nv=nv,ni=ni,st=v.dtype.itemsize,b=BT)).encode();hd+=b' '*(-len(hd)%4);open(OUT+'/oda.bin','wb').write(struct.pack('<I',len(hd))+hd+v.tobytes()+i.tobytes())
from denoise import cover
def pic(a,n,q):Image.fromarray(np.round(np.clip(a[::-1],0,1)*255).astype('u1')).save(f'{OUT}/{n}.webp',lossless=True,method=4)
def fill(a,k,r=10):
    m=cover(k,len(a));f=a*m[...,None]
    for _ in range(r):
        s=np.zeros_like(f);c=np.zeros(m.shape,'f4')
        for y,x in((0,1),(0,-1),(1,0),(-1,0)):s+=np.roll(f*m[...,None],(y,x),(0,1));c+=np.roll(m,(y,x),(0,1))
        g=(~m)&(c>0);f[g]=s[g]/c[g][:,None];m=m|g
    return f
for k in(1,2):
    f=lambda p:f'{W}/{p}{k}'+('_dn' if os.path.exists(f'{W}/{p}{k}_dn.npy') else '')+'.npy'
    pic(enc(fill(ld(f('sky'))+ld(f('bounce')),k)),f'gun{k}',95);pic(enc(fill(ld(f('lamp')),k)),f'lamba{k}',95);pic(fill(ld(f('sun')).mean(2,keepdims=True)/8.,k)[...,0],f'gunes{k}',92)
print('köşe',nv,'üçgen',ni//3,'parti',len(BT),'doku',len(T));os.system(f'du -sh {OUT}')
