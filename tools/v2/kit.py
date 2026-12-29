# Blender yapı takımı: oyun koordinatında (y yukarı) parça üretir. Tüm ölçüler metre.
import bpy,bmesh,math,random,os
import numpy as np
from mathutils import Vector as V,Matrix as M,noise
PH=os.environ['PH'];G=M(((1,0,0,0),(0,0,-1,0),(0,1,0,0),(0,0,0,1)));GI=G.inverted()
MATS={}      # ad -> dışa aktarma bilgisi
ST=[M()]     # dönüşüm yığını
class at:
    def __init__(s,x=0,y=0,z=0,yaw=0,sc=1,rx=0,rz=0):s.m=M.Translation((x,y,z))@M.Rotation(yaw,4,'Y')@M.Rotation(rx,4,'X')@M.Rotation(rz,4,'Z')@M.Diagonal((*(sc if isinstance(sc,tuple) else (sc,)*3),1))
    def __enter__(s):ST.append(ST[-1]@s.m)
    def __exit__(s,*a):ST.pop()
DYN={};SPAWN=[]
class dyn:
    """hareketli eşya: ilk kullanımda model olur, her kullanımda oyuna başlangıç yeri yazılır"""
    def __init__(s,n,x=0,y=0,z=0,yaw=0,spawn=True):s.n=n;s.a=at(x,y,z,yaw);s.sp=spawn
    def __enter__(s):s.a.__enter__();s.w=ST[-1].copy();s.pre=set(bpy.data.objects);return s
    def __exit__(s,*e):
        new=[o for o in bpy.data.objects if o not in s.pre];s.a.__exit__();iv=G@s.w.inverted()@GI
        for o in new:
            if s.n in DYN:bpy.data.objects.remove(o)
            else:o.matrix_world=iv@o.matrix_world;o['dyn']=s.n
        if new:DYN.setdefault(s.n,len(DYN))
        if s.sp:SPAWN.append((s.n,*s.w.translation,-math.atan2(s.w[0][2],s.w[0][0])))
def img(p,srgb):
    i=bpy.data.images.load(p,check_existing=True);i.colorspace_settings.name='sRGB' if srgb else 'Non-Color';return i
def mat(n,d=None,nor=None,r=None,col=(1,1,1),rough=.5,metal=0,tile=1.,nstr=1.,emit=0,glass=0,alpha=0,atlas=None,rmul=1.,spec=.5):
    m=bpy.data.materials.new(n);m.use_nodes=True;t=m.node_tree;b=t.nodes['Principled BSDF'];L=t.links.new
    vc=t.nodes.new('ShaderNodeVertexColor');vc.layer_name='Col';mx=t.nodes.new('ShaderNodeMix');mx.data_type='RGBA';mx.blend_type='MULTIPLY';mx.inputs[0].default_value=1
    tint=t.nodes.new('ShaderNodeMix');tint.data_type='RGBA';tint.blend_type='MULTIPLY';tint.inputs[0].default_value=1;tint.inputs[7].default_value=(*col,1)
    if d:
        i=t.nodes.new('ShaderNodeTexImage');i.image=img(d,True);L(i.outputs[0],tint.inputs[6])
        if alpha:L(i.outputs[1],b.inputs['Alpha'])
    else:tint.inputs[6].default_value=(1,1,1,1)
    L(tint.outputs[2],mx.inputs[6]);L(vc.outputs[0],mx.inputs[7]);L(mx.outputs[2],b.inputs['Base Color'])
    if nor:
        i=t.nodes.new('ShaderNodeTexImage');i.image=img(nor,False);k=t.nodes.new('ShaderNodeNormalMap');k.inputs[0].default_value=nstr;L(i.outputs[0],k.inputs[1]);L(k.outputs[0],b.inputs['Normal'])
    b.inputs['Roughness'].default_value=rough;b.inputs['Metallic'].default_value=metal;b.inputs['Specular IOR Level'].default_value=spec
    if r:
        i=t.nodes.new('ShaderNodeTexImage');i.image=img(r,False);k=t.nodes.new('ShaderNodeMath');k.operation='MULTIPLY';k.inputs[1].default_value=rmul;L(i.outputs[0],k.inputs[0]);L(k.outputs[0],b.inputs['Roughness'])
    if emit:L(mx.outputs[2],b.inputs['Emission Color']);b.inputs['Emission Strength'].default_value=emit
    if glass:b.inputs['Transmission Weight'].default_value=1;b.inputs['Roughness'].default_value=.02
    MATS[n]=dict(d=d,n=nor,r=r,col=col,rough=rough,metal=metal,tile=tile,nstr=nstr,emit=emit,glass=glass,alpha=alpha,atlas=atlas,rmul=rmul);return n
