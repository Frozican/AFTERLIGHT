#include "afterlight/engine/platform/Platform.hpp"
#include <SDL3/SDL.h>
namespace afterlight {
class SDLPlatform final : public Platform {
public:
  bool initialize() override {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
      SDL_Log("SDL_Init failed: %s", SDL_GetError()); return false;
    }
    window_ = SDL_CreateWindow("AFTERLIGHT", 960, 540, SDL_WINDOW_RESIZABLE);
    if (!window_) { SDL_Log("Window creation failed: %s", SDL_GetError()); SDL_Quit(); return false; }
    return true;
  }
  void shutdown() override {
    if (window_) { SDL_DestroyWindow(window_); window_ = nullptr; }
    SDL_Quit();
  }
  bool pollEvents() override {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) return false;
      if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) return false;
    }
    return true;
  }
  void* nativeWindowHandle() const override { return window_; }
  std::string_view name() const override { return "SDL3"; }
private:
  SDL_Window* window_{nullptr};
};
Platform* createSDLPlatform() { return new SDLPlatform(); }
}
