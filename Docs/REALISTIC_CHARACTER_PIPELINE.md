# Realistic Human Character Asset Pipeline

## Goal
Replace the prototype's procedural placeholder people with diverse, natural-looking, game-ready human characters. Do not describe the current meshes as realistic humans.

## Preferred rights-safe source
- MakeHuman / MPFB core graphical assets: CC0. The official license page says the core assets and derivatives can be used without payment, copyright notice, or attribution.
- Official license: https://static.makehumancommunity.org/about/license.html
- MakeHuman Community: https://www.makehumancommunity.org/

## Rigging and animation
- Adobe Mixamo is free with an Adobe ID. Adobe states that its characters and animations may be used royalty-free in personal, commercial and non-profit projects, including video games.
- Official FAQ: https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html
- Mixamo is not a CC0 source. Keep its terms distinct from the CC0 MakeHuman meshes. Save exported character/animation files locally and preserve the applicable terms.
- Candidate pipeline: generate distinct adult, teen and child body types and clothing in MakeHuman; export clean neutral-pose meshes; rig/animate compatible humanoids; export GLB/FBX; test skinning, scale, materials, animation clips and mobile performance; bundle approved assets under docs/assets/characters/.

## Additional CC0 realistic GLB candidates
- Mint Realistic Human: https://mint.gg/free-3d-models/realistic-human
- Mint Realistic Person: https://mint.gg/free-3d-models/realistic-person
- Mint Realistic Man: https://mint.gg/free-3d-models/realistic-man
The model pages state CC0 1.0 and commercial reuse without attribution. The static GLBs are approximately 19k triangles and include textures. The pages also advertise a free animated variant with 17 bones and 16 motions; verify the animated file's exact download and license metadata before bundling it in the game.

## Integration gates
1. Obtain the actual model files and preserve their license/source records.
2. Inspect model topology, texture maps, scale, skeleton, and animation clip names.
3. Rig distinct family members and NPC archetypes; do not clone one identical male mesh for the whole population.
4. Add idle, walk, run, sit, eat, talk, sleep, work, school and family-interaction clips where available.
5. Use LODs, compressed textures and a small active crowd budget for Android.
6. Test on the browser preview and target Android hardware before calling the characters production-ready.

## Current state
No external human model files have been added to the repository yet. The browser still uses procedural stylised people. This document records candidate sources and the integration plan; it does not claim that the asset pipeline is complete.
