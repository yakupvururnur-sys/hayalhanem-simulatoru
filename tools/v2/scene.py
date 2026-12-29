import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import bpy
if __name__=='__main__':bpy.ops.wm.read_factory_settings(use_empty=True)
from play import *
def lights(sun=1,sky=1):
    s=bpy.context.scene;w=bpy.data.worlds.new('w');s.world=w;w.use_nodes=True;t=w.node_tree;bg=t.nodes['Background'];g=t.nodes.new('ShaderNodeTexGradient');tc=t.nodes.new('ShaderNodeTexCoord');sp=t.nodes.new('ShaderNodeSeparateXYZ');r=t.nodes.new('ShaderNodeValToRGB');mp=t.nodes.new('ShaderNodeMapRange');mp.inputs[1].default_value=-1
    t.links.new(tc.outputs['Generated'],sp.inputs[0]);t.links.new(sp.outputs[2],mp.inputs[0]);t.links.new(mp.outputs[0],r.inputs[0]);t.links.new(r.outputs[0],bg.inputs[0]);e=r.color_ramp.elements;e[0].position=.40;e[0].color=(.20,.19,.15,1);e[1].position=.56;e[1].color=(.86,.80,.72,1);q=e.new(.85);q.color=(.42,.60,.95,1);bg.inputs[1].default_value=7.*sky
    l=bpy.data.lights.new('sun','SUN');l.energy=26*sun;l.color=(1,.80,.56);l.angle=.018;o=bpy.data.objects.new('sun',l);s.collection.objects.link(o);d=G.to_3x3()@V((-.52,.50,-.70)).normalized();o.rotation_euler=d.to_track_quat('Z','Y').to_euler()
def camera(x,y,z,yaw,pitch,fov,res):
    s=bpy.context.scene;c=bpy.data.cameras.new('c');o=bpy.data.objects.new('c',c);s.collection.objects.link(o);s.camera=o;c.sensor_fit='VERTICAL';c.angle=fov;c.clip_start=.02
    o.matrix_world=G@M.Translation((x,y,z))@M.Rotation(-yaw,4,'Y')@M.Rotation(pitch,4,'X');s.render.resolution_x,s.render.resolution_y=res
def build():
    mats();loadbooks();office();partition();social();buildplay()
if __name__=='__main__':
    import time;t0=time.time();build();lights();s=bpy.context.scene;print('kurulum',time.time()-t0,'nesne',len(bpy.data.objects))
    if '--save' in sys.argv:bpy.ops.wm.save_as_mainfile(filepath=sys.argv[sys.argv.index('--save')+1])
    s.render.engine='CYCLES';s.cycles.samples=int(os.environ.get('SPP','24'));s.cycles.use_denoising=True;s.cycles.max_bounces=5;s.view_settings.view_transform='AgX';s.view_settings.exposure=-.55
    V_={'o':(1.7,1.62,4.6,.75,-.12,1.08),'s':(-.35,2.0,5.4,-.85,-.25,1.15)}
    for k in os.environ.get('CAM','os'):camera(*V_[k],(800,600));s.render.filepath=os.environ['OUT']+f'_{k}.png';bpy.ops.render.render(write_still=True);print(k,time.time()-t0)
