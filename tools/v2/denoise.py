# ışık haritalarının gürültüsünü alır (Open Image Denoise): python3 denoise.py ad...
import numpy as np,os,sys,subprocess,pyoidn
from PIL import Image,ImageDraw
def cover(k,N):
    p=f"{os.environ['WORK']}/kapla{k}_{N}.npy"
    if not os.path.exists(p):
        import bpy
        bpy.ops.wm.open_mainfile(filepath=os.environ['WORK']+'/prep.blend');me=bpy.data.objects[f'J{k}'].data;u=np.empty(len(me.loops)*2,'f');me.uv_layers['LM'].data.foreach_get('uv',u);u=u.reshape(-1,2)*N;im=Image.new('1',(N,N));d=ImageDraw.Draw(im)
        for q in me.polygons:d.polygon([(float(u[i,0])-.5,float(u[i,1])-.5) for i in q.loop_indices],fill=1,outline=1)
        np.save(p,np.array(im))
    return np.load(p)
from scipy import ndimage as nd
def bl(a,s):return np.stack([nd.gaussian_filter(a[...,i],s) for i in range(3)],-1)
def yay(f,m):
    # parçaların arasını tek piksel şeritleriyle değil, yumuşak ortalamayla doldur (şerit, temizleyiciyi yanıltıyor)
    o=f.copy();dolu=m.copy()
    for s in(2,5,12,40):
        k=nd.gaussian_filter(m.astype('f4'),s);v=bl(f*m[...,None],s)/np.maximum(k,1e-6)[...,None];g=(~dolu)&(k>.02);o[g]=v[g];dolu|=g
    return o
def kirp(f,m):
    k=np.maximum(nd.gaussian_filter(m.astype('f4'),4),1e-6)[...,None];v=bl(f,4)/k;return np.minimum(f,v*5+.02)
def dar(o,m):
    # dar parçalarda kalan lekeyi parça içinde yumuşat; geniş yüzeylere dokunma
    lb,c=nd.label(m);d=nd.distance_transform_edt(m);mx=np.concatenate([[0],nd.maximum(d,lb,np.arange(1,c+1))])[lb];r=o.copy()
    for lo,hi,n in((0,10,36),(10,26,9)):  # yalnız parçanın kendi içinde yayılır, komşu parçaya geçmez
        g=m&(mx>lo)&(mx<=hi);ys,xs=np.nonzero(g);ix=np.full(m.shape,-1,'i4');ix[ys,xs]=np.arange(len(ys));v=o[ys,xs].copy();q=[]
        for dy,dx in((0,1),(0,-1),(1,0),(-1,0)):t=ix[np.clip(ys+dy,0,m.shape[0]-1),np.clip(xs+dx,0,m.shape[1]-1)];q.append(np.where(t<0,np.arange(len(ys)),t))
        for _ in range(n):v=.2*(v+v[q[0]]+v[q[1]]+v[q[2]]+v[q[3]])
        r[ys,xs]=v
    return r
W=os.environ['WORK'];D=os.path.dirname(pyoidn.__file__)+'/oidn';B=D+'/bin/oidnDenoise'
os.chmod(B,0o755)
for n in sys.argv[1:] if __name__=='__main__' else []:
    a=np.load(f'{W}/{n}.npy').astype('<f4');h,w=a.shape[:2]
    m=cover(n[-1],w);f=yay(kirp(a*m[...,None],m),m)
    open(f'{W}/{n}.pfm','wb').write(f'PF\n{w} {h}\n-1.0\n'.encode()+f.tobytes())
    r=subprocess.run([B,'--hdr',f'{W}/{n}.pfm','-o',f'{W}/{n}_o.pfm','-q','high','-d','cpu'],capture_output=True,text=True,env={**os.environ,'LD_LIBRARY_PATH':D+'/lib'})
    assert r.returncode==0,r.stdout[-400:]+r.stderr[-400:]
    b=open(f'{W}/{n}_o.pfm','rb').read();o=dar(np.maximum(np.frombuffer(b[-w*h*12:],'<f4').reshape(h,w,3),0),m);np.save(f'{W}/{n}_dn.npy',np.maximum(o,0).astype('f2'));os.remove(f'{W}/{n}.pfm');os.remove(f'{W}/{n}_o.pfm');print(n,'temiz',a.mean(),o.mean())
