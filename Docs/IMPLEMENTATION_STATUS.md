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
- [x] Browser preview: camera-follow player movement, touch joystick and tap-to-walk in a streamed-feeling neighbourhood scene (2D prototype)\n- [x] Browser preview: household groupings, citizen routines, shop/workplace/school destinations, social meetups, day/night tint, moving traffic and local save/load\n- [ ] Add a playable Unreal map and player controller
- [ ] Add character-creation UI
- [ ] Connect generated family/caregiver records to the Unreal household simulation
- [ ] Create citizen Blueprint children with meshes/animations and verify AI path following in a NavMesh test level
- [ ] Connect activity intents to building interaction points and social interactions
- [ ] Add save/load serialization and migration tests
- [ ] Bind Unreal world clock to sky, sun, ambient lighting and household/NPC simulation
- [ ] Add pedestrian navigation, shops/workplaces, social meetings and vehicle traffic

## Latest milestone: physical citizen movement foundation
The repository now contains `AVirtualWorldCitizenCharacter`, an AI-possessed `ACharacter` with relaxed/normal/brisk movement profiles and Blueprint-callable destination/activity methods. This is the code-side movement hook; it still needs a Blueprint child with a skeletal mesh/animation Blueprint, a NavMesh-enabled level, and an Unreal compile/play test. See `Docs/PLAYABLE_SLICE_SETUP.md` for the first prototype setup.

## Latest milestone: connected browser neighbourhood prototype\nThe GitHub Pages preview now has a connected 2D neighbourhood loop: camera-follow movement and touch controls; three named family households; citizens who commute between home and work/school destinations; market, cafe, office, school and park locations; tap-to-chat social interactions; moving road traffic; a day/night lighting tint; and manual plus periodic local-device saves. This is a browser prototype, not the Unreal 3D build. Buildings are destination points rather than fully interactive interiors, citizens use lightweight scripted routines rather than the full needs/relationship AI, and traffic is visual rather than a road/pathfinding simulation. Saves are local to the browser/device and are not cloud-shared.\n\n## Important
Source files committed to GitHub are not proof of a successful Unreal build. The project must be opened and compiled with the selected Unreal Engine installation. The first available Windows development machine should run the compile and automation-test checklist before more gameplay code is layered on top.


## Latest milestone: first playable economy and relationship loop
The browser prototype now supports buying five meals at the market for ₹180, eating a meal to reduce hunger, completing one paid office shift per in-game day for ₹450, and building individual friendship scores through nearby conversations. These values are included in manual and automatic local saves. Family members are spaced around their shared home/work destinations to reduce visual overlap. These are prototype rules and placeholder prices/pay; they are not yet a balanced simulation economy. The Unreal implementation remains uncompiled and separate.
