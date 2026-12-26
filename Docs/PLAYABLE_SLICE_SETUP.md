# First Playable Neighbourhood Slice

This is the shortest path from the committed code foundation to a first local Unreal Editor prototype. It is a setup recipe, not a claim that a playable build already exists.

## Required environment

- Windows PC with a supported Unreal Engine 5 installation.
- Visual Studio with the Game development with C++ workload.
- Git access to this repository.
- Enough disk space for the Unreal Engine installation and project assets.

The current source has not yet been compiled against a specific UE5 minor version. Compile errors, API adjustments and asset setup may still be required.

## What this slice is intended to demonstrate

1. A controllable player character in a small neighbourhood test map.
2. A few visible citizen Blueprint children based on `AVirtualWorldCitizenCharacter`.
3. Citizens moving between hand-placed destinations using Unreal navigation.
4. The world clock advancing and exposing time-of-day data.
5. A small residential block, shop, park and workplace represented by simple greybox meshes.

## Editor setup

1. Clone `Mithunsg08/virtual-world` on the Windows development PC.
2. Open `VirtualWorld.uproject` with the intended UE5 version and allow project files to be generated.
3. Generate Visual Studio project files if prompted, then build the Editor target in Development Editor configuration.
4. Create a level named `LV_NeighbourhoodPrototype`.
5. Add a large floor, simple building blocks, a Player Start and a Nav Mesh Bounds Volume covering all walkable ground.
6. Press P in the viewport and confirm walkable areas are shown in green. If not, fix collision and navigation bounds.
7. Create a Blueprint child of `AVirtualWorldCitizenCharacter`, assign a mannequin skeletal mesh and a compatible locomotion Animation Blueprint, then place several citizens in the level.
8. Ensure the citizens have AI possession enabled. Use Blueprint to call `MoveToWorldLocation` with destinations on the green NavMesh, or call `SetActivityAndMove` with an activity such as `Shop`, `Work`, `GoHome` or `Socialise`.
9. Set a suitable GameMode and PlayerController, then configure player input using the Enhanced Input system or the project's chosen input setup.
10. Play in Editor and verify player movement, citizen path following, collision and frame rate.

## Important navigation rules

- Destinations must be reachable points on the NavMesh.
- A citizen needs a valid AI controller. The C++ class requests a default AIController when spawned or placed.
- A mesh and animation Blueprint are content assets and are not included in this code-only milestone.
- The activity field is an intent label. This class does not yet make a citizen enter a shop, use furniture, converse, or change needs.
- For a real neighbourhood, add interaction points to buildings and use those points as destinations rather than sending citizens to building centres.

## What is still needed before calling this a game

- A verified compile and automation-test run on the chosen UE5 version.
- A player character/controller and complete input mapping.
- Character creation and life-start UI.
- Save/load and persistent world state.
- Activity scheduling that connects the world clock, household needs and citizen actors.
- Interaction systems for shops, workplaces, homes and social conversations.
- Animation, audio, original character art, environment art, vehicles, traffic and optimisation.
- Packaged Windows build and device testing.

## Mobile reality

The project is currently an Unreal C++ source repository, not an Android installable game. Android can be used to review GitHub and design progress, but a Windows Unreal development environment is needed to compile and package the first Android APK. Mobile performance, touch controls, memory budgets and Android packaging must be validated separately.
