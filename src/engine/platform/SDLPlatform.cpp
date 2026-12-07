#include "afterlight/engine/platform/Platform.hpp"
#include <SDL3/SDL.h>

namespace afterlight {

class SDLPlatform final : public Platform {
public:
  bool initialize() override {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
      SDL_Log("SDL_Init failed: %s", SDL_GetError());
      return false;
    }
    window_ = SDL_CreateWindow("AFTERLIGHT", 960, 540, SDL_WINDOW_RESIZABLE);
    if (!window_) {
      SDL_Log("Window creation failed: %s", SDL_GetError());
      SDL_Quit();
      return false;
    }
    return true;
  }

  void shutdown() override {
    if (window_) {
      SDL_DestroyWindow(window_);
      window_ = nullptr;
    }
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

  bool isKeyDown(Key key) const override {
    const bool* state = SDL_GetKeyboardState(nullptr);
    SDL_Scancode primary = SDL_SCANCODE_UNKNOWN;
    SDL_Scancode alternate = SDL_SCANCODE_UNKNOWN;
    switch (key) {
      case Key::Up: primary = SDL_SCANCODE_UP; alternate = SDL_SCANCODE_W; break;
      case Key::Down: primary = SDL_SCANCODE_DOWN; alternate = SDL_SCANCODE_S; break;
      case Key::Left: primary = SDL_SCANCODE_LEFT; alternate = SDL_SCANCODE_A; break;
      case Key::Right: primary = SDL_SCANCODE_RIGHT; alternate = SDL_SCANCODE_D; break;
      case Key::Confirm: primary = SDL_SCANCODE_RETURN; alternate = SDL_SCANCODE_SPACE; break;
      case Key::Cancel: primary = SDL_SCANCODE_ESCAPE; break;
      case Key::Interact: primary = SDL_SCANCODE_E; alternate = SDL_SCANCODE_Z; break;
      case Key::Run: primary = SDL_SCANCODE_LSHIFT; alternate = SDL_SCANCODE_RSHIFT; break;
    }
    if (!state) return false;
    return (primary != SDL_SCANCODE_UNKNOWN && state[primary]) ||
           (alternate != SDL_SCANCODE_UNKNOWN && state[alternate]);
  }

  void* nativeWindowHandle() const override { return window_; }
  std::string_view name() const override { return "SDL3"; }

private:
  SDL_Window* window_{nullptr};
};

Platform* createSDLPlatform() { return new SDLPlatform(); }

} // namespace afterlight