def tx(k):p=f'{PH}/t/{k}_';return dict(d=p+'d.jpg',nor=p+'n.jpg',r=p+'r.jpg')
def obj(name,me,lm,smooth=35):
    o=bpy.data.objects.new(name,me);bpy.context.scene.collection.objects.link(o);o.matrix_world=G@ST[-1];o['lm']=lm
    if smooth:
        for p in me.polygons:p.use_smooth=True
        me.set_sharp_from_angle(angle=math.radians(smooth))
    return o
def paint(me,c):
    a=me.color_attributes.new('Col','FLOAT_COLOR','CORNER');a.data.foreach_set('color',np.tile(np.array((*c,1),'f'),len(me.loops)))
def boxuv(me,tile,grain=None,off=None):
    rot=me.materials[0].name=='walnut'
    u=me.uv_layers.new(name='UV');off=off or (random.random(),random.random());vs=me.vertices
    for p in me.polygons:
        n=p.normal;a=max(range(3),key=lambda i:abs(n[i]));ax=[i for i in range(3) if i!=a]
        if a==0:ax=[2,1]
        if grain is not None and ax[1]==grain:ax=ax[::-1]
        for l in p.loop_indices:c=vs[me.loops[l].vertex_index].co;q=(c[ax[0]]/tile+off[0],c[ax[1]]/tile+off[1]);u.data[l].uv=q[::-1] if rot else q
def fin(bm,name,m,tint=(1,1,1),lm=1.,grain=None,smooth=35):
    me=bpy.data.meshes.new(name);ch=bm.loops.layers.uv.get('LMc') is not None;bm.normal_update();bm.to_mesh(me);bm.free();me.materials.append(bpy.data.materials[m])
    if not ch:boxuv(me,MATS[m]['tile'],grain)
    paint(me,tint);o=obj(name,me,lm,smooth);o['ch']=int(ch);return o
def charts(bm,q,side,tile,grain=None):
    """küpten türeyen yüzeyi altı kesintisiz parçaya açar; ölçü yay uzunluğundan gelir, doku gerilmez"""
    U=bm.loops.layers.uv.new('UV');K=bm.loops.layers.uv.new('LMc');bm.verts.index_update();bm.faces.index_update()
    for sd in range(6):
        a=sd//2;b,c=[i for i in range(3) if i!=a]
        if grain is not None and c==grain:b,c=c,b
        F=[f for f in bm.faces if side[f.index]==sd];vs={v for f in F for v in f.verts};R=lambda v,i:round(q[v.index][i],4);kb=sorted({R(v,b) for v in vs});kc=sorted({R(v,c) for v in vs});ib={k:i for i,k in enumerate(kb)};ic={k:i for i,k in enumerate(kc)};P=np.zeros((len(kb),len(kc),3))
        for v in vs:P[ib[R(v,b)],ic[R(v,c)]]=v.co
        lb=np.concatenate([[0],np.cumsum(np.linalg.norm(np.diff(P,axis=0),axis=2).mean(1))]);lc=np.concatenate([[0],np.cumsum(np.linalg.norm(np.diff(P,axis=1),axis=2).mean(0))]);of=(random.random(),random.random())
        for f in F:
            for l in f.loops:x,y=lb[ib[R(l.vert,b)]],lc[ic[R(l.vert,c)]];l[U].uv=(x/tile+of[0],y/tile+of[1]);l[K].uv=(x+sd*20,y)
def sides(bm):
    bm.normal_update();bm.faces.index_update();bm.verts.index_update();o=[]
    for f in bm.faces:a=max(range(3),key=lambda i:abs(f.normal[i]));o.append(a*2+(f.normal[a]>0))
    return [v.co.copy() for v in bm.verts],o
