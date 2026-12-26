# Character pipeline decision: Option B

## Decision
Use **MakeHuman + MPFB in Blender** as the primary character creation pipeline, with Mixamo as an optional animation source. This is the best long-term choice for Virtual World because it supports creating a broad cast (different ages, body proportions, faces, skin tones and outfits) rather than shipping one static adult model and duplicating it.

## Rights
- MakeHuman and MPFB core graphical assets (base mesh, targets, skins and bundled core assets) are CC0. Exported characters made from those core assets can be used in closed-source and commercial games without attribution. Official license: https://static.makehumancommunity.org/about/license.html
- MakeHuman/MPFB software code is under AGPL/GPL-family licenses; this does not change the CC0 license of the core graphical assets. Do not copy application source into the game.
- Third-party clothes, hair, skins and props must be checked individually. Do not assume every community asset is CC0.
- Mixamo is optional, not CC0. Adobe says its characters/animations may be used royalty-free in personal, commercial and non-profit projects, including games. Keep a copy of the applicable terms and track Mixamo-derived files separately: https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html

## Production pipeline
1. Create original adult, adult-female, adult-male, teen, child and elder characters using MakeHuman/MPFB core CC0 assets.
2. Vary height, weight, facial features, hair, skin tone and everyday clothing. Create family members as distinct individuals, not color-swapped clones.
3. Build/validate a humanoid skeleton in MPFB/Blender. Confirm skin weights and neutral pose.
4. Add locomotion and everyday animation clips: idle, walk, run, turn, sit, stand, talk, eat, sleep, work, school and family interaction. Use MPFB/Rigify or optional Mixamo retargeting.
5. Export GLB/glTF for the browser prototype, preserving PBR textures, skeleton and named animation clips. Keep a separate Unreal-compatible FBX export later.
6. Test animation retargeting, scale, foot contact, skinning, texture memory and frame rate. Create lower-detail LODs and crowd limits for Android.

## Runtime integration contract
Put approved files under `docs/assets/characters/` and record exact source/license in `docs/assets/characters/ASSET_CREDITS.md`.
Expected initial GLB files:
- `adult_female.glb`
- `adult_male.glb`
- `teen_female.glb`
- `child.glb`
- `elder_female.glb`
- `elder_male.glb`

Each GLB should include a humanoid skeleton and at least idle + walk clips. The game should keep its current procedural fallback until each imported asset is validated. Never silently substitute an unlicensed model.

## Current status
This decision and asset contract are committed. No MakeHuman/Blender-generated GLB has been created or imported yet. The current browser people are still procedural stylised placeholders. Creating and validating the actual model files requires the MakeHuman/MPFB and Blender asset-export step; it must not be represented as complete until those files exist and run in the game.
