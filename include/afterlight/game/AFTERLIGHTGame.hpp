#pragma once

#include "afterlight/engine/world/Camera2D.hpp"
#include "afterlight/engine/world/CameraMode.hpp"
#include "afterlight/engine/world/World.hpp"
#include <cstddef>

namespace afterlight {

class Platform;
class Renderer;

class AFTERLIGHTGame {
public:
  bool initialize();
  void update(double deltaSeconds, const Platform& platform);
  void render(Renderer& renderer, float interpolation);
  void shutdown();

  CameraMode activeCameraMode() const noexcept { return activeCameraMode_; }

private:
  void buildTheHollow();
  bool playerNearMorrow() const noexcept;
  void advanceDialogue() noexcept;

  World world_;
  Camera2D camera_;
  EntityId playerId_{0};
  EntityId morrowId_{0};
  CameraMode activeCameraMode_{CameraMode::TopDown};
  Rect worldBounds_{0.0F, 0.0F, 960.0F, 540.0F};
  bool dialogueOpen_{false};
  std::size_t dialogueLine_{0};
};

} // namespace afterlight
