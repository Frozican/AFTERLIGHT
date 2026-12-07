# Architecture

AFTERLIGHT separates reusable engine runtime from game-specific story and content. Game rules should not depend directly on SDL types.

```
Game Layer -> Engine Runtime/Interfaces -> Platform Adapters
```

## Runtime
The application owns platform, renderer and game lifetimes. Simulation uses a fixed 1/60-second timestep with an accumulator; rendering is separate and receives an interpolation alpha.

## Hybrid world
Every map declares `CameraMode::TopDown` or `CameraMode::SideView`. Top-down movement operates in the map plane. Side-view movement adds vertical velocity, gravity and platform collision. Scene transitions change movement/camera configuration, not the executable or entity model.

## Rendering
Initial logical resolution: 480x270. Use nearest-neighbour sampling, pixel-snapped camera coordinates and integer scaling where possible. Prefer letterboxing over stretching. Start with SDL3's portable 2D renderer; add lighting passes after the baseline is stable.

## Combat
Combat is deterministic and uses a dedicated arena coordinate system. Planned state flow: Intro -> PlayerChoice -> EnemyPattern -> Resolution -> PlayerChoice/End. Projectile movement and collision belong to simulation systems, never rendering code.

## Content and saves
Maps, dialogue, encounters and items will use versioned data schemas. Save data needs a schema version and migration path. Native filesystem and browser persistence will be separate storage adapters.

## Web note
Browser event-loop integration, persistent browser storage and audio activation rules require dedicated Emscripten work before the web target is considered supported.
