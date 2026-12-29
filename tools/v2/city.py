# pencere manzarası: python3 city.py <gun|gece> <genişlik> <örnek>
import sys,os,time;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import bpy;bpy.ops.wm.read_factory_settings(use_empty=True)
from scene import *
NIGHT=sys.argv[1]=='gece';t0=time.time();rnd=random.Random(11);GY=-15.
def hz(n,col,rough=.8,em=0,tex=None):
    m=bpy.data.materials.new(n);m.use_nodes=True;t=m.node_tree;b=t.nodes['Principled BSDF'];b.inputs['Base Color'].default_value=(*col,1);b.inputs['Roughness'].default_value=rough
    if em:b.inputs['Emission Color'].default_value=(1,.72,.38,1);b.inputs['Emission Strength'].default_value=em
    haze(m);return m
def haze(m):
    t=m.node_tree;o=next(n for n in t.nodes if n.type=='OUTPUT_MATERIAL');s=o.inputs['Surface'].links[0].from_socket;c=t.nodes.new('ShaderNodeCameraData');a=t.nodes.new('ShaderNodeMath');a.operation='MULTIPLY';a.inputs[1].default_value=-1/520;e=t.nodes.new('ShaderNodeMath');e.operation='EXPONENT';k=t.nodes.new('ShaderNodeMath');k.operation='SUBTRACT';k.inputs[0].default_value=1
    lp=t.nodes.new('ShaderNodeLightPath');q=t.nodes.new('ShaderNodeMath');q.operation='MULTIPLY';em=t.nodes.new('ShaderNodeEmission');em.inputs[0].default_value=(.012,.018,.035,1) if NIGHT else (1.0,.90,.78,1);em.inputs[1].default_value=1. if NIGHT else 1.05;x=t.nodes.new('ShaderNodeMixShader');L=t.links.new
    L(c.outputs['View Distance'],a.inputs[0]);L(a.outputs[0],e.inputs[0]);L(e.outputs[0],k.inputs[1]);L(k.outputs[0],q.inputs[0]);L(lp.outputs['Is Camera Ray'],q.inputs[1]);L(q.outputs[0],x.inputs[0]);L(s,x.inputs[1]);L(em.outputs[0],x.inputs[2]);L(x.outputs[0],o.inputs['Surface'])
W=[hz('w%d'%i,c) for i,c in enumerate([(.62,.56,.48),(.66,.62,.56),(.55,.44,.35),(.60,.50,.42),(.70,.67,.62)])];GLS=hz('gls',(.05,.065,.08),.08);FR=hz('fr',(.75,.75,.73));RF=hz('rf',(.45,.13,.07));LIT=hz('lit',(.2,.15,.1),.5,2.6 if NIGHT else 0);CU=hz('cu',(.42,.38,.33));RD=hz('rd',(.09,.09,.095));GR=hz('gr',(.10,.14,.04));RL=hz('rl',(.35,.36,.38),.4)
vs=[];fs=[];mi=[];MT_=[*W,GLS,FR,RF,LIT,CU,RD,GR,RL]
def Bx(a,b,m,R=None):
    n=len(vs);p=[(x,y,z) for x in(a[0],b[0]) for y in(a[1],b[1]) for z in(a[2],b[2])];vs.extend(R(q) for q in p) if R else vs.extend(p)
    for f in((0,1,3,2),(4,6,7,5),(0,4,5,1),(2,3,7,6),(0,2,6,4),(1,5,7,3)):fs.append(tuple(n+i for i in f));mi.append(m)
def bld(x,z,w,d,fl,c,yaw,base):
    ca,sa=math.cos(yaw),math.sin(yaw);T=lambda p:(x+p[0]*ca+p[2]*sa,base+p[1],z-p[0]*sa+p[2]*ca);h=fl*2.95+1.2;Bx((-w/2,0,-d/2),(w/2,h,d/2),c,T);Bx((-w/2-.35,h,-d/2-.35),(w/2+.35,h+.35,d/2+.35),7,T);Bx((-w*.15,h+.3,-d*.2),(w*.15,h+2.6,d*.2),c,T)
    for side in(0,1,2):
        L=w if side==0 else d;nb=max(2,int(L/3.1));bw=L/nb;P=(lambda u,y,o:(u,y,d/2+o)) if side==0 else (lambda u,y,o:(w/2+o,y,-u)) if side==1 else (lambda u,y,o:(-w/2-o,y,u))
        def bb(u0,u1,y0,y1,o0,o1,m):a,b=P(u0,y0,o0),P(u1,y1,o1);Bx([min(p,q) for p,q in zip(a,b)],[max(p,q) for p,q in zip(a,b)],m,T)
        for i in range(nb):
            u=-L/2+bw*(i+.5);bal=(i%3==1)
            for f in range(fl):
                y=1.2+f*2.95;ww=1.05 if bal else .72;y0,y1=(y+.1,y+2.35) if bal else (y+.95,y+2.35);lit=rnd.random()<.36;bb(u-ww-.07,u+ww+.07,y0-.07,y1+.07,-.1,.03,6);bb(u-ww,u+ww,y0,y1,-.1,.045,8 if NIGHT and lit else 5);bb(u-.03,u+.03,y0,y1,0,.06,6)
                if rnd.random()<.45:s=rnd.random()*.5;bb(u-ww+.03,u-ww*s,y0+.05,y1-.05,0,.05,9)
                if bal:
                    bb(u-1.35,u+1.35,y-.12,y+.02,0,1.15,6);bb(u-1.35,u+1.35,y+.95,y+1.02,1.10,1.15,12)
                    for k in range(9):bb(u-1.33+k*.3325-.012,u-1.33+k*.3325+.012,y,y+.97,1.11,1.14,12)
                elif rnd.random()<.18:bb(u+ww+.1,u+ww+.75,y+.4,y+.95,0,.32,6)
