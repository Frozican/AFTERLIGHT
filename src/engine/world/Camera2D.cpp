#include "afterlight/engine/world/Camera2D.hpp"

namespace afterlight {

void Camera2D::follow(Vec2 target, float interpolation) noexcept {
  const Vec2 desired{
    target.x - static_cast<float>(LogicalWidth) * 0.5F,
    target.y - static_cast<float>(LogicalHeight) * 0.5F
  };
  const float maxX = worldBounds_.x + worldBounds_.w - static_cast<float>(LogicalWidth);
  const float maxY = worldBounds_.y + worldBounds_.h - static_cast<float>(LogicalHeight);
  const Vec2 bounded{
    clamp(desired.x, worldBounds_.x, maxX < worldBounds_.x ? worldBounds_.x : maxX),
    clamp(desired.y, worldBounds_.y, maxY < worldBounds_.y ? worldBounds_.y : maxY)
  };
  const float amount = clamp(interpolation, 0.0F, 1.0F);
  position_ += (bounded - position_) * amount;
}

Vec2 Camera2D::worldToScreen(Vec2 world) const noexcept {
  return {world.x - position_.x, world.y - position_.y};
}

Rect Camera2D::worldToScreen(Rect world) const noexcept {
  return {world.x - position_.x, world.y - position_.y, world.w, world.h};
}

} // namespace afterlight
