#pragma once
#include "afterlight/engine/world/CameraMode.hpp"
namespace afterlight {
class Renderer;
class AFTERLIGHTGame {
public:
  bool initialize();
  void update(double);
  void render(Renderer&, float);
  void shutdown();
  CameraMode activeCameraMode() const noexcept { return activeCameraMode_; }
private:
  CameraMode activeCameraMode_{CameraMode::TopDown};
  double elapsedSeconds_{0.0};
};
}
