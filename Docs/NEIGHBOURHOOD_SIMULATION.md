# Neighbourhood Simulation Foundation

## Purpose
The neighbourhood layer connects households and citizens to a shared district rather than treating every household as an isolated simulation.

## First implementation
- District records provide stable IDs, names and a population capacity.
- Building records describe a building's use and optional district membership.
- Home records identify residential locations and occupancy capacity.
- Resident records connect a character ID to a home and district.
- Registration validates IDs and prevents a resident from being assigned to a nonexistent home.
- Queries expose residents by district and occupants by home for Blueprint/UI integration.

## Deliberate limits
This is a data and ownership foundation. It does not yet create 3D buildings, stream a map, spawn character meshes, or provide pathfinding. Those require world actors, navigation data, assets and in-engine testing. Population simulation will later run at different fidelity levels based on distance from the player.
