"""
Generate Virtual World starter human GLBs with Blender's bundled Python API.

Run from the repository root:
  blender -b -P tools/blender/generate_characters.py

Generated files are original procedural starter assets. They are not scans or photorealistic.
MakeHuman/MPFB CC0 assets can replace these later; see Docs/CHARACTER_ASSET_PIPELINE.md.
"""
import bpy, math, json, os
from mathutils import Vector

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "docs", "assets", "characters")
os.makedirs(OUT, exist_ok=True)

def clear_scene():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)
    for datablocks in (bpy.data.meshes, bpy.data.curves, bpy.data.armatures, bpy.data.actions, bpy.data.materials):
        for block in list(datablocks):
            if block.users == 0:
                datablocks.remove(block)

def material(name, color, roughness=0.78):
    m=bpy.data.materials.new(name); m.diffuse_color=(*color,1); m.use_nodes=True
    bs=m.node_tree.nodes.get("Principled BSDF"); bs.inputs["Base Color"].default_value=(*color,1)
    bs.inputs["Roughness"].default_value=roughness
    return m

def bone_rig():
    data=bpy.data.armatures.new("VW_HumanoidRig"); rig=bpy.data.objects.new("VW_HumanoidRig",data); bpy.context.collection.objects.link(rig)
    bpy.context.view_layer.objects.active=rig; rig.select_set(True); bpy.ops.object.mode_set(mode='EDIT')
    bones={}
    specs=[
      ("root",(0,0,0),(0,0,.92),None),("spine",(0,0,.92),(0,0,1.35),"root"),
      ("chest",(0,0,1.35),(0,0,1.57),"spine"),("neck",(0,0,1.57),(0,0,1.69),"chest"),
      ("head",(0,0,1.69),(0,0,1.98),"neck"),
      ("upper_arm.L",(.19,0,1.52),(.38,0,1.27),"chest"),("forearm.L",(.38,0,1.27),(.39,0,1.02),"upper_arm.L"),
      ("upper_arm.R",(-.19,0,1.52),(-.38,0,1.27),"chest"),("forearm.R",(-.38,0,1.27),(-.39,0,1.02),"upper_arm.R"),
      ("thigh.L",(.12,0,.92),(.14,0,.52),"root"),("shin.L",(.14,0,.52),(.14,0,.12),"thigh.L"),
      ("thigh.R",(-.12,0,.92),(-.14,0,.52),"root"),("shin.R",(-.14,0,.52),(-.14,0,.12),"thigh.R")]
    for name,head,tail,parent in specs:
        b=data.edit_bones.new(name); b.head=head; b.tail=tail; bones[name]=b
        if parent: b.parent=bones[parent]
    bpy.ops.object.mode_set(mode='OBJECT'); rig.show_in_front=True
    return rig

def ellipsoid(name, loc, scale, mat, rig, bone, segments=24):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=segments, ring_count=16, location=loc)
    o=bpy.context.object; o.name=name; o.scale=scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    o.data.materials.append(mat)
    for p in o.data.polygons: p.use_smooth=True
    vg=o.vertex_groups.new(name=bone); vg.add(list(range(len(o.data.vertices))),1.0,'REPLACE')
    o.parent=rig; mod=o.modifiers.new("Humanoid deformation","ARMATURE"); mod.object=rig
    return o

