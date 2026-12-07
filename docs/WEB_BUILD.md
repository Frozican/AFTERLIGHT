# Browser build and GitHub Pages

AFTERLIGHT uses SDL3 with Emscripten and WebGL2. The browser build is a WebAssembly executable packaged with an HTML shell.

## Local build

1. Install and activate the Emscripten SDK.
2. Configure with the Emscripten CMake wrapper:
   ```sh
   emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
   cmake --build build-web --parallel
   ```
3. Serve `build-web` over HTTP and open `afterlight.html`. Browsers generally do not run WebAssembly correctly from a `file://` URL.

CMake downloads SDL3 tag `release-3.2.10` for the Emscripten target. Native builds continue to use an installed SDL3 package.

## Automated deployment

`.github/workflows/deploy-web.yml`:
- runs on relevant pushes to `main` or via manual dispatch
- installs a pinned Emscripten SDK
- configures and builds the game with Emscripten
- copies the generated page to `index.html`
- uploads the full HTML/JS/WASM output to GitHub Pages
- deploys the artifact

Repository setup required once: open **Settings → Pages** and choose **GitHub Actions** as the source. The workflow has the required Pages and OIDC permissions.

## Browser-specific behaviour

The native blocking loop is replaced under Emscripten by `emscripten_set_main_loop_arg`. It advances the same fixed-step simulation from browser animation frames and limits catch-up updates after a stalled tab.

The HTML shell supplies touch buttons that forward movement/action key events to SDL. The first prototype uses SDL's debug text renderer for dialogue; this is temporary and will be replaced by the game's bitmap font/UI pipeline.

A successful workflow run is the deployment check. Until the first run completes successfully, browser build and Pages availability should be treated as pending rather than assumed.
