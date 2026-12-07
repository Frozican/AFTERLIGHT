#pragma once

#include "afterlight/engine/math/Math.hpp"

namespace afterlight {

class Camera2D {
public:
  static constexpr int LogicalWidth = 480;
  static constexpr int LogicalHeight = 270;

  void setWorldBounds(Rect bounds) noexcept { worldBounds_ = bounds; }
  void follow(Vec2 target, float interpolation = 1.0F) noexcept;
  Vec2 worldToScreen(Vec2 world) const noexcept;
  Rect worldToScreen(Rect world) const noexcept;
  Vec2 position() const noexcept { return position_; }

private:
  Vec2 position_{};
  Rect worldBounds_{0.0F, 0.0F, 480.0F, 270.0F};
};

} // namespace afterlight