def box(x0,x1,y0,y1,z0,z1,m,bev=.003,tint=(1,1,1),lm=1.,grain=None,seg=2,skip=''):
    bm=bmesh.new();bmesh.ops.create_cube(bm,size=1);s=(x1-x0,y1-y0,z1-z0)
    for v in bm.verts:v.co=V(((x0+x1)/2+v.co.x*s[0],(y0+y1)/2+v.co.y*s[1],(z0+z1)/2+v.co.z*s[2]))
    if skip:
        bm.normal_update();D={'-x':(-1,0,0),'+x':(1,0,0),'-y':(0,-1,0),'+y':(0,1,0),'-z':(0,0,-1),'+z':(0,0,1)}
        bmesh.ops.delete(bm,geom=[f for f in bm.faces if any(f.normal.dot(V(D[k]))>.9 for k in skip.split())],context='FACES')
    elif bev and min(s)>bev*2.2:bmesh.ops.bevel(bm,geom=bm.edges[:],offset=bev,segments=seg,profile=.5,affect='EDGES')
    return fin(bm,'box',m,tint,lm,grain)
def cbox(x,y,z,w,h,d,m,**k):return box(x-w/2,x+w/2,y,y+h,z-d/2,z+d/2,m,**k)
def lathe(pr,m,x=0,y=0,z=0,seg=32,tint=(1,1,1),lm=0,axis='y',smooth=40):
    bm=bmesh.new();R=[]
    for r,h in pr:
        R.append([bm.verts.new((r*math.cos(a),h,r*math.sin(a))) for a in (2*math.pi*i/seg for i in range(seg))] if r>1e-6 else [bm.verts.new((0,h,0))])
    for a,b in zip(R,R[1:]):
        for i in range(seg):
            j=(i+1)%seg;q=[a[i%len(a)],b[i%len(b)],b[j%len(b)],a[j%len(a)]];q=list(dict.fromkeys(q))
            if len(q)>2:bm.faces.new(q)
    if axis=='z':bmesh.ops.rotate(bm,verts=bm.verts,matrix=M.Rotation(math.pi/2,3,'X'))
    if axis=='x':bmesh.ops.rotate(bm,verts=bm.verts,matrix=M.Rotation(-math.pi/2,3,'Z'))
    bmesh.ops.translate(bm,verts=bm.verts,vec=(x,y,z));bmesh.ops.recalc_face_normals(bm,faces=bm.faces)
    return fin(bm,'lathe',m,tint,lm,smooth=smooth)
def cyl(x,y,z,r,h,m,bev=.002,**k):bev=min(bev,r*.4,h*.4);return lathe([(0,0),(r-bev,0),(r,bev),(r,h-bev),(r-bev,h),(0,h)],m,x,y,z,**k)
def crom(P,n,closed=False):
    P=[V(p) for p in P];o=[];N=len(P);R=range(N if closed else N-1)
    for i in R:
        g=lambda k:P[k%N] if closed else P[max(0,min(N-1,k))]
        a,b,c,d=g(i-1),g(i),g(i+1),g(i+2)
        for s in range(n):t=s/n;o.append(.5*((2*b)+(c-a)*t+(2*a-5*b+4*c-d)*t*t+(3*b-a-3*c+d)*t*t*t))
    if not closed:o.append(P[-1])
    return o
