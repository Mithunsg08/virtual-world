# Initial Life System — Design Specification

## Purpose

Define the first playable life-generation feature. A new game creates a named player character and places them into a procedurally selected household. This is a design contract for the first Unreal Engine implementation; it is not yet an executable Unreal project.

## Player identity

The player chooses:
- Character name.
- Gender presentation, using the options supported by the character-creation implementation.
- Optional appearance settings when the character asset pipeline is ready.

The simulation stores a stable unique character ID separately from the display name. Names can be changed only through an explicit supported game action; identity references must continue using the stable ID.

## New-life flow

1. Player selects **New Life**.
2. Player enters a character name and selects gender presentation.
3. The game generates a unique world seed for this life.
4. The game selects one of five household economic tiers using configurable probabilities.
5. The game generates a household and starting neighbourhood context consistent with that tier.
6. The player begins at age zero (newborn).
7. The game records the seed and generated profile in the save so the same life can be loaded consistently.

## Household tiers

The five required tiers are:
1. Extremely poor
2. Poor
3. Middle class
4. Rich
5. Very rich

The initial probabilities and resource ranges are balancing data, not hard-coded rules. They must be tunable without recompiling gameplay code. Tier affects household resources and opportunities; it must not predetermine the player's entire future.

## Fairness and variation

- Use a seeded random number generator so a generated life can be reproduced for debugging.
- Keep probabilities and starting-resource ranges in data files.
- Avoid making every member of a tier identical. Generate variation within each tier.
- Provide a debug override for developers to force a tier and seed during testing.
- Ensure every tier can lead to multiple outcomes through player choices and world events.

## Initial data model

A generated life profile should contain:
- Schema version.
- World seed.
- Stable player character ID.
- Display name.
- Gender presentation identifier.
- Age in simulation days (initially zero).
- Household ID.
- Household tier identifier.
- Starting region/neighbourhood ID.
- Creation timestamp (for save metadata only).

A household should contain:
- Stable household ID.
- Tier identifier.
- Household member character IDs.
- Starting home/property reference.
- Starting funds and recurring income range.
- Neighbourhood reference.

Do not store real-world personal information. All generated people and locations are fictional game data.

## Age progression

The simulation uses age in game-days as its canonical value. UI may display years and months. Age-stage boundaries are data-driven and should be tuned through playtesting. See `../Data/life_stages.json`.

## Save compatibility

Every persisted profile must include a schema version. When the schema changes, add a migration path rather than silently discarding older saves.

## Acceptance criteria for the first implementation

- Player can enter a name and select gender presentation.
- New Life creates a stable character ID and world seed.
- One of the five household tiers is selected from configurable weights.
- The generated profile starts at age zero.
- The profile can be saved and loaded without changing its generated identity or household.
- A debug option can reproduce a profile from its seed.
