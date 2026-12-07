#include "afterlight/engine/platform/Platform.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <cstddef>
#include <utility>

namespace afterlight {

class SDLPlatform final : public Platform {
public:
  bool initialize() override {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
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
    pressed_.fill(false);
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) return false;
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        if (event.key.key == SDLK_ESCAPE) return false;
        const Key mapped = mapScancode(event.key.scancode);
        pressed_[static_cast<std::size_t>(mapped)] = true;
      }
    }
    return true;
  }

  bool isKeyDown(Key key) const override {
    const bool* state = SDL_GetKeyboardState(nullptr);
    if (!state) return false;
    const auto [primary, alternate] = scancodes(key);
    return (primary != SDL_SCANCODE_UNKNOWN && state[primary]) ||
           (alternate != SDL_SCANCODE_UNKNOWN && state[alternate]);
  }

  bool isKeyPressed(Key key) const override {
    return pressed_[static_cast<std::size_t>(key)];
  }

  void* nativeWindowHandle() const override { return window_; }
  std::string_view name() const override { return "SDL3"; }

private:
  static std::pair<SDL_Scancode, SDL_Scancode> scancodes(Key key) {
    switch (key) {
      case Key::Up: return {SDL_SCANCODE_UP, SDL_SCANCODE_W};
      case Key::Down: return {SDL_SCANCODE_DOWN, SDL_SCANCODE_S};
      case Key::Left: return {SDL_SCANCODE_LEFT, SDL_SCANCODE_A};
      case Key::Right: return {SDL_SCANCODE_RIGHT, SDL_SCANCODE_D};
      case Key::Confirm: return {SDL_SCANCODE_RETURN, SDL_SCANCODE_SPACE};
      case Key::Cancel: return {SDL_SCANCODE_ESCAPE, SDL_SCANCODE_UNKNOWN};
      case Key::Interact: return {SDL_SCANCODE_E, SDL_SCANCODE_Z};
      case Key::Run: return {SDL_SCANCODE_LSHIFT, SDL_SCANCODE_RSHIFT};
    }
    return {SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN};
  }

  static Key mapScancode(SDL_Scancode code) {
    for (const Key key : {Key::Up, Key::Down, Key::Left, Key::Right,
                          Key::Confirm, Key::Cancel, Key::Interact, Key::Run}) {
      const auto [primary, alternate] = scancodes(key);
      if (code == primary || code == alternate) return key;
    }
    return Key::Cancel;
  }

  SDL_Window* window_{nullptr};
  std::array<bool, 8> pressed_{};
};

Platform* createSDLPlatform() { return new SDLPlatform(); }

} // namespace afterlight
