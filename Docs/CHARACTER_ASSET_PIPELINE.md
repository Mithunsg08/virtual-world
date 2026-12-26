# Character asset pipeline

## Selected toolchain
Use Blender + MPFB (MakeHuman Plugin for Blender) as the editable human-authoring pipeline. MPFB is free/open source; its bundled core graphical assets (base mesh, targets, skins, rigs and poses) are CC0, while the MPFB add-on code is GPLv3. MakeHuman's application code has a separate AGPL license. The license of every third-party clothing, hair, texture or animation asset must be checked separately.

Official references:
- MPFB overview and install: https://static.makehumancommunity.org/mpfb/index.html
- MPFB license FAQ: https://static.makehumancommunity.org/mpfb/faq/is_it_really_free.html
- Export preparation: https://static.makehumancommunity.org/mpfb/docs/exporting.html
- Blender: https://www.blender.org/

## Generate the browser prototype's first rigged assets
From the repository root on a computer with Blender installed:

```bash
blender -b -P tools/blender/generate_characters.py
```

The script writes `docs/assets/characters/adult.glb`, `child.glb`, `elder.glb`, and `manifest.json`. These are original procedural starter meshes with a simple humanoid armature and a walk action. They are a technical integration baseline, not photorealistic scanned humans or finished art.

## Replacing the starter assets
1. Install MPFB from Blender's Extensions platform.
2. Create varied adult, child and elder characters with distinct body proportions, facial features, hair and clothing.
3. Use the MPFB GameEngine material and GameEngine rig when exporting to glTF/GLB. Follow the official export-copy/bake guidance.
4. Keep a source file and a per-asset license record. MPFB bundled graphical assets are CC0; third-party assets retain their own terms.
5. Keep GLB textures embedded or in the GLB; check mobile file size and texture memory.
6. Validate each GLB in Blender and a browser viewer before replacing the fallback.

## Current integration status
The repository contains a Blender batch generator. The actual generated GLBs require Blender execution and are not checked in by this commit. The browser still uses procedural fallback humans until the generated assets are created and integrated. This environment cannot run Blender or manually validate the resulting GLBs or Android rendering.
