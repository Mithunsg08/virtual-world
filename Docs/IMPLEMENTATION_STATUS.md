# Implementation Status

This file distinguishes committed source from features that have actually been compiled and tested.

## Committed foundation
- [x] Unreal Engine project descriptor and C++ module skeleton
- [x] GameInstance life subsystem
- [x] New-life request and persistent-profile data structures
- [x] Five household tiers with weighted selection
- [x] Seeded generation for initial character/household IDs and starting funds
- [x] Age progression in simulation days
- [x] Life-stage boundary automation test source
- [x] Initial project configuration
- [x] Game design, roadmap, life-system, event-data, physics and living-world design documents
- [x] World clock foundation with simulated day/year, configurable time speed, pause controls, daylight scalar and change event
- [x] Neighbourhood district, building, home and resident registry
- [x] Household needs/schedules and need-based NPC activity selection (intent only)
- [x] Physical citizen character foundation with AI possession, movement profiles and NavMesh destination API
- [x] First playable neighbourhood slice setup guide

## Not yet verified
- [ ] Compile in Unreal Editor on the selected UE5 version
- [ ] Run automation tests in Unreal Editor
- [ ] Add a playable map and player controller
- [ ] Add character-creation UI
- [ ] Connect generated family/caregiver records to household simulation
- [ ] Create citizen Blueprint children with meshes/animations and verify AI path following in a NavMesh test level
- [ ] Connect activity intents to building interaction points and social interactions
- [ ] Add save/load serialization and migration tests
- [ ] Bind world clock to sky, sun, ambient lighting and household/NPC simulation
- [ ] Add pedestrian navigation, shops/workplaces, social meetings and vehicle traffic

## Latest milestone: physical citizen movement foundation
The repository now contains `AVirtualWorldCitizenCharacter`, an AI-possessed `ACharacter` with relaxed/normal/brisk movement profiles and Blueprint-callable destination/activity methods. This is the code-side movement hook; it still needs a Blueprint child with a skeletal mesh/animation Blueprint, a NavMesh-enabled level, and an Unreal compile/play test. See `Docs/PLAYABLE_SLICE_SETUP.md` for the first prototype setup.

## Important
Source files committed to GitHub are not proof of a successful Unreal build. The project must be opened and compiled with the selected Unreal Engine installation. The first available Windows development machine should run the compile and automation-test checklist before more gameplay code is layered on top.
