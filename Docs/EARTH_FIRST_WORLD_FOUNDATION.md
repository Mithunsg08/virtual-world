# Earth-First World Foundation

**Production direction — supersedes the old top-down neighbourhood as the game's visual starting point.**

## Opening sequence

1. **Planet formation:** the player sees the planet before controlling a person. The world is established first: oceans, continents, atmosphere, landforms, rivers and climate.
2. **World development:** move from the planet view into a continuous explorable region. Build natural terrain before infrastructure: hills, valleys, forests, grasslands, rivers and coastlines.
3. **Civilisation layer:** roads, realistic road markings, local streets, junctions, bridges, multi-lane highways, footpaths, homes, schools, hospitals, shops, workplaces and public spaces belong to the terrain rather than appearing as disconnected menu locations.
4. **Birth:** the player names a child and begins as a newborn in a generated household. Caregivers provide care; the newborn is not treated as an adult avatar. Age-appropriate control and interactions unlock as the child grows.
5. **Life simulation:** only after birth does the main life experience begin: family, needs, growth, education, relationships, work, travel and society.

## Visual target

- Grounded, believable Earth geography and scale cues.
- Natural materials, terrain variation, vegetation density, water, atmosphere, shadows, weather and a day/night cycle.
- Human characters must ultimately use high-quality licensed or original rigged 3D models, realistic proportions, skin/hair/clothing materials, facial animation and motion-captured or carefully authored movement.
- Vehicles and traffic need correct road lanes, junction logic, speed differences, signals, pedestrian crossings and collision avoidance.
- Roads and highways must be physically integrated with terrain, with shoulders, barriers, markings, signs, lighting, ramps and bridges.
- The world must be navigable on touch devices and keyboard/controller, with adjustable camera and accessibility options.

## Prototype status and honest limitations

The Earth-first browser scene is an early visual/interaction scaffold. It uses procedural Three.js geometry for a planet, terrain, water, vegetation, buildings, roads, a highway and placeholder human figures. It is **not** a photorealistic game, not a complete Earth simulation, and not the final Unreal Engine world. The current human meshes are temporary placeholders. The scene does not yet include production terrain streaming, physically accurate planet generation, detailed road networks, realistic character rigs/animations, full birth-care gameplay, or persistent online multiplayer.

The Unreal Engine 5 C++ project remains the intended production foundation for the full game. The browser scene is a lightweight mobile-accessible preview and a place to validate the opening experience; it must not be mistaken for the final rendering target.

## Build order from this direction

1. Planet presentation and Earth formation opening.
2. Regional terrain, water, vegetation and environmental lighting.
3. Real road network and highway engineering integrated with terrain.
4. Town/city layout and buildings with believable scale.
5. High-quality human character pipeline and animation.
6. Household generation, birth, caregivers and newborn needs.
7. Growth and age-gated player control.
8. Persistent NPC society, traffic, economy and the wider life systems.
