#include "afterlight/game/AFTERLIGHTGame.hpp"
#include "afterlight/engine/graphics/Renderer.hpp"
namespace afterlight {
bool AFTERLIGHTGame::initialize() {
  activeCameraMode_ = CameraMode::TopDown;
  elapsedSeconds_ = 0.0;
  return true;
}
void AFTERLIGHTGame::update(double dt) { elapsedSeconds_ += dt; }
void AFTERLIGHTGame::render(Renderer&, float) {
  // TODO(M1): logical 480x270 viewport and pixel-perfect scaling.
}
void AFTERLIGHTGame::shutdown() {}
}
