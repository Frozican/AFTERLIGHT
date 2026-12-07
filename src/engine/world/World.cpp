#include "afterlight/engine/world/World.hpp"
#include "afterlight/engine/graphics/Renderer.hpp"

namespace afterlight {

EntityId World::createEntity(Vec2 position, Vec2 size, Color color, bool solid) {
  Entity entity;
  entity.id = nextId_++;
  entity.position = position;
  entity.previousPosition = position;
  entity.size = size;
  entity.color = color;
  entity.solid = solid;
  entities_.push_back(entity);
  return entity.id;
}

Entity* World::find(EntityId id) noexcept {
  for (auto& entity : entities_) if (entity.id == id) return &entity;
  return nullptr;
}

const Entity* World::find(EntityId id) const noexcept {
  for (const auto& entity : entities_) if (entity.id == id) return &entity;
  return nullptr;
}

bool World::blocked(const Rect& bounds, EntityId ignored) const noexcept {
  for (const auto& entity : entities_) {
    if (!entity.solid || entity.id == ignored) continue;
    if (intersects(bounds, {entity.position.x, entity.position.y, entity.size.x, entity.size.y})) return true;
  }
  return false;
}

void World::move(EntityId id, Vec2 delta) {
  Entity* entity = find(id);
  if (!entity) return;
  entity->previousPosition = entity->position;

  entity->position.x += delta.x;
  Rect horizontal{entity->position.x, entity->position.y, entity->size.x, entity->size.y};
  if (blocked(horizontal, id)) entity->position.x = entity->previousPosition.x;

  entity->position.y += delta.y;
  Rect vertical{entity->position.x, entity->position.y, entity->size.x, entity->size.y};
  if (blocked(vertical, id)) entity->position.y = entity->previousPosition.y;
}

void World::render(Renderer& renderer, Vec2 cameraPosition, float alpha) const {
  for (const auto& entity : entities_) {
    if (!entity.visible) continue;
    const Vec2 interpolated = entity.previousPosition +
      (entity.position - entity.previousPosition) * alpha;
    const Rect screen{
      interpolated.x - cameraPosition.x,
      interpolated.y - cameraPosition.y,
      entity.size.x,
      entity.size.y
    };
    renderer.fillRect(screen, entity.color);
  }
}

} // namespace afterlight
