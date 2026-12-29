# sahneyi kurar, ışık haritası açılımını yapar, malzemeye göre birleştirir ve kaydeder
import sys,os,time,json;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import bpy;bpy.ops.wm.read_factory_settings(use_empty=True)
from scene import *
t0=time.time();build();dg=bpy.context.evaluated_depsgraph_get();O=[o for o in bpy.data.objects if o.type=='MESH' and o.name in bpy.context.scene.objects]
lmv=lambda o:o['lm']
L={0:[],1:[],2:[],3:[]};D={}  # 0 köşe ışığı, 1 Ofis 1, 2 Sosyal Medya
for o in O:
    me=bpy.data.meshes.new_from_object(o.evaluated_get(dg),preserve_all_data_layers=True,depsgraph=dg);mw=o.matrix_world.copy();me.transform(mw)
    if o.get('dyn') or o.get('aux'):
        q=bpy.data.objects.new('g',me);bpy.context.scene.collection.objects.link(q);D.setdefault(o['dyn'] if o.get('dyn') else '_zemin',[]).append(q);bpy.data.objects.remove(o);continue
    far=mw.translation.x<-100
    if lmv(o)>0 and not far:
        bm=bmesh.new();bm.from_mesh(me);bm.normal_update();dl=[]
        for f in bm.faces:
            q=GI.to_3x3()@f.normal;p=GI@f.calc_center_median()
            if (p.z<-.2 and q.z<-.5) or (p.x>7.1 and q.x>.5) or (p.x<-7.1 and q.x<-.5) or (p.z>6.1 and q.z>.5) or (p.y>2.999 and q.y>.5) or (p.y<.0004 and q.y<-.5):dl.append(f)
        bmesh.ops.delete(bm,geom=dl,context='FACES')
        if len(bm.faces)==0:bm.free();bpy.data.objects.remove(o);continue
        if o.name.startswith('floor'):bmesh.ops.remove_doubles(bm,verts=bm.verts,dist=.0005)
        bm.to_mesh(me);bm.free()
    if mw.determinant()<0:me.flip_normals()
    c=np.empty(len(me.vertices)*3,'f');me.vertices.foreach_get('co',c);c=c.reshape(-1,3);lm=o['lm'];n=bpy.data.objects.new('g',me);bpy.context.scene.collection.objects.link(n)
    em=any(MATS[m.name]['emit'] or MATS[m.name]['glass'] for m in me.materials);k=0 if lm<=0 or em else (3 if far else 1 if c[:,0].mean()>0 else 2);n['ch']=o.get('ch',0);n['d']=float(lm)*max(1.,min(4.,.5/max(float((c.max(0)-c.min(0)).max()),.01)));n['fl']=1 if o.name.startswith('floor') else 0;n['bx']=1 if o.name.startswith('box') else 0;L[k].append(n);bpy.data.objects.remove(o)
import collections;CT=collections.Counter()
for o in L[0]:
    for p in o.data.polygons:CT[o.data.materials[p.material_index].name]+=len(p.vertices)-2
print(CT.most_common(14))
print('uygula',time.time()-t0,[len(l) for l in L.values()],flush=True)
def sel(l):
    bpy.ops.object.select_all(action='DESELECT')
    for o in l:o.select_set(True)
    bpy.context.view_layer.objects.active=l[0]
for n_,l in D.items():
    sel(l);bpy.ops.object.join();j=bpy.context.view_layer.objects.active;j.name='D_'+n_ if n_!='_zemin' else '_zemin'
    if n_!='_zemin':j.hide_render=True;print(j.name,sum(len(p.vertices)-2 for p in j.data.polygons),end=' ')
for k in(0,1,2,3):
    for o in L[k]:
        me=o.data;u=me.uv_layers.new(name='LM',do_init=False);c_=me.uv_layers.get('LMc')
        if c_:z=np.empty(len(me.loops)*2,'f');c_.data.foreach_get('uv',z);me.uv_layers['LM'].data.foreach_set('uv',z);me.uv_layers.remove(me.uv_layers['LMc'])
        u=me.uv_layers['LM'];me.uv_layers.active=u
        for a in me.color_attributes:
            if a.name=='Col':me.color_attributes.active_color=a
    if k:
        for o in L[k]:
            me=o.data;sel([o]);bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');None if o['ch'] else (bpy.ops.uv.cube_project(cube_size=1) if o['fl'] or o['bx'] else bpy.ops.uv.smart_project(angle_limit=math.radians(66),island_margin=0,scale_to_bounds=False,area_weight=0));bpy.ops.object.mode_set(mode='OBJECT')
            n=len(me.loops);uv=np.empty(n*2,'f');U=me.uv_layers['LM'];U.data.foreach_get('uv',uv);me.calc_loop_triangles();t=np.empty(len(me.loop_triangles)*3,'i');me.loop_triangles.foreach_get('loops',t);w=uv.reshape(-1,2)[t.reshape(-1,3)];p,q=w[:,1]-w[:,0],w[:,2]-w[:,0];a=np.abs(p[:,0]*q[:,1]-p[:,1]*q[:,0]).sum()/2;A=sum(p.area for p in me.polygons)
            uv*=math.sqrt(A/max(a,1e-12))*o['d']*.02;U.data.foreach_set('uv',uv)
    sel(L[k]);bpy.ops.object.join();j=bpy.context.view_layer.objects.active;j.name=f'J{k}'
    if k:
        bpy.ops.object.mode_set(mode='EDIT');bpy.ops.mesh.select_all(action='SELECT');bpy.ops.uv.select_all(action='SELECT') if 0 else None
        bpy.context.scene.tool_settings.use_uv_select_sync=True
        bpy.ops.uv.pack_islands(udim_source='CLOSEST_UDIM',rotate=True,rotate_method='CARDINAL',scale=True,margin_method='FRACTION',margin=.0019,shape_method='AABB');bpy.ops.object.mode_set(mode='OBJECT')
    me=j.data;tr=sum(len(p.vertices)-2 for p in me.polygons);n=len(me.loops);uv=np.empty(n*2,'f');me.uv_layers['LM'].data.foreach_get('uv',uv);print(f'J{k}',tr,'üçgen',uv.min(),uv.max(),time.time()-t0,flush=True)
json.dump(dict(dyn=list(DYN),spawn=SPAWN),open(os.environ['WORK']+'/esya.json','w'));json.dump(MATS,open(os.environ['WORK']+'/mats.json','w'));bpy.ops.wm.save_as_mainfile(filepath=os.environ['WORK']+'/prep.blend',compress=False)
