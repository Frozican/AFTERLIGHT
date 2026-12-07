# Architecture

AFTERLIGHT separates reusable engine runtime from game-specific story and content.

```
Game Layer -> Engine Runtime/Interfaces -> Platform Adapters
```

## Runtime

The application owns platform, renderer and game lifetimes. Simulation uses a fixed 1/60-second timestep with an accumulator; rendering is separate and receives an interpolation alpha. The desktop loop clamps long frame gaps to avoid an unbounded catch-up spiral. Under Emscripten, the same loop runs through `emscripten_set_main_loop_arg` and browser animation frames.

## Input and platform boundary

The game reads a platform-neutral `Key` enum through `Platform`. SDL scancodes stay inside the SDL adapter. Both held and just-pressed states are exposed so movement and one-shot interactions do not share the same input semantics. The web shell adds touch buttons by forwarding keyboard events to SDL.

## World

World entities currently have stable runtime IDs, transform/size, velocity, tint and a solid flag. The first collision implementation resolves movement one axis at a time against solid AABBs. The Hollow currently contains the player, Morrow and static environment entities. Tile collision, triggers, slopes and a data-driven entity/component registry remain future work.

## Hybrid world

Every map declares `CameraMode::TopDown` or `CameraMode::SideView`. Top-down movement operates in the map plane. Side-view movement will add vertical velocity, gravity and platform collision. Scene transitions should change movement/camera configuration, not the executable or entity model.

## Rendering

Logical resolution is 480×270. SDL3 logical presentation uses letterboxing; the renderer draws world-space rectangles through a camera transform. Renderer interface includes primitive drawing and a temporary debug-text method. Nearest-neighbour texture sampling, bitmap fonts and sprite animation will replace the current blockout rendering.

## Combat

Combat is deterministic and uses a dedicated arena coordinate system. Planned state flow: Intro -> PlayerChoice -> EnemyPattern -> Resolution -> PlayerChoice/End. Projectile movement and collision belong to simulation systems, never rendering code.

## Content and saves

Maps, dialogue, encounters and items will use versioned data schemas. Save data needs a schema version and migration path. Native filesystem and browser persistence will be separate storage adapters.

## Web target

The browser target fetches SDL3 source with CMake FetchContent, uses WebGL2 and has a dedicated HTML shell. The browser main loop is non-blocking and driven by Emscripten callbacks. GitHub Actions builds and deploys the output to Pages. Browser storage and audio activation rules still need dedicated implementations.
