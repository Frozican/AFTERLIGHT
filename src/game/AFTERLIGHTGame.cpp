#include "afterlight/game/AFTERLIGHTGame.hpp"
#include "afterlight/engine/graphics/Renderer.hpp"
#include "afterlight/engine/platform/Platform.hpp"

namespace afterlight {
namespace {
constexpr Color Ground{18, 27, 31, 255};
constexpr Color Path{49, 48, 47, 255};
constexpr Color PathEdge{73, 65, 55, 255};
constexpr Color DeepWater{13, 37, 49, 255};
constexpr Color WaterLight{31, 76, 83, 255};
constexpr Color Stone{63, 66, 70, 255};
constexpr Color StoneLight{94, 91, 83, 255};
constexpr Color Foliage{22, 47, 43, 255};
constexpr Color FoliageLight{37, 70, 55, 255};
constexpr Color Lantern{245, 177, 91, 255};
}

bool AFTERLIGHTGame::initialize() {
  activeCameraMode_ = CameraMode::TopDown;
  buildTheHollow();
  camera_.setWorldBounds(worldBounds_);
  if (const Entity* player = world_.find(playerId_)) {
    camera_.follow({player->position.x + player->size.x * 0.5F,
                    player->position.y + player->size.y * 0.5F});
  }
  return playerId_ != 0;
}

void AFTERLIGHTGame::buildTheHollow() {
  playerId_ = world_.createEntity({465.0F, 268.0F}, {12.0F, 16.0F}, {219, 205, 184, 255});

  // Ruined walls and broken masonry.
  world_.createEntity({250, 145}, {110, 18}, Stone, true);
  world_.createEntity({250, 145}, {12, 72}, Stone, true);
  world_.createEntity({348, 145}, {12, 46}, Stone, true);
  world_.createEntity({250, 205}, {45, 12}, Stone, true);
  world_.createEntity({430, 80}, {88, 14}, Stone, true);
  world_.createEntity({504, 80}, {14, 52}, Stone, true);
  world_.createEntity({650, 310}, {130, 16}, Stone, true);
  world_.createEntity({650, 310}, {16, 92}, Stone, true);

  // Clusters of dark trees frame the central path.
  for (int i = 0; i < 9; ++i) {
    const float y = 55.0F + static_cast<float>(i) * 52.0F;
    world_.createEntity({95.0F + static_cast<float>((i % 3) * 24), y}, {34, 30}, Foliage, true);
    world_.createEntity({760.0F + static_cast<float>((i % 2) * 34), y + 16}, {42, 34}, Foliage, true);
  }
  world_.createEntity({160, 390}, {46, 38}, FoliageLight, true);
  world_.createEntity({590, 445}, {54, 42}, FoliageLight, true);
  world_.createEntity({850, 430}, {48, 36}, Foliage, true);

  // Still pools sit beside the old stone road.
  world_.createEntity({565, 155}, {105, 58}, DeepWater, true);
  world_.createEntity({570, 160}, {91, 3}, WaterLight, false);
  world_.createEntity({170, 455}, {90, 42}, DeepWater, true);
  world_.createEntity({176, 460}, {76, 3}, WaterLight, false);

  // Warm points of light; actual lighting and sprite passes come later.
  world_.createEntity({390, 240}, {5, 5}, Lantern, false);
  world_.createEntity({690, 285}, {5, 5}, Lantern, false);
  world_.createEntity({470, 455}, {5, 5}, Lantern, false);
}

void AFTERLIGHTGame::update(double deltaSeconds, const Platform& platform) {
  Entity* player = world_.find(playerId_);
  if (!player) return;

  Vec2 direction{};
  if (platform.isKeyDown(Key::Up)) direction.y -= 1.0F;
  if (platform.isKeyDown(Key::Down)) direction.y += 1.0F;
  if (platform.isKeyDown(Key::Left)) direction.x -= 1.0F;
  if (platform.isKeyDown(Key::Right)) direction.x += 1.0F;

  const float speed = platform.isKeyDown(Key::Run) ? 145.0F : 92.0F;
  world_.move(playerId_, normalized(direction) * (speed * static_cast<float>(deltaSeconds)));

  player = world_.find(playerId_);
  if (!player) return;
  player->position.x = clamp(player->position.x, worldBounds_.x, worldBounds_.x + worldBounds_.w - player->size.x);
  player->position.y = clamp(player->position.y, worldBounds_.y, worldBounds_.y + worldBounds_.h - player->size.y);
  camera_.follow({player->position.x + player->size.x * 0.5F,
                  player->position.y + player->size.y * 0.5F}, 0.14F);
}

void AFTERLIGHTGame::render(Renderer& renderer, float interpolation) {
  const Vec2 camera = camera_.position();
  renderer.clear({8, 12, 17, 255});
  renderer.fillRect({-camera.x, -camera.y, worldBounds_.w, worldBounds_.h}, Ground);
  renderer.fillRect({430.0F - camera.x, -camera.y, 100.0F, worldBounds_.h}, PathEdge);
  renderer.fillRect({436.0F - camera.x, -camera.y, 88.0F, worldBounds_.h}, Path);

  renderer.fillRect({260.0F - camera.x, 170.0F - camera.y, 180.0F, 8.0F}, PathEdge);
  renderer.fillRect({260.0F - camera.x, 178.0F - camera.y, 160.0F, 4.0F}, Path);
  renderer.fillRect({500.0F - camera.x, 330.0F - camera.y, 190.0F, 7.0F}, PathEdge);
  renderer.fillRect({500.0F - camera.x, 337.0F - camera.y, 180.0F, 4.0F}, Path);

  for (int i = 0; i < 28; ++i) {
    const float x = static_cast<float>((i * 73) % 950) - camera.x;
    const float y = static_cast<float>((i * 47 + 19) % 530) - camera.y;
    renderer.fillRect({x, y, 2, 1}, {40, 49, 48, 255});
  }

  world_.render(renderer, camera, interpolation);
  renderer.drawLine({250.0F - camera.x, 145.0F - camera.y},
                    {355.0F - camera.x, 145.0F - camera.y}, StoneLight);
  renderer.fillRect({391.0F - camera.x, 241.0F - camera.y, 3, 3}, {255, 220, 148, 255});
  renderer.fillRect({691.0F - camera.x, 286.0F - camera.y, 3, 3}, {255, 220, 148, 255});
}

void AFTERLIGHTGame::shutdown() {
  playerId_ = 0;
}

} // namespace afterlight
