# Virtual World — Project Roadmap

This roadmap preserves the complete game vision while ordering work into achievable, verifiable milestones. Scope and design decisions should be recorded before changing core concepts.

## Phase 0 — Project foundation
- Confirm Unreal Engine 5 version and target PC hardware.
- Create the UE5 project, source-control rules, naming conventions, and baseline build.
- Establish C++ modules and Blueprint conventions.
- Add a playable test map and automated smoke-test checklist.

**Exit criteria:** project opens, compiles, runs, saves, and is versioned.

## Phase 1 — Player foundation
- Character movement, camera, interaction, collision, and animation.
- Full-screen presentation and settings.
- Character identity: player-selected name and gender presentation.
- Save/load framework with versioned data.

**Exit criteria:** a player can create, control, save, and reload a character.

## Phase 2 — Birth and household
- New-life creation and birth event.
- Random household tier: extremely poor, poor, middle class, rich, or very rich.
- Household members, home, starting resources, and neighbourhood context.
- Data-driven life-event system.

**Exit criteria:** new saves produce distinct starting households and persistent family context.

## Phase 3 — Life stages and time
- Age progression from baby through childhood, teen years, adulthood, and old age.
- Age-appropriate capabilities, needs, events, and restrictions.
- Calendar, daily schedule, and configurable simulation-time scale.
- Illness and recovery systems designed with non-graphic presentation.

**Exit criteria:** a test life can progress through defined stages with age-appropriate events.

## Phase 4 — World and movement
- A polished starter neighbourhood with roads, buildings, interiors, and public spaces.
- Streaming and world-partition strategy.
- Geographic data evaluation, licensing review, and procedural building pipeline.
- Weather, day/night, and environmental interaction.

**Exit criteria:** a stable, explorable neighbourhood with documented asset provenance.

## Phase 5 — NPC society
- NPC identities, schedules, needs, goals, and memory.
- Social interaction, friendship, reputation, and relationship progression.
- Household and community simulation.

**Exit criteria:** NPCs follow routines and respond consistently to player actions.

## Phase 6 — Education and careers
- Schooling, learning, skills, qualifications, and age-gated opportunities.
- Job search, employment, work schedules, promotions, and income.
- Multiple career paths and consequences of choices.

**Exit criteria:** education and career progression affect opportunities and finances.

## Phase 7 — Economy and ownership
- Currency, budgets, prices, saving, spending, and trading.
- Businesses, employees, operating costs, and revenue.
- Homes, vehicles, possessions, and asset ownership.
- Balancing and anti-exploit testing for the simulated economy.

**Exit criteria:** a functioning, testable economy with persistent ownership.

## Phase 8 — Relationships and family
- Dating, romance, commitment, marriage, and separation/divorce.
- Children, parenting, family ties, and generational records.
- Relationship boundaries and player-defined commitments.

**Exit criteria:** relationships and family states persist and affect life events.

## Phase 9 — Vehicles and mobility
- Vehicle ownership, traffic, driving physics, licences, and maintenance.
- Public transport and inter-region travel.
- Accessibility and performance options.

**Exit criteria:** safe, reliable travel within the initial playable region.

## Phase 10 — Law, risk, and consequences
- Crime as a player-choice system with consequences.
- Law enforcement, legal processes, reputation, and recovery paths.
- Non-graphic depiction and age-appropriate access controls.

**Exit criteria:** choices have systemic consequences without graphic presentation.

## Phase 11 — Expanded geography
- More regions and countries using streamed world cells.
- Travel systems, local culture, language/localisation, and regional economies.
- Evaluate satellite, terrain, and 3D map data against licensing and platform terms.

**Exit criteria:** additional regions can be added without breaking existing saves.

## Phase 12 — Advanced ambitions
- Aviation and space exploration as later expansion systems.
- Large-scale population and economic simulation.
- Long-duration life progression and generational play.

**Exit criteria:** advanced systems meet performance and stability budgets.

## Phase 13 — Production readiness
- Accessibility, localisation, UI/UX, audio, optimisation, QA, packaging, and release process.
- Save migration, crash recovery, profiling, and regression tests.
- Clear content, privacy, and platform compliance reviews.

**Exit criteria:** stable packaged builds and documented release criteria.

## Design and production constraints
- Preserve the original life-simulation concept; propose alternatives before changing a requirement that cannot be delivered as stated.
- Build a playable vertical slice before scaling content.
- Use original or properly licensed assets and data. Do not assume unrestricted access to worldwide satellite imagery or detailed 3D buildings.
- Measure the proposed long-playtime target through simulation and playtesting; do not promise duration without evidence.
- Keep sensitive gameplay non-graphic and apply age-appropriate safeguards.
