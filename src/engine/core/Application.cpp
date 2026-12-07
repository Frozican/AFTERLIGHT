#include "afterlight/engine/core/Application.hpp"
#include "afterlight/engine/core/GameLoop.hpp"
#include "afterlight/engine/graphics/Renderer.hpp"
#include "afterlight/engine/platform/Platform.hpp"
#include "afterlight/game/AFTERLIGHTGame.hpp"

namespace afterlight {

Application::Application() = default;
Application::~Application() = default;

int Application::run() {
  platform_.reset(createSDLPlatform());
  if (!platform_ || !platform_->initialize()) return 1;

  renderer_.reset(createSDLRenderer());
  if (!renderer_ || !renderer_->initialize(platform_->nativeWindowHandle())) {
    if (renderer_) renderer_->shutdown();
    platform_->shutdown();
    return 1;
  }

  game_ = std::make_unique<AFTERLIGHTGame>();
  if (!game_->initialize()) {
    game_.reset();
    renderer_->shutdown();
    platform_->shutdown();
    return 1;
  }

  GameLoop loop;
  loop.run(
    [this] { return platform_->pollEvents(); },
    [this](double deltaSeconds) { game_->update(deltaSeconds, *platform_); },
    [this](float interpolation) {
      renderer_->beginFrame();
      game_->render(*renderer_, interpolation);
      renderer_->present();
    });

  game_->shutdown();
  game_.reset();
  renderer_->shutdown();
  platform_->shutdown();
  return 0;
}

} // namespace afterlight
