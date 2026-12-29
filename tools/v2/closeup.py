# yakın plan: python3 closeup.py çıktı "[[göz x,y,z, hedef x,y,z, açı],...]" örnek
import bpy,sys,os,json,math;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
bpy.ops.wm.open_mainfile(filepath=os.environ['WORK']+'/prep.blend')
from scene import *
lights();s=bpy.context.scene;s.render.engine='CYCLES';s.cycles.samples=int(sys.argv[3]);s.cycles.use_denoising=True;s.cycles.max_bounces=4;s.view_settings.view_transform='AgX';s.view_settings.exposure=.5
for i,v in enumerate(json.loads(sys.argv[2])):
    dx,dy,dz=v[3]-v[0],v[4]-v[1],v[5]-v[2];camera(*v[:3],math.atan2(dx,-dz),math.atan2(dy,math.hypot(dx,dz)),v[6] if len(v)>6 else .8,(800,600));s.render.filepath=f'{sys.argv[1]}{i}.png';bpy.ops.render.render(write_still=True)
