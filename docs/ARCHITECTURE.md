# Architecture

AFTERLIGHT separates reusable engine runtime from game-specific story and content.

```
Game Layer -> Engine Runtime/Interfaces -> Platform Adapters
```

## Runtime

The application owns platform, renderer and game lifetimes. Simulation uses a fixed 1/60-second timestep with an accumulator; rendering is separate and receives an interpolation alpha. The desktop loop clamps long frame gaps to avoid an unbounded catch-up spiral.

## Input and platform boundary

The game reads a small platform-neutral `Key` enum through `Platform`. SDL scancodes stay inside the SDL adapter. This keeps game code free of SDL headers and leaves room for controller and touch mappings.

## World

World entities currently have stable runtime IDs, transform/size, velocity, tint and a solid flag. The first collision implementation resolves movement one axis at a time against solid AABBs. It is intentionally small; tile collision, triggers, slopes and a data-driven entity/component registry remain future work.

## Hybrid world

Every map declares `CameraMode::TopDown` or `CameraMode::SideView`. Top-down movement operates in the map plane. Side-view movement will add vertical velocity, gravity and platform collision. Scene transitions should change movement/camera configuration, not the executable or entity model.

## Rendering

Logical resolution is 480×270. SDL3 logical presentation uses letterboxing; the renderer draws world-space rectangles through a camera transform. The renderer is deliberately an interface so a future backend can replace SDL without changing game rules. Nearest-neighbour texture sampling and sprite animation will be added with the asset pipeline.

## Combat

Combat is deterministic and uses a dedicated arena coordinate system. Planned state flow: Intro -> PlayerChoice -> EnemyPattern -> Resolution -> PlayerChoice/End. Projectile movement and collision belong to simulation systems, never rendering code.

## Content and saves

Maps, dialogue, encounters and items will use versioned data schemas. Save data needs a schema version and migration path. Native filesystem and browser persistence will be separate storage adapters.

## Web note

The current game loop is a blocking desktop loop. Browser event-loop integration, persistent browser storage and audio activation rules require dedicated Emscripten work before the web target is considered supported.
