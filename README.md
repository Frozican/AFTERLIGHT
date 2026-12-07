# AFTERLIGHT

An original dark, hybrid-perspective 2D RPG built in C++20 with SDL3 — no game engine.

## Current prototype

The native and browser builds share the first **The Hollow** exploration scene:
- 480×270 logical resolution with letterboxing
- WASD / arrow-key movement and Shift to run
- camera follow with world-bound clamping
- basic axis-separated solid collision
- a hand-built ruined settlement with water, foliage and lanterns
- Morrow, the first NPC, with a short multi-line conversation
- fixed 60 Hz simulation with render interpolation

The scene is an engine/gameplay prototype, not a finished chapter. Production pixel art, sprite animation, music, combat, saving and the rest of the story are still in development.

## Targets

- Windows x64
- Linux x86_64
- Linux ARM64 / AArch64 (including Raspberry Pi 4, subject to driver testing)
- Browser via Emscripten/WebAssembly and WebGL2 (CI build/deployment workflow included)

Native targets require CMake 3.24+, a C++20 compiler and SDL3 development files. The browser build fetches the pinned SDL3 source through CMake FetchContent.

## Build — native

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run `build/afterlight` (or `build/Release/afterlight.exe` on a multi-configuration Windows generator).

## Build — browser

Install the Emscripten SDK and activate its environment, then:

```sh
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web --parallel
```

Open `build-web/afterlight.html` through a local HTTP server. The web shell includes touch controls on touch-capable devices.

## GitHub Pages deployment

The workflow at `.github/workflows/deploy-web.yml` builds WebAssembly on pushes to relevant files on `main` and deploys the artifact using GitHub Pages. In repository **Settings → Pages**, set the build and deployment source to **GitHub Actions**. The workflow can also be started manually from the Actions tab.

After a successful deployment, the game is served from the repository's Pages URL.

## Controls

- **WASD / Arrow keys:** Move
- **Shift:** Run
- **E / Z / Enter:** Talk / continue dialogue
- **Touchscreen:** On-screen directional and action buttons
- **Escape:** Quit native build

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [docs/PLATFORM_SUPPORT.md](docs/PLATFORM_SUPPORT.md), [docs/WEB_BUILD.md](docs/WEB_BUILD.md) and [docs/ROADMAP.md](docs/ROADMAP.md).
