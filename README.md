# Virtual World

## Play the browser prototype

**[Open Virtual World — Earth & Life](https://mithunsg08.github.io/virtual-world/)** (mobile-friendly prototype). If GitHub Pages shows this README instead, open the link above directly.

A long-term life-simulation project for US players, beginning with a mobile browser prototype. The current prototype uses US English and USD; realistic human assets and full US-world simulation are still in development.

## Vision

Virtual World is an original, realistic life simulator in which a player creates a character, is born into a procedurally selected family and economic background, and experiences a changing life from infancy through old age. Choices shape relationships, education, work, wealth, health, family, and the wider world.

The project aims for a grounded, immersive presentation and a large connected world. It will be developed in tested milestones rather than attempting every system at once.

## Core pillars

- **A complete life:** birth, childhood, education, adulthood, ageing, and old age.
- **Different beginnings:** extremely poor, poor, middle-class, rich, and very-rich household circumstances.
- **Consequences:** choices influence skills, opportunities, relationships, finances, and later events.
- **Living society:** NPCs, friends, romance, marriage, children, separation, and family systems.
- **Economy:** jobs, businesses, trading, game currency, savings, property, vehicles, and other assets.
- **A broad world:** neighbourhoods first, then regions, countries, travel, and eventually space exploration.
- **Player freedom:** lawful and unlawful paths, with violence handled non-graphically and appropriate age gating.
- **Original identity:** original characters, names, locations, assets, and branding.

## Development approach

The first deliverable is a small, playable Unreal Engine 5 foundation. Systems will be added incrementally, with version control and testable milestones. The full-world ambition will be approached through streamed regions and licensed or appropriately sourced geographic data; exact worldwide 3D coverage is not assumed.

## Planned technology

- Unreal Engine 5
- C++ for foundational systems and performance-sensitive gameplay
- Blueprints for iteration and designer-facing logic
- Git/GitHub for version control and documentation
- Data-driven definitions for life events, jobs, household tiers, and economy rules

The exact engine version, target hardware, plugins, and asset pipeline will be selected after the development computer is confirmed.

## Repository structure (planned)

```
.
├── README.md
├── Docs/
│   ├── PROJECT_ROADMAP.md
│   └── TECHNICAL_DESIGN.md
├── Config/
├── Content/
└── Source/
```

Unreal-generated folders and project files will be added when the desktop development environment is ready.

## Current status

- [x] GitHub repository connected
- [x] Initial project vision documented
- [ ] Confirm Unreal Engine version and PC specifications
- [ ] Create UE5 project and baseline build
- [ ] Implement first-person/third-person playable character
- [ ] Add character creation and persistent save data

## Security

Never commit access tokens, passwords, private keys, or other credentials. Use GitHub's secure authentication mechanisms and local secret storage.
