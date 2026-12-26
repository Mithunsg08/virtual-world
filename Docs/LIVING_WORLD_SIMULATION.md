# Living World Simulation

## Goal
The world continues to advance when the player is not directly interacting with every citizen. Systems consume one shared simulation clock and update at appropriate levels of detail.

## Implemented foundation
- `UVirtualWorldTimeSubsystem` is a tickable world subsystem.
- It tracks total simulated minutes, day, year, hour and minute.
- Configurable real-seconds-per-game-minute controls simulation speed.
- Pause and set-time controls support testing and game flow.
- A daylight scalar and night flag provide inputs for lighting and ambience.
- `OnWorldTimeChanged` broadcasts clock changes for Blueprint and C++ subscribers.

## Next integration steps
1. Bind a directional light, sky atmosphere and interior lights to the daylight value.
2. Drive household needs and NPC schedule decisions from the shared clock rather than separate clocks.
3. Add citizen actors and navigation; turn selected activities into movement goals and interactions.
4. Add location schedules so citizens travel between homes, shops, schools and workplaces.
5. Add traffic agents and vehicle routes after pedestrian navigation is stable.
6. Add persistence for clock and simulation state.

## Simulation fidelity
- Near the player: full actor movement, animation, collision and interaction.
- In the same district: reduced-rate schedule, needs and relationship updates.
- Far away: aggregated household, work, economy and population updates.
- On returning to a district: reconstruct visible actors from the authoritative simulation state.

## Limits and verification
This commit adds a clock and daylight data only. It does not yet control a sky, lighting, NPCs, vehicles or traffic. The clock and subsystem lifecycle still require compilation and testing in the project's selected Unreal Engine 5 version. The 365-day year is a gameplay calendar convention, not a real-world calendar.