def tube(P,r,m,n=6,closed=False,seg=10,flat=1.,tint=(1,1,1),lm=0,taper=None,curve=True):
    Q=crom(P,n,closed) if curve else [V(p) for p in P];N=len(Q);bm=bmesh.new();R=[];up=None
    for i,p in enumerate(Q):
        t=(Q[(i+1)%N]-Q[i-1]) if closed else Q[min(i+1,N-1)]-Q[max(i-1,0)];t.normalize()
        if up is None:up=V((0,1,0)) if abs(t.y)<.9 else V((1,0,0))
        s=t.cross(up).normalized();up=s.cross(t).normalized();k=r*(1+((taper or 1)-1)*i/(N-1))
        R.append([bm.verts.new(p+s*math.cos(a)*k+up*math.sin(a)*k*flat) for a in (2*math.pi*j/seg for j in range(seg))])
    U=bm.loops.layers.uv.new('UV');K=bm.loops.layers.uv.new('LMc');tl=MATS[m]['tile'];ln=[0];cr=2*math.pi*r/seg
    for i in range(N):ln.append(ln[-1]+(Q[(i+1)%N]-Q[i]).length)
    for i in range(N if closed else N-1):
        a,b=R[i],R[(i+1)%N]
        for j in range(seg):
            f=bm.faces.new((a[j],a[(j+1)%seg],b[(j+1)%seg],b[j]))
            for l,(u,v) in zip(f.loops,((ln[i],j),(ln[i],j+1),(ln[i+1],j+1),(ln[i+1],j))):l[U].uv=(u/tl,v*cr/tl);l[K].uv=(u,v*cr)
    if not closed:
        for z,c in enumerate((R[0][::-1],R[-1])):
            f=bm.faces.new(c)
            for j,l in enumerate(f.loops):p=(r*math.cos(2*math.pi*j/seg)+z*9+30,r*math.sin(2*math.pi*j/seg)-9);l[K].uv=p;l[U].uv=(p[0]/tl,p[1]/tl)
    bmesh.ops.recalc_face_normals(bm,faces=bm.faces);return fin(bm,'tube',m,tint,lm,smooth=50)
def cushion(w,h,d,m,x=0,y=0,z=0,r=.05,puff=(0,.02,0),wr=.004,cut=14,tint=(1,1,1),lm=1.,pipe=None,bend=None,seed=None):
    """yumuşak yastık: yuvarlak kenar, şişkin yüz, kırışık ve biye. merkez x,z; alt kenar y"""
    s=random.random()*50 if seed is None else seed;bm=bmesh.new();bmesh.ops.create_cube(bm,size=2);bmesh.ops.subdivide_edges(bm,edges=bm.edges[:],cuts=cut,use_grid_fill=True);Q0,SD=sides(bm);H=V((w/2,h/2,d/2));r=min(r,min(H)*.98)
    for v in bm.verts:
        q=v.co.copy();e=V([math.copysign(abs(c)**.8,c) for c in q]);p=V([e[i]*H[i] for i in range(3)]);c=V([max(-H[i]+r,min(H[i]-r,p[i])) for i in range(3)]);dd=p-c
        if dd.length>1e-6:p=c+dd.normalized()*r
        n=(dd if dd.length>1e-6 else V((0,1,0))).normalized();f=[1-abs(q[i])**2.4 for i in range(3)]
        for i in range(3):
            o=[k for k in range(3) if k!=i]
            if abs(q[i])>.999:p[i]+=math.copysign(puff[i]*f[o[0]]*f[o[1]],q[i])
        ed=max(sorted(abs(c) for c in q)[1],0)
        k=noise.noise(V((p.x*5+s,p.y*5,p.z*5)))+noise.noise(V((p.x*11+s,p.y*11,p.z*11)))*.28
        p+=n*(wr*k)
        if bend:p=bend(p)
        v.co=p+V((x,y+h/2,z))
    charts(bm,Q0,SD,MATS[m]['tile']);o=fin(bm,'cushion',m,tint,lm,smooth=60)
    if pipe:
        for yy in pipe[1]:
            P=[]
            for i in range(48):
                a=2*math.pi*i/48;c,sn=math.cos(a),math.sin(a);k=1/max(abs(c),abs(sn));px,pz=c*k*H.x,sn*k*H.z;cx=max(-H.x+r,min(H.x-r,px));cz=max(-H.z+r,min(H.z-r,pz));dx,dz=px-cx,pz-cz;l=math.hypot(dx,dz)
                if l>1e-6:px,pz=cx+dx/l*r,cz+dz/l*r
                p=V((px,yy*h/2,pz));p=bend(p) if bend else p;P.append(p+V((x,y+h/2,z)))
            tube(P,pipe[0],m,n=2,closed=True,seg=6,tint=[c*.8 for c in tint])
    return o
def quad(P,m,uv=((0,0),(1,0),(1,1),(0,1)),tint=(1,1,1),lm=0):
    me=bpy.data.meshes.new('quad');me.from_pydata([V(p) for p in P],[],[(0,1,2,3)]);me.materials.append(bpy.data.materials[m]);u=me.uv_layers.new(name='UV')
    for i in range(4):u.data[i].uv=uv[i]
    paint(me,tint);return obj('quad',me,lm,0)
