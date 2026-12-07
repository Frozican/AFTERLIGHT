#include "afterlight/engine/core/GameLoop.hpp"
#include <algorithm>
#include <chrono>
namespace afterlight {
void GameLoop::run(const PollEvents& pollEvents, const Update& update, const Render& render) {
  using Clock = std::chrono::steady_clock;
  constexpr double step = 1.0 / 60.0;
  auto previous = Clock::now();
  double accumulator = 0.0;
  bool running = true;
  while (running) {
    running = pollEvents();
    const auto now = Clock::now();
    const double frame = std::clamp(std::chrono::duration<double>(now - previous).count(), 0.0, 0.25);
    previous = now;
    accumulator += frame;
    while (accumulator >= step) { update(step); accumulator -= step; }
    render(static_cast<float>(accumulator / step));
  }
}
}
