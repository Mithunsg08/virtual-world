# Physics, Movement & Animation Design

## Goals
Deliver responsive, readable controls and believable physical interactions without sacrificing performance or accessibility. Physical realism is tuned for enjoyable play, not simulation purity.

## Engine foundation
Use Unreal Engine 5 Character Movement Component for the primary humanoid controller. Use Chaos Physics for rigid bodies, vehicle simulation where appropriate, constraints, collision, and controlled physical reactions. Keep gameplay-critical rules deterministic where possible; do not make core life/economy outcomes depend on unstable physics simulation.

## Humanoid movement
- Ground movement: acceleration, braking, friction, slope handling, step-up, and walkable-floor rules.
- Movement modes: walking, running, crouching, swimming, and falling; additional modes only when supported by the world.
- Camera: smooth follow with collision handling, adjustable sensitivity, and accessibility options.
- Animation: locomotion blend spaces, start/stop transitions, turns, foot placement, interaction poses, and age-appropriate movement sets.
- Physical response: limited hit reactions and stumble recovery; avoid ragdolling for routine movement.
- Network replication is not required for the initial single-player milestone, but interfaces should not prevent future multiplayer research.

## Age-aware control
The newborn is not directly controlled like an adult. Early life is represented through caregiver interactions and milestone progression. Control abilities expand by life stage: crawling and assisted movement for early childhood, then full locomotion when developmentally appropriate. These are game abstractions and must remain respectful rather than punitive.

## Interaction physics
Use traces and collision channels for reliable interaction detection. Physics objects need mass, friction, restitution, damping, and constraints tuned by object category. Small props should not destabilize character movement. Critical quest and economy objects should use robust interaction rules rather than requiring exact physical manipulation.

## Vehicles
Vehicle work is a later milestone. Evaluate Chaos Vehicles for wheeled vehicles; define separate tuning profiles for mass, suspension, tire friction, steering response, braking, drivetrain, and traction. Include assisted driving and input options. Traffic agents must obey collision and performance budgets.

## Physical materials and surfaces
Create a controlled surface taxonomy: asphalt, concrete, soil, grass, sand, wood, tile, metal, and water. Physical materials influence footstep audio, friction, effects, and vehicle grip. Use measured, playtested values rather than claiming exact real-world material simulation.

## Performance
- Prefer simple collision meshes for gameplay.
- Use complex collision only where needed.
- Limit active simulated rigid bodies.
- Sleep inactive objects and use distance-based simulation.
- Profile on the minimum target hardware.
- Use LODs, animation budgets, and scalable physics settings.

## Accessibility and safety
Offer adjustable camera sensitivity, motion reduction, input remapping, and optional movement assistance. Keep injury presentation non-graphic. Do not use physics to create graphic injury simulations.

## Acceptance criteria for the first movement milestone
- Character moves reliably on flat ground, slopes, and stairs.
- No persistent jitter or unintended falling on valid surfaces.
- Camera collision prevents clipping through solid geometry.
- Interactions work with touch/controller/keyboard abstraction.
- Movement remains responsive at the target frame rate on minimum hardware.
- A test map contains repeatable tests for collision, slopes, steps, and moving platforms.
