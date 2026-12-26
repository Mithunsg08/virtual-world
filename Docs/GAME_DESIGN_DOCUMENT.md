# Virtual World — Game Design Document

**Document status:** Living design baseline  
**Project type:** Single-player, open-world life simulation  
**Engine target:** Unreal Engine 5 (exact version to be confirmed)  
**Design principle:** Preserve the complete life-simulation vision; implement it through coherent, testable systems.

## 1. High concept

The player creates a person and experiences a simulated life from birth to old age in a persistent society. The player begins in a randomly generated household with one of five economic starting conditions. Their choices, relationships, skills, opportunities, and world events shape the life that follows.

The world should feel grounded and continuous: wealthy and poor households coexist, NPCs have their own routines and relationships, and the player's actions have consequences. The game uses original characters, locations, names, art direction, and branding.

## 2. Core player experience

1. Create a character by choosing a name and gender presentation.
2. Begin a new life as a newborn in a procedurally generated household.
3. Grow through age stages, with age-appropriate abilities and events.
4. Build skills through play, education, work, and personal choices.
5. Form friendships and romantic relationships; marry, separate, raise children, and maintain family connections.
6. Earn, save, spend, trade, operate businesses, and acquire property, vehicles, and other assets.
7. Explore an expanding world, starting with a detailed local region and later adding countries and space exploration.
8. Experience a distinct life shaped by the starting circumstances, player decisions, and simulation.

## 3. Design pillars

### A life that changes over time
Age, skills, needs, family, health, finances, and opportunities evolve. Life-stage boundaries and event conditions are data-driven.

### A society that exists beyond the player
NPCs have identities, households, schedules, needs, goals, jobs, relationships, and memories. Simulation fidelity may scale with distance from the player to protect performance.

### Meaningful choices and consequences
Choices should influence immediate outcomes and longer-term opportunities. Avoid a single mandatory path to success.

### Economic diversity
All five household tiers exist in the same world. Wealth affects starting resources and access, but does not guarantee a fixed outcome.

### A large, explorable world
Build a polished local region first. Expand through streamed regions and properly licensed geographic data. Do not assume unrestricted global 3D map data is available.

## 4. Player and life model

A character has a stable ID, display name, age in simulation days, life stage, traits, skills, needs, relationships, household membership, and life-event history. A character's display name is not its identity key.

The player begins at age zero. Early gameplay must represent infancy appropriately: the newborn is dependent on caregivers. Direct control and available interactions expand with age. The game should not force adult activities on child characters.

## 5. Starting households

Required tiers:
- Extremely poor
- Poor
- Middle class
- Rich
- Very rich

Tier selection uses configurable weighted randomness and a stored world seed. Each tier has variation in household composition, home quality, resources, and opportunities. Exact probabilities and economy values remain balancing data to be tested.

## 6. Simulation time

Use simulation days as the canonical age/time unit. Display years, months, and days in the UI. Keep simulation time separate from real-world wall-clock time. Provide configurable time scaling and pause controls. Long-term progression must be measured through playtesting rather than promised by design alone.

## 7. Core systems

- Character creation and identity
- Seeded new-life and household generation
- Calendar, ageing, and life stages
- Needs, health, and care
- NPC AI, schedules, and social memory
- Friendship and romance
- Family, parenting, and generations
- Education, skills, and careers
- Currency, budgets, trading, and businesses
- Property, vehicles, and possessions
- Law, crime, and consequences
- World streaming, weather, and day/night
- Regional and international travel
- Later aviation and space exploration
- Save/load, migrations, settings, accessibility, and localisation

## 8. World and visual direction

Aim for believable human characters, natural animation, responsive movement, convincing materials, lighting, weather, traffic, and environmental audio. The visual direction may be cinematic and contemporary but must remain an original identity rather than copying another game's characters, map, UI, assets, or branding.

## 9. Safety and content boundaries

Crime and violence may exist as fictional systems, but depiction should remain non-graphic. Apply age-appropriate restrictions to sensitive activities. Avoid graphic injury detail. Provide clear content settings and accessible options.

## 10. Technical strategy

- Unreal Engine 5.
- C++ for core simulation, data models, save systems, and performance-critical logic.
- Blueprints for iteration, presentation, and designer-authored interactions.
- Data assets/JSON for tunable definitions and content.
- World Partition/streaming for large environments where appropriate.
- Seeded random generation for reproducible testing.
- Versioned save data with migration support.
- Profiling budgets for frame time, memory, NPC count, and streaming.

## 11. Development order

1. Project foundation and playable test map.
2. Character identity and save/load.
3. New-life generation and household tiers.
4. Time, age, and life stages.
5. Starter neighbourhood and movement.
6. Caregivers, household NPCs, and needs.
7. Social relationships and events.
8. Education and careers.
9. Economy and ownership.
10. Family generations, vehicles, and wider society.
11. Law and consequences.
12. Regional expansion, travel, and advanced ambitions.
13. Optimisation, accessibility, QA, and release.

## 12. Definition of done for the first vertical slice

A packaged or locally runnable prototype in which a player can:
- Start a new life and enter a name.
- Generate a seeded household from all five possible tiers.
- Begin as a newborn with a persistent identity.
- Advance simulation time and observe age progression.
- See at least a small household with caregiver NPCs.
- Save, close, reload, and recover the same life.
- Reproduce the same generated starting profile from the same seed.

## 13. Open production decisions

These require confirmation or testing before implementation is locked:
- Unreal Engine version and target hardware.
- Camera perspective and input scheme.
- Initial playable region and art style details.
- Simulation time scale and life-stage pacing.
- Household tier weights and starting economy balance.
- Character asset strategy and licensing.
- Target platform and performance budget.