n=0
for row,(z,sp,f0,f1) in enumerate([(-58,23,5,8),(-92,25,8,13),(-135,27,11,16),(-190,30,14,20),(-265,34,17,25)]):
    X=int((250+row*75)/sp)
    for i in range(-X,X+1):
        if rnd.random()<.12:continue
        x=i*sp+rnd.uniform(-4,4);a=math.atan2(x,-z)*.25;bld(x,z+rnd.uniform(-8,8),rnd.uniform(14,21),rnd.uniform(12,16),rnd.randint(f0,f1),rnd.randrange(5),rnd.uniform(-.18,.18)-a,GY-1-row*.6);n+=1
Bx((-900,GY-1,-900),(900,GY-.6,60),11);Bx((-900,GY-.6,-34),(900,GY-.52,-26),10);Bx((-900,GY-.6,-86),(900,GY-.5,-78),10)
me=bpy.data.meshes.new('city');me.from_pydata([(p[0],-p[2],p[1]) for p in vs],[],fs)
for m in MT_:me.materials.append(m)
me.polygons.foreach_set('material_index',np.array(mi,'i'));o=bpy.data.objects.new('city',me);bpy.context.scene.collection.objects.link(o)
for m in('island_tree_01','tree_small_02'):asset(m,y=-500)
for o in list(bpy.data.objects):
    if o.name!='city' and o.type=='MESH':bpy.data.objects.remove(o)
for k in('island_tree_01','tree_small_02'):
    for me in LIB[k].values():
        paint(me,(1,1,1)) if not me.color_attributes.get('Col') else None
        for m in me.materials:
            if m and not m.get('hz'):haze(m);m['hz']=1
for i in range(620):
    k=rnd.choice(['island_tree_01','tree_small_02']);z=rnd.choice([rnd.uniform(-34,-28),rnd.uniform(-46,-36),rnd.uniform(-46,-36),rnd.uniform(-78,-70)]);x=rnd.uniform(-190,190);s=rnd.uniform(.95,1.45)*(1. if k[0]=='t' else 1.25)
    for n_,me in LIB[k].items():
        lo=min(v.co.y for v in me.vertices[:200]) if 0 else 0;o=bpy.data.objects.new('a',me);bpy.context.scene.collection.objects.link(o);o.matrix_world=G@M.Translation((x,GY-.7,z))@M.Rotation(rnd.random()*6.3,4,'Y')@M.Diagonal((s,s*rnd.uniform(.9,1.15),s,1))
lights(0 if NIGHT else .20,0 if NIGHT else .125);s=bpy.context.scene;q=bpy.data.objects['sun'];q.rotation_euler=(G.to_3x3()@V((-.55,.62,.56)).normalized()).to_track_quat('Z','Y').to_euler()
if NIGHT:s.world.node_tree.nodes['Background'].inputs[1].default_value=.02
s.render.engine='CYCLES';c=s.cycles;c.samples=int(sys.argv[3]);c.use_denoising=True;c.max_bounces=4;c.transparent_max_bounces=12;s.view_settings.view_transform='Standard'
cd=bpy.data.cameras.new('c');co=bpy.data.objects.new('c',cd);s.collection.objects.link(co);s.camera=co;co.matrix_world=G@M.Translation((0,1.5,.3));cd.type='PANO';cd.panorama_type='EQUIRECTANGULAR';cd.longitude_min=-PI/2;cd.longitude_max=PI/2;cd.latitude_min=math.radians(-35);cd.latitude_max=math.radians(25);cd.clip_end=2000
w=int(sys.argv[2]);s.render.resolution_x=w;s.render.resolution_y=w//3;s.render.filepath=f"{os.environ['WORK']}/{sys.argv[1]}.png";s.render.threads_mode='FIXED';s.render.threads=int(os.environ.get('TH','4'));print('bina',n,'kurulum',time.time()-t0,flush=True);bpy.ops.render.render(write_still=True);print('bitti',time.time()-t0)
