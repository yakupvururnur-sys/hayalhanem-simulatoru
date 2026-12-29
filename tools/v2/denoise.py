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
W=os.environ['WORK'];D=os.path.dirname(pyoidn.__file__)+'/oidn';B=D+'/bin/oidnDenoise'
os.chmod(B,0o755)
for n in sys.argv[1:] if __name__=='__main__' else []:
    a=np.load(f'{W}/{n}.npy').astype('<f4');h,w=a.shape[:2]
    # boş (siyah) aralıkları komşu ışıkla doldur ki kenarlar kararmasın
    m=cover(n[-1],w);f=a*m[...,None];mm=m.copy()
    for _ in range(8):
        s=np.zeros_like(f);c=np.zeros((h,w),'f4')
        for dy,dx in((0,1),(0,-1),(1,0),(-1,0)):s+=np.roll(f*mm[...,None],(dy,dx),(0,1));c+=np.roll(mm,(dy,dx),(0,1))
        g=(~mm)&(c>0);f[g]=s[g]/c[g][:,None];mm|=g
    open(f'{W}/{n}.pfm','wb').write(f'PF\n{w} {h}\n-1.0\n'.encode()+f.tobytes())
    r=subprocess.run([B,'--hdr',f'{W}/{n}.pfm','-o',f'{W}/{n}_o.pfm','-q','high','-d','cpu'],capture_output=True,text=True,env={**os.environ,'LD_LIBRARY_PATH':D+'/lib'})
    assert r.returncode==0,r.stdout[-400:]+r.stderr[-400:]
    b=open(f'{W}/{n}_o.pfm','rb').read();o=np.frombuffer(b[-w*h*12:],'<f4').reshape(h,w,3);np.save(f'{W}/{n}_dn.npy',np.maximum(o,0).astype('f2'));os.remove(f'{W}/{n}.pfm');os.remove(f'{W}/{n}_o.pfm');print(n,'temiz',a.mean(),o.mean())
