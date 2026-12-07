# Platform support plan

| Target | Architecture | Planned output |
|---|---|---|
| Windows | x86_64 | Native executable |
| Linux | x86_64 | ELF executable |
| Linux | AArch64 / ARM64 | ELF executable |
| Browser | wasm32 | HTML + WebAssembly |
| macOS (later) | arm64 / x86_64 | App bundle |

ARM64 does not guarantee a particular GPU feature set. Raspberry Pi support must be tested on the selected OS and graphics driver. Browser storage, audio activation and event-loop behaviour differ from desktop. A target is supported only after CI build and smoke tests pass.
