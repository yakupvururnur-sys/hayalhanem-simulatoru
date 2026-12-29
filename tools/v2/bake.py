# ışık: python3 bake.py <J no> <geçiş: sky|bounce|lamp|sun> <boyut> <örnek>
import bpy,sys,os,numpy as np,time,json,math
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));W=os.environ['WORK'];k,ps,N,spp=int(sys.argv[1]),sys.argv[2],int(sys.argv[3]),int(sys.argv[4]);t0=time.time()
bpy.ops.wm.open_mainfile(filepath=W+'/prep.blend')
from scene import lights;MT=json.load(open(W+'/mats.json'))
lights(1 if ps in('bounce','sun') else 0,1 if ps=='sky' or ps=='bounce' else 0);s=bpy.context.scene
for m in bpy.data.materials:
    if m.use_nodes and m.name in MT:
        b=m.node_tree.nodes.get('Principled BSDF') or next((n for n in m.node_tree.nodes if n.type=='BSDF_PRINCIPLED'),None)
        if b is None:continue
        if ps!='lamp' and MT[m.name]['emit']:
            b.inputs['Emission Strength'].default_value=0
        for l in list(b.inputs['Normal'].links):m.node_tree.links.remove(l)
        if MT[m.name]['glass']: # cam ışığı geçirsin
            t=m.node_tree;o=next(n for n in t.nodes if n.type=='OUTPUT_MATERIAL');q=t.nodes.new('ShaderNodeBsdfTransparent');t.links.new(q.outputs[0],o.inputs['Surface'])
s.render.engine='CYCLES';c=s.cycles;c.samples=spp;c.use_adaptive_sampling=False;c.max_bounces=6;c.diffuse_bounces=5;c.glossy_bounces=1;c.sample_clamp_indirect=12;c.caustics_reflective=c.caustics_refractive=False
s.render.threads_mode='FIXED';s.render.threads=int(os.environ.get('TH','4'))
o=bpy.data.objects[f'J{k}'];bpy.ops.object.select_all(action='DESELECT');o.select_set(True);bpy.context.view_layer.objects.active=o;me=o.data;B=s.render.bake;B.use_pass_color=False;B.margin=0;B.use_clear=True
flt={'sky':{'DIRECT','INDIRECT'},'lamp':{'DIRECT','INDIRECT'},'bounce':{'INDIRECT'},'sun':{'DIRECT'}}[ps]
if ps=='sun':c.max_bounces=0
if ps=='bounce':
    s.world.node_tree.nodes['Background'].inputs[1].default_value=0
if k:
    im=bpy.data.images.new('b',N,N,float_buffer=True,is_data=True,alpha=True)
    for sl in o.material_slots:t=sl.material.node_tree;n=t.nodes.new('ShaderNodeTexImage');n.image=im;t.nodes.active=n
    me.uv_layers.active=me.uv_layers['LM']
    bpy.ops.object.bake(type='DIFFUSE',pass_filter=flt,target='IMAGE_TEXTURES',uv_layer='LM');a=np.empty(N*N*4,'f');im.pixels.foreach_get(a);a=a.reshape(N,N,4);np.save(f'{W}/kapla{k}_{N}.npy',a[...,3]>.5);a=a[...,:3]
else:
    v=me.color_attributes.new('B','FLOAT_COLOR','CORNER');me.color_attributes.active_color=v;bpy.ops.object.bake(type='DIFFUSE',pass_filter=flt,target='VERTEX_COLORS');v=me.color_attributes['B'];a=np.empty(len(me.loops)*4,'f');v.data.foreach_get('color',a);a=a.reshape(-1,4)[:,:3]
np.save(f'{W}/{ps}{k}.npy',a.astype('f2'));print(ps,k,'ortalama',a.mean((0,1)) if k else a.mean(0),'azami',a.max(),'süre',time.time()-t0)
