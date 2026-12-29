import bpy as b, math,struct
from mathutils import Vector
b.ops.wm.read_factory_settings(use_empty=True)
ivory=0xebece3; dark=0x223649; grey=0x8398a4; red=0xff5125; black=0x111924; blue=0x10d4ff
group=0
def finish(name,c,bevel=0):
 o=b.context.object;o.name=name;o['group']=group;o['rgb']=c
 mat=b.data.materials.get(str(c)) or b.data.materials.new(str(c))
 mat.diffuse_color=[((c>>i&255)/255)**2.2 for i in (16,8,0)]+[1];o.data.materials.append(mat)
 if bevel:
  m=o.modifiers.new('Edges','BEVEL');m.width=bevel;m.segments=3
 return o
def box(p,s,c,r=0,name='Panel'):
 b.ops.mesh.primitive_cube_add(size=2,location=p);o=b.context.object;o.scale=s;b.ops.object.transform_apply(location=False,rotation=False,scale=True);return finish(name,c,r)
def ball(p,s,c,name='Shell'):
 b.ops.mesh.primitive_uv_sphere_add(segments=32,ring_count=18,location=p);o=finish(name,c);o.scale=s;b.ops.object.shade_smooth();return o
def cyl(p,r,h,c,axis=1,name='Ring'):
 b.ops.mesh.primitive_cylinder_add(vertices=48,radius=r,depth=h,location=p,rotation=(0,axis*math.pi/2,0));return finish(name,c,min(.012,h*.2))
def wing(y,Y,x,X,w,W,z,Z,c):
 vs=[]
 for a,d,e,f in [(x,y,w,z),(X,Y,W,Z)]:
  for i in range(20):
   t=i*math.pi/10;vs.append((a+e*math.cos(t),d,f+.108*e*math.sin(t)))
 m=b.data.meshes.new('Airfoil');m.from_pydata(vs,[],[list(range(20)),list(range(20,40))]+[(i,(i+1)%20,20+(i+1)%20,20+i) for i in range(20)])
 o=b.data.objects.new('Wing',m);b.context.collection.objects.link(o);b.context.view_layer.objects.active=o;finish('Wing',c)
ball((0,0,0),(1.68,.32,.33),ivory)
ball((.05,0,.22),(.97,.215,.155),dark)
ball((.03,0,.267),(.85,.17,.122),grey)
for x,r,h,c in [(1.34,.211,.14,dark),(1.43,.19,.066,red),(1.5,.18,.105,black),(1.56,.155,.05,grey),(1.59,.14,.04,black),(1.62,.115,.04,blue)]:
 cyl((x,0,0),r,h,c)
ball((1.64,0,0),(.067,.106,.106),0x064071,'Optics')
ball((1.698,-.025,.032),(.012,.024,.024),0x72eaff)
ball((1.705,.01,.008),(.003,.033,.033),black)
for s in [-1,1]:
 def section(a,A,c):wing(a*s,A*s,.22-.25*a,.22-.25*A,.61-.12*a,.61-.12*A,.05+.048*a,.05+.048*A,c)
 for a,A,c in [(0,1.83,ivory),(1.83,1.89,dark),(1.89,2.05,red),(2.05,2.12,ivory),(2.12,2.49,dark)]:section(a,A,c)
 wing(2.48*s,2.56*s,-.42,-.65,.28,.11,.165,.49,red)
 wing(.05*s,.8*s,-1,-1.37,.4,.172,0,.55,grey)
 wing(.8*s,.88*s,-1.37,-1.41,.172,.14,.55,.61,red)
 for i in range(7):box((-.46-i*.06,s*(.31-.005*i),0),(.016,.009,.059),dark,.005,'Vent')
 for i in range(2):box((.66+i*.09,s*(.296-.008*i),0),(.024,.01,.074),red,.006)
 for i in range(4):box((.11-i*.031,s*(.45+i*.1),.132+i*.003),(.114,.019,.005),dark)
for x,r,c in [(-1.39,.21,dark),(-1.49,.19,grey),(-1.59,.175,red),(-1.69,.13,black)]:
 cyl((x,0,0),r,.104,c)
group=1
ball((-1.79,0,0),(.16,.115,.115),grey,'Hub')
for s in [-1,1]:
 ball((-1.77,0,.43*s),(.037,.087,.425),dark,'Propeller')
 ball((-1.77,0,.789*s),(.024,.049,.07),red,'Tip')
group=2
box((0,0,0),(.48,.58,.5),0xe6a13c,.07,'Satellite')
box((0,0,0),(.52,.6,.32),grey,.03)
box((0,0,0),(.07,1,.07),black)
for s in [-1,1]:
 box((0,1.72*s,0),(.58,.91,.036),grey)
 for i in range(4):
  for j in range(6):box((-.42+i*.28,(.97+j*.3)*s,0),(.129,.14,.044),0x164884)
cyl((0,0,.62),.32,.38,ivory,0)
ball((0,0,.86),(.65,.65,.155),ivory,'Dish')
cyl((0,0,1.14),.028,.42,dark,0)
ball((0,0,1.35),(.09,)*3,red)
group=3
for z,r,c in [(-1.21,3.2,dark),(-1.14,3,0x14c2e2),(-1.07,2.98,grey),(-1,2.9,dark)]:cyl((0,0,z),r,.075,c,0,'Plinth')
for i in range(80):
 a=math.pi*i/40;box((2.75*math.cos(a),2.75*math.sin(a),-.953),(.08 if i%5==0 else .034,.016,.009),ivory if i%5 else red).rotation_euler.z=a
b.context.view_layer.update();dg=b.context.evaluated_depsgraph_get()
with open('mesh.bin','wb') as f:
 for o in b.context.scene.objects:
  ob=o.evaluated_get(dg);m=ob.data;M=ob.matrix_world;m.calc_loop_triangles()
  for t in m.loop_triangles:
   vs=[M@m.vertices[i].co for i in t.vertices];f.write(struct.pack('ii9f',o['group'],o['rgb'],*sum([list(v) for v in vs],[])))
for o in b.context.scene.objects:
 if o['group']==2:o.location.z+=5
b.ops.wm.save_as_mainfile(filepath=b.path.abspath('//'+ 'Assets.blend') if b.data.filepath else __import__('os').path.abspath('Assets.blend'))
