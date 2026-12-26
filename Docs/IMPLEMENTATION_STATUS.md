# Implementation Status

## Current browser prototype
A mobile-first Three.js life-simulation prototype for a US audience. The fictional neighbourhood is a starting slice, not a complete US world.

### Implemented
- Earth formation, regional terrain, river, trees, homes, roads, highway and traffic.
- Birth opening, age progression, needs, school-study action, work, meals, sleep and local save/load.
- US-facing interface copy, USD display and a fictional American household (Olivia, James and Emma).
- Procedural human meshes with facial features, clothing and articulated shoulder/hip joints; player and citizens have basic walk cycles.
- Six background citizens follow waypoint loops through the neighbourhood.
- Family members follow a weekday routine: the mother cares for the household and shops, the father travels to work, and the sister travels to school; they return home for evening and overnight routines.
- Family-time interaction increases family bond and happiness, advances the clock by an hour, and triggers greeting gestures when family members are nearby.
- The family status HUD displays the mother's current routine.
- Mobile joystick and touch action buttons remain available; the follow camera frames the player more closely.

- Added a GTA-inspired local neighbourhood map with a full-screen map, mini-map, named POI list (home, school, grocery store, offices, hospital, park and library), player marker, waypoint selection and dotted route guide. The grocery interaction is now located at the mapped market destination. The map is schematic and covers the current prototype region, not a real US city map.

- Added a Blender batch generator at `tools/blender/generate_characters.py` that creates original adult, child and elder humanoid GLB starter models with a basic armature and walk action when run on a computer with Blender installed. Added `Docs/CHARACTER_ASSET_PIPELINE.md` with licensing distinctions, generation command and replacement workflow.

### Still missing / untested
- Added an optional GLTFLoader path: when `docs/assets/characters/manifest.json` and the referenced GLBs exist, the browser loads and clones the selected rigged model and plays its walk clip; the procedural people remain the fallback. Added a GitHub Actions workflow that installs Blender on a runner, executes the generator, validates GLB headers and file sizes, and commits generated assets to `main`. Its first run has not yet been verified; until it succeeds, the live preview still displays the procedural fallback. The starter generator itself is not a photorealistic character solution. Mixamo is a free, royalty-free animation/auto-rig option for commercial games, but its terms are not CC0 and must be tracked separately.
- Facial expression systems, lip-sync, detailed animation blending, robust collision-aware navigation, voice and believable conversational AI.
- Family routines use simplified fixed weekday schedules and direct movement; no real pathfinding, school attendance system, workplace simulation, or dynamic family decision-making.
- Full US-specific world detail: authentic city/neighbourhood layouts, state/city identity, zoning, emergency services, US road signage and licensed vehicle assets.
- Actual school timetables, lessons, exams, teachers, job progression, taxes, banking, detailed housing interiors and multi-generation simulation.
- Map code passed JavaScript syntax validation and its referenced DOM IDs were checked. GitHub Pages deployment #33 succeeded, including the JavaScript syntax-check and Deploy steps. Map behavior has not yet been manually tested on Android or desktop.
- Manual Android/desktop testing, Unreal Engine compilation, multiplayer and cloud persistence remain untested/not implemented.

### Product direction
Target audience: US players. Use US English, US dollars, and familiar US suburban/urban environments. The current fictional suburb is a placeholder and should not be presented as a complete representation of the United States.
