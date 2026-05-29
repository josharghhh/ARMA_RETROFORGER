# DOOMTEST Map Loading

Runtime map load order:

1. `$profile:DOOM/doom_island_tile_plan.json`
2. `$profile:/DOOM/doom_island_tile_plan.json`
3. Fresh random `128x128` generated island

By default, DOOMTEST generates a new `128x128` island when the arcade game starts.

Players can override the generated island by exporting a map from the tile plan editor and putting it at `$profile:DOOM/doom_island_tile_plan.json`.
