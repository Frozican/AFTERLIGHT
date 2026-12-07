#include "afterlight/game/AFTERLIGHTGame.hpp"
#include "afterlight/engine/graphics/Renderer.hpp"
#include "afterlight/engine/platform/Platform.hpp"
#include <array>
#include <cmath>
#include <string_view>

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
constexpr Color UIFrame{179, 157, 125, 255};
constexpr Color UIText{231, 222, 201, 255};
constexpr std::array<std::string_view, 4> MorrowDialogue{
  "MORROW: You finally woke up.",
  "MORROW: This place was quieter before you.",
  "MORROW: The road only looks abandoned.",
  "MORROW: Try not to trust the lights."
};
}

bool AFTERLIGHTGame::initialize() {
  activeCameraMode_ = CameraMode::TopDown;
  buildTheHollow();
  camera_.setWorldBounds(worldBounds_);
  if (const Entity* player = world_.find(playerId_)) {
    camera_.follow({player->position.x + player->size.x * 0.5F,
                    player->position.y + player->size.y * 0.5F});
  }
  return playerId_ != 0 && morrowId_ != 0;
}

void AFTERLIGHTGame::buildTheHollow() {
  playerId_ = world_.createEntity({465.0F, 268.0F}, {12.0F, 16.0F}, {219, 205, 184, 255});

  // Morrow waits just off the old road.
  morrowId_ = world_.createEntity({510.0F, 266.0F}, {13.0F, 15.0F}, {128, 157, 157, 255});

  // Ruined walls and broken masonry.
  world_.createEntity({250, 145}, {110, 18}, Stone, true);
  world_.createEntity({250, 145}, {12, 72}, Stone, true);
  world_.createEntity({348, 145}, {12, 46}, Stone, true);
  world_.createEntity({250, 205}, {45, 12}, Stone, true);
  world_.createEntity({430, 80}, {88, 14}, Stone, true);
  world_.createEntity({504, 80}, {14, 52}, Stone, true);
  world_.createEntity({650, 310}, {130, 16}, Stone, true);
  world_.createEntity({650, 310}, {16, 92}, Stone, true);

  for (int i = 0; i < 9; ++i) {
    const float y = 55.0F + static_cast<float>(i) * 52.0F;
    world_.createEntity({95.0F + static_cast<float>((i % 3) * 24), y}, {34, 30}, Foliage, true);
    world_.createEntity({760.0F + static_cast<float>((i % 2) * 34), y + 16}, {42, 34}, Foliage, true);
  }
  world_.createEntity({160, 390}, {46, 38}, FoliageLight, true);
  world_.createEntity({590, 445}, {54, 42}, FoliageLight, true);
  world_.createEntity({850, 430}, {48, 36}, Foliage, true);

  world_.createEntity({565, 155}, {105, 58}, DeepWater, true);
  world_.createEntity({570, 160}, {91, 3}, WaterLight, false);
  world_.createEntity({170, 455}, {90, 42}, DeepWater, true);
  world_.createEntity({176, 460}, {76, 3}, WaterLight, false);

  world_.createEntity({390, 240}, {5, 5}, Lantern, false);
  world_.createEntity({690, 285}, {5, 5}, Lantern, false);
  world_.createEntity({470, 455}, {5, 5}, Lantern, false);
}

bool AFTERLIGHTGame::playerNearMorrow() const noexcept {
  const Entity* player = world_.find(playerId_);
  const Entity* morrow = world_.find(morrowId_);
  if (!player || !morrow) return false;
  const Vec2 playerCenter{player->position.x + player->size.x * 0.5F,
                          player->position.y + player->size.y * 0.5F};
  const Vec2 morrowCenter{morrow->position.x + morrow->size.x * 0.5F,
                          morrow->position.y + morrow->size.y * 0.5F};
  const Vec2 difference = playerCenter - morrowCenter;
  return difference.x * difference.x + difference.y * difference.y < 42.0F * 42.0F;
}

void AFTERLIGHTGame::advanceDialogue() noexcept {
  if (!dialogueOpen_) {
    dialogueOpen_ = true;
    dialogueLine_ = 0;
    return;
  }
  if (dialogueLine_ + 1 < MorrowDialogue.size()) {
    ++dialogueLine_;
  } else {
    dialogueOpen_ = false;
    dialogueLine_ = 0;
  }
}

void AFTERLIGHTGame::update(double deltaSeconds, const Platform& platform) {
  Entity* player = world_.find(playerId_);
  if (!player) return;

  if ((platform.isKeyPressed(Key::Interact) || platform.isKeyPressed(Key::Confirm)) && playerNearMorrow()) {
    advanceDialogue();
  }

  Vec2 direction{};
  if (!dialogueOpen_) {
    if (platform.isKeyDown(Key::Up)) direction.y -= 1.0F;
    if (platform.isKeyDown(Key::Down)) direction.y += 1.0F;
    if (platform.isKeyDown(Key::Left)) direction.x -= 1.0F;
    if (platform.isKeyDown(Key::Right)) direction.x += 1.0F;
  }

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

  if (playerNearMorrow() && !dialogueOpen_) {
    renderer.fillRect({142, 228, 196, 20}, {8, 12, 17, 220});
    renderer.drawText({151, 234}, "E  TALK TO MORROW", UIText);
  }

  if (dialogueOpen_) {
    renderer.fillRect({12, 207, 456, 52}, {7, 10, 15, 242});
    renderer.drawRect({12, 207, 456, 52}, UIFrame);
    renderer.drawText({24, 220}, MorrowDialogue[dialogueLine_], UIText);
    renderer.drawText({24, 241}, "E / ENTER  -  CONTINUE", {177, 168, 149, 255});
  }
}

void AFTERLIGHTGame::shutdown() {
  playerId_ = 0;
  morrowId_ = 0;
  dialogueOpen_ = false;
}

} // namespace afterlight
