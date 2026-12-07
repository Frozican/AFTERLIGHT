#pragma once

#include "afterlight/engine/math/Math.hpp"
#include <cstdint>
#include <vector>

namespace afterlight {

class Renderer;

using EntityId = std::uint32_t;

struct Entity {
  EntityId id{0};
  Vec2 position{};
  Vec2 previousPosition{};
  Vec2 size{16.0F, 16.0F};
  Vec2 velocity{};
  Color color{};
  bool solid{false};
  bool visible{true};
};

class World {
public:
  EntityId createEntity(Vec2 position, Vec2 size, Color color, bool solid = false);
  Entity* find(EntityId id) noexcept;
  const Entity* find(EntityId id) const noexcept;
  void move(EntityId id, Vec2 delta);
  void render(Renderer& renderer, Vec2 cameraPosition, float alpha) const;
  const std::vector<Entity>& entities() const noexcept { return entities_; }

private:
  bool blocked(const Rect& bounds, EntityId ignored) const noexcept;
  std::vector<Entity> entities_;
  EntityId nextId_{1};
};

} // namespace afterlight
