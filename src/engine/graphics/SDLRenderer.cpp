#include "afterlight/engine/graphics/Renderer.hpp"
#include <SDL3/SDL.h>
namespace afterlight {
class SDLRenderer final : public Renderer {
public:
  bool initialize(void* handle) override {
    renderer_ = SDL_CreateRenderer(static_cast<SDL_Window*>(handle), nullptr);
    if (!renderer_) { SDL_Log("Renderer creation failed: %s", SDL_GetError()); return false; }
    SDL_SetRenderVSync(renderer_, 1);
    return true;
  }
  void beginFrame() override {}
  void clear(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) override {
    if (!renderer_) return;
    SDL_SetRenderDrawColor(renderer_, r, g, b, a);
    SDL_RenderClear(renderer_);
  }
  void present() override { if (renderer_) SDL_RenderPresent(renderer_); }
  void shutdown() override {
    if (renderer_) { SDL_DestroyRenderer(renderer_); renderer_ = nullptr; }
  }
private:
  SDL_Renderer* renderer_{nullptr};
};
Renderer* createSDLRenderer() { return new SDLRenderer(); }
}
