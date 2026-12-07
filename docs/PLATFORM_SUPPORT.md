# Platform support plan

| Target | Architecture | Planned output | Current status |
|---|---|---|---|
| Windows | x86_64 | Native executable | Not build-verified |
| Linux | x86_64 | ELF executable | Not build-verified |
| Linux | AArch64 / ARM64 | ELF executable | Not build-verified |
| Browser | wasm32 | HTML + JavaScript + WebAssembly | Emscripten workflow added; awaiting first successful CI deployment |
| macOS (later) | arm64 / x86_64 | App bundle | Later target |

Native builds require CMake 3.24+, a C++20 compiler and an SDL3 development package discoverable by CMake. The browser target fetches SDL3 source during CMake configuration and uses Emscripten/WebGL2.

ARM64 does not guarantee a particular GPU feature set. Raspberry Pi support must be tested on the selected OS and graphics driver. Browser storage and audio activation differ from desktop. A target is supported only after CI build and smoke tests pass.

For browser deployment setup and local builds, see [WEB_BUILD.md](WEB_BUILD.md).
