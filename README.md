# AFTERLIGHT

An original dark, hybrid-perspective 2D RPG built in C++20 with SDL3 — no game engine.

## Current playable foundation

The current native build contains a first **The Hollow** test scene:
- 480×270 logical resolution with letterboxing and pixel-friendly rendering
- WASD / arrow-key movement
- camera follow with world-bound clamping
- basic axis-separated solid collision
- a small hand-built environment made from renderer primitives
- fixed 60 Hz simulation with render interpolation

This is an engine prototype, not a finished game chapter. Art assets, animation, audio, dialogue, combat, saving and browser event-loop integration are still in development.

## Targets

- Windows x64
- Linux x86_64
- Linux ARM64 / AArch64 (including Raspberry Pi 4, subject to driver testing)
- Browser via Emscripten/WebAssembly (not yet a verified runnable target)

## Technology

- C++20
- CMake 3.24+
- SDL3

## Build

Install a C++20 compiler, CMake 3.24+ and the SDL3 development package, then:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run `build/afterlight` (or `build/Release/afterlight.exe` on a multi-configuration Windows generator).

Controls:
- **WASD / Arrow keys:** Move
- **Escape:** Quit

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [docs/PLATFORM_SUPPORT.md](docs/PLATFORM_SUPPORT.md) and [docs/ROADMAP.md](docs/ROADMAP.md).
