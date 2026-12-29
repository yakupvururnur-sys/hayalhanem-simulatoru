# hareketli modelleri gösterir: python3 show.py çıktı "ad:x:y:z:yaw,..." "[[göz,hedef,açı],...]" örnek
import bpy,sys,os,json,math;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
bpy.ops.wm.open_mainfile(filepath=os.environ['WORK']+'/prep.blend')
from scene import *
for q in filter(None,sys.argv[2].split(',')):
    n,x,y,z,a=q.split(':');o=bpy.data.objects['D_'+n].copy();bpy.context.scene.collection.objects.link(o);o.hide_render=False;o.matrix_world=G@M.Translation((float(x),float(y),float(z)))@M.Rotation(float(a),4,'Y')@GI
lights();s=bpy.context.scene;s.render.engine='CYCLES';s.cycles.samples=int(sys.argv[4]);s.cycles.use_denoising=True;s.cycles.max_bounces=5;s.view_settings.view_transform='AgX';s.render.threads_mode='FIXED';s.render.threads=int(os.environ.get('TH','4'))
for i,v in enumerate(json.loads(sys.argv[3])):
    s.view_settings.exposure=v[7] if len(v)>7 else 0;dx,dy,dz=v[3]-v[0],v[4]-v[1],v[5]-v[2];camera(*v[:3],math.atan2(dx,-dz),math.atan2(dy,math.hypot(dx,dz)),v[6],(800,600));s.render.filepath=f'{sys.argv[1]}{i}.png';bpy.ops.render.render(write_still=True)
