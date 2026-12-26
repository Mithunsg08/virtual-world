# Character System

## Purpose
Define persistent identity, appearance presets, personality, attributes, and family relationships for player and NPC characters.

## Character identity
Every character receives a stable GUID. Display names are labels and must never be used as database keys. Character records are versioned. Relationships reference GUIDs so name changes do not break family history.

## Attributes
The initial attribute model contains health, energy, happiness, confidence, intelligence, creativity, and fitness on a 0–100 scale. Values are gameplay abstractions, not medical assessments. Attributes change through life events, care, education, activities, and simulation conditions. Clamp values at system boundaries.

## Personality
NPCs receive a small set of personality traits and continuous tendencies such as sociability, risk tolerance, and emotional stability. Traits influence preferences and decision weights, not deterministic destiny. The player character can develop traits through experiences where appropriate.

## Appearance
Appearance is represented by asset identifiers: body type, skin material, hairstyle, outfit. The data model is intentionally separate from meshes and materials so the project can change character asset providers without rewriting save data. Appearance options must be built from licensed assets and tested for animation compatibility.

## Family and caregivers
A household contains member character IDs. Family links use explicit relationship identifiers such as parent, guardian, sibling, grandparent, partner, and child. Newborn players require at least one generated caregiver/guardian record in the initial prototype. The initial implementation creates lightweight household-member records; full NPC character entities, schedules, AI, and visual representations are subsequent milestones.

## Seeded generation
Use a single FRandomStream derived from the new-life seed for all generated starting profile data. Given the same seed and same generation version, generated traits, attributes, household tier, and starting household records should be reproducible. Keep generation versioned so future algorithm changes do not corrupt old saves.

## Age-appropriate simulation
A newborn is dependent on caregivers. Do not give baby characters adult movement, employment, romance, or other adult interactions. Capabilities and available interactions are determined by life stage.

## Acceptance criteria
- Every new life has stable character and household IDs.
- Starting attributes are in valid ranges.
- Personality values and traits are generated reproducibly from the seed.
- The newborn has at least one caregiver/guardian household member.
- Family links reference stable IDs.
- Appearance is stored as asset IDs rather than hard-coded mesh pointers.
- Existing life generation and age-stage tests continue to pass.