def make_character(kind):
    clear_scene()
    rig=bone_rig()
    skin=material("Skin - warm natural",(.48,.29,.21))
    shirt=material("Everyday cotton shirt",(.12,.28,.42))
    pants=material("Denim",(.055,.09,.15))
    hair=material("Hair",(.055,.035,.025))
    shoes=material("Shoes",(.025,.03,.035))
    eye=material("Eyes",(.025,.018,.014),.3)
    # Adult proportions: ~1.98 m, shoulders narrower than chest, articulated limbs.
    if kind=="child":
        factor=.78
    elif kind=="elder":
        factor=.98
    else:
        factor=1.0
    ellipsoid("Pelvis",(0,0,.91*factor),(.22,.13,.17),pants,rig,"root")
    ellipsoid("Torso",(0,0,1.32*factor),(.27,.145,.39),shirt,rig,"chest")
    ellipsoid("Neck",(0,0,1.62*factor),(.075,.075,.12),skin,rig,"neck")
    ellipsoid("Head",(0,-.005,1.81*factor),(.145,.14,.19),skin,rig,"head")
    ellipsoid("Hair cap",(0,.005,1.91*factor),(.15,.145,.095),hair,rig,"head")
    for side in (-1,1):
        suffix="L" if side>0 else "R"
        ellipsoid("Ear."+suffix,(side*.145,-.002,1.81*factor),(.035,.045,.06),skin,rig,"head",16)
        ellipsoid("Eye."+suffix,(side*.055,-.137,1.84*factor),(.021,.012,.018),eye,rig,"head",16)
        ellipsoid("UpperArm."+suffix,(side*.285,0,1.39*factor),(.095,.105,.23),shirt,rig,"upper_arm."+suffix)
        ellipsoid("Forearm."+suffix,(side*.385,0,1.14*factor),(.072,.078,.19),skin,rig,"forearm."+suffix)
        ellipsoid("Hand."+suffix,(side*.39,-.005,.98*factor),(.065,.05,.085),skin,rig,"forearm."+suffix)
        ellipsoid("Thigh."+suffix,(side*.13,0,.70*factor),(.115,.12,.25),pants,rig,"thigh."+suffix)
        ellipsoid("Shin."+suffix,(side*.14,0,.31*factor),(.075,.085,.23),pants,rig,"shin."+suffix)
        ellipsoid("Shoe."+suffix,(side*.14,-.045,.09*factor),(.09,.16,.065),shoes,rig,"shin."+suffix)
    # Neutral T-pose-derived idle and alternating walk cycle.
    bpy.context.view_layer.objects.active=rig; rig.select_set(True)
    for obj in bpy.context.selected_objects:
        if obj != rig: obj.select_set(False)
    bpy.ops.object.mode_set(mode='POSE')
    for frame in (1,13,25):
        bpy.context.scene.frame_set(frame)
        for name in ("upper_arm.L","upper_arm.R","thigh.L","thigh.R","shin.L","shin.R"):
            pb=rig.pose.bones[name]; pb.rotation_mode='XYZ'
            if frame==1: pb.rotation_euler=(0,0,0)
            elif frame==13:
                if name.endswith(".L"): pb.rotation_euler.x=.45 if "thigh" in name else -.3
                else: pb.rotation_euler.x=-.45 if "thigh" in name else .3
            else: pb.rotation_euler=(0,0,0)
            pb.keyframe_insert(data_path="rotation_euler",frame=frame,group=name)
    walk=rig.animation_data.action; walk.name="Walk"
    bpy.ops.object.mode_set(mode='OBJECT')
    # Export GLB with armature and mesh parts; all geometry is original generated content.
    bpy.ops.object.select_all(action='DESELECT')
    for obj in bpy.context.scene.objects:
        if obj==rig or obj.parent==rig: obj.select_set(True)
    rig.select_set(True); bpy.context.view_layer.objects.active=rig
    result = bpy.ops.export_scene.gltf(filepath=os.path.join(OUT,kind+".glb"),export_format='GLB',use_selection=True,export_animations=True)
    if 'FINISHED' not in result:
        raise RuntimeError(f"GLB export failed for {kind}: {result}")
    return

for category in ("adult","child","elder"):
    make_character(category)

manifest={"license":"Original procedural starter geometry generated by this repository's Blender script; no third-party character meshes included.","models":{"adult":"adult.glb","child":"child.glb","elder":"elder.glb"},"animationClips":["Walk"],"generatedBy":"tools/blender/generate_characters.py","note":"Starter rigged meshes, not photorealistic. Replace/augment with individually licensed MakeHuman/MPFB exports after review."}
with open(os.path.join(OUT,"manifest.json"),"w",encoding="utf-8") as f: json.dump(manifest,f,indent=2)
print("Generated Virtual World starter human GLBs in",OUT)
