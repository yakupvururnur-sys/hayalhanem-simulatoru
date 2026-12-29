# kaplama denetimi: her malzemede dokunun gerilmesi, yoğunluğu ve ışık haritası çözünürlüğü (sayısal)
import bpy,sys,os,json,numpy as np
W=os.environ['WORK'];MT=json.load(open(W+'/mats.json'));bpy.ops.wm.open_mainfile(filepath=W+'/prep.blend');R=[]
for k in(0,1,2):
    me=bpy.data.objects[f'J{k}'].data;me.calc_loop_triangles();n=len(me.loop_triangles);g=lambda c,a,m,t='f':(lambda x:(c.foreach_get(a,x),x)[1])(np.empty(m,t))
    t=g(me.loop_triangles,'loops',n*3,'i').reshape(-1,3);mi=g(me.loop_triangles,'material_index',n,'i');vi=g(me.loops,'vertex_index',len(me.loops),'i');co=g(me.vertices,'co',len(me.vertices)*3).reshape(-1,3)[vi][t];uv=g(me.uv_layers['UV'].data,'uv',len(me.loops)*2).reshape(-1,2)[t];lu=g(me.uv_layers['LM'].data,'uv',len(me.loops)*2).reshape(-1,2)[t]
    e1,e2=co[:,1]-co[:,0],co[:,2]-co[:,0];A=np.linalg.norm(np.cross(e1,e2),axis=1)/2;x=e1/np.maximum(np.linalg.norm(e1,axis=1,keepdims=True),1e-9);nn=np.cross(e1,e2);nn/=np.maximum(np.linalg.norm(nn,axis=1,keepdims=True),1e-12);y=np.cross(nn,x);P=np.stack([np.stack([(e1*x).sum(1),(e2*x).sum(1)],1),np.stack([(e1*y).sum(1),(e2*y).sum(1)],1)],1)
    def sv(u):
        U=np.stack([u[:,1]-u[:,0],u[:,2]-u[:,0]],2);J=U@np.linalg.pinv(P);s=np.linalg.svd(J,compute_uv=False);return s[:,0],s[:,1]
    s1,s2=sv(uv);l1,l2=sv(lu)
    for m in range(len(me.materials)):
        nm=me.materials[m].name;q=(mi==m)&(A>1e-9)
        if not q.any() or not MT[nm]['d']:continue
        T=MT[nm]['tile'];w=A[q];a=s1[q]*T;b=s2[q]*T;bad=(b<.55)|(a>1.8) if T!=1 or nm in('plaster','concrete') else (a/np.maximum(b,1e-6)>4)
        R.append((100*w[bad].sum()/w.sum(),nm,k,round(w.sum(),2),round(100*(l2[q]*2048<60)@w/w.sum()) if k else -1))
R.sort(reverse=True);print('bozuk% malzeme grup alan_m2 düşük_ışık%')
for r in R[:22]:print(f'{r[0]:5.1f}',*r[1:])
