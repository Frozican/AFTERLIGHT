#include "afterlight/engine/graphics/Renderer.hpp"
#include "afterlight/engine/world/Camera2D.hpp"
#include <SDL3/SDL.h>
#include <string>

namespace afterlight {

class SDLRenderer final : public Renderer {
public:
  bool initialize(void* nativeWindow) override {
    renderer_ = SDL_CreateRenderer(static_cast<SDL_Window*>(nativeWindow), nullptr);
    if (!renderer_) {
      SDL_Log("Renderer creation failed: %s", SDL_GetError());
      return false;
    }
    SDL_SetRenderVSync(renderer_, 1);
    SDL_SetRenderLogicalPresentation(
      renderer_, Camera2D::LogicalWidth, Camera2D::LogicalHeight,
      SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    return true;
  }

  void beginFrame() override {}

  void clear(Color color) override {
    if (!renderer_) return;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer_);
  }

  void fillRect(Rect rectangle, Color color) override {
    if (!renderer_) return;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    const SDL_FRect target{rectangle.x, rectangle.y, rectangle.w, rectangle.h};
    SDL_RenderFillRect(renderer_, &target);
  }

  void drawRect(Rect rectangle, Color color) override {
    if (!renderer_) return;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    const SDL_FRect target{rectangle.x, rectangle.y, rectangle.w, rectangle.h};
    SDL_RenderRect(renderer_, &target);
  }

  void drawLine(Vec2 from, Vec2 to, Color color) override {
    if (!renderer_) return;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    SDL_RenderLine(renderer_, from.x, from.y, to.x, to.y);
  }

  void drawText(Vec2 position, std::string_view text, Color color) override {
    if (!renderer_ || text.empty()) return;
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    const std::string terminated{text};
    SDL_RenderDebugText(renderer_, position.x, position.y, terminated.c_str());
  }

  void present() override {
    if (renderer_) SDL_RenderPresent(renderer_);
  }

  void shutdown() override {
    if (renderer_) {
      SDL_DestroyRenderer(renderer_);
      renderer_ = nullptr;
    }
  }

private:
  SDL_Renderer* renderer_{nullptr};
};

Renderer* createSDLRenderer() { return new SDLRenderer(); }

} // namespace afterlight