LIB={};DEC=dict(potted_plant_02=.30,potted_plant_04=.28,ceramic_vase_03=.10,binder_notebook=.16,desk_lamp_arm_01=.4,stationery_supplies=.35,modern_wooden_cabinet=.4,pachira_aquatica_01=.8,ceramic_pot=.5,strawberry_chocolate_cake=.10,carrot_cake=.16,dining_chair_02=.10,modern_ceiling_lamp_01=.35,planter_box_01=.3,croissant=.6,wooden_picnic_table=.25,football=.4)
def asset(k,parts=None,x=0,y=0,z=0,yaw=0,sc=1,tint=(1,1,1),lm=0,dec=1.,center=True,rx=0,rz=0):
    """hazır model: parts=nesne adları; taban ortası orijine alınır"""
    if k not in LIB:
        pre=set(bpy.data.objects);f=f'{PH}/m/{k}/{k}.'
        if os.path.exists(f+'gltf'):bpy.ops.import_scene.gltf(filepath=f+'gltf')
        else:
            with bpy.data.libraries.load(f+'blend') as (src,dst):dst.objects=src.objects
            for o in dst.objects:
                if o:bpy.context.scene.collection.objects.link(o)
        new=[o for o in bpy.data.objects if o not in pre];LIB[k]={};bpy.context.view_layer.update()
        for o in new:
            if o.type!='MESH':continue
            me=bpy.data.meshes.new_from_object(o.evaluated_get(bpy.context.evaluated_depsgraph_get()));me.transform(GI@o.matrix_world);LIB[k][o.name]=me
            for mt in me.materials:
                if mt.name in MATS:continue
                t=mt.node_tree;b=next(n for n in t.nodes if n.type=='BSDF_PRINCIPLED');im={}
                def find(s,d=0):
                    for l in s.links:
                        n=l.from_node
                        if n.type=='TEX_IMAGE':return n.image
                        for q in n.inputs:
                            r=find(q,d+1)
                            if r:return r
                P=lambda i:bpy.path.abspath(i.filepath) if i else None
                a=b.inputs['Alpha'];al=1 if (a.is_linked) else 0
                MATS[mt.name]=dict(d=P(find(b.inputs['Base Color'])),n=P(find(b.inputs['Normal'])),r=P(find(b.inputs['Roughness'])),arm=1,mt=int(b.inputs['Metallic'].is_linked),col=(1,1,1),rough=b.inputs['Roughness'].default_value,metal=0,tile=1,nstr=1,emit=0,glass=1 if 'glass' in mt.name else 0,alpha=al,atlas=None,rmul=1)
                bc=b.inputs['Base Color']
                if bc.is_linked:
                    s=bc.links[0].from_socket;vc=t.nodes.new('ShaderNodeVertexColor');vc.layer_name='Col';mx=t.nodes.new('ShaderNodeMix');mx.data_type='RGBA';mx.blend_type='MULTIPLY';mx.inputs[0].default_value=1;t.links.new(s,mx.inputs[6]);t.links.new(vc.outputs[0],mx.inputs[7]);t.links.new(mx.outputs[2],bc)
        for o in new:bpy.data.objects.remove(o)
    dec*=DEC.get(k,1);L=LIB[k];S=[n for n in L if parts is None or n in parts];assert S,(k,list(L))
    c=np.concatenate([np.array([v.co for v in L[n].vertices]) for n in S]);lo,hi=c.min(0),c.max(0);O=M.Translation((-(lo[0]+hi[0])/2,-lo[1],-(lo[2]+hi[2])/2)) if center else M();out=[]
    with at(x,y,z,yaw,sc,rx,rz):
        for n in S:
            me=L[n].copy();me.transform(O)
            for a in list(me.color_attributes):me.color_attributes.remove(a)
            me.uv_layers[0].name='UV'
            for u in list(me.uv_layers)[1:]:me.uv_layers.remove(u)
            paint(me,tint);o=obj(n,me,lm,0);out.append(o)
            if dec<1:
                q=o.modifiers.new('d','DECIMATE');q.ratio=dec
    return out
