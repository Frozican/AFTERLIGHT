#include "afterlight/engine/core/GameLoop.hpp"
#include <algorithm>
#include <chrono>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace afterlight {

#ifdef __EMSCRIPTEN__
namespace {
struct BrowserLoopState {
  GameLoop::PollEvents pollEvents;
  GameLoop::Update update;
  GameLoop::Render render;
  double previousSeconds{0.0};
  double accumulator{0.0};
};

void browserFrame(void* opaque) {
  auto* state = static_cast<BrowserLoopState*>(opaque);
  if (!state->pollEvents()) {
    emscripten_cancel_main_loop();
    delete state;
    return;
  }

  constexpr double step = 1.0 / 60.0;
  const double now = emscripten_get_now() / 1000.0;
  const double frame = std::clamp(now - state->previousSeconds, 0.0, 0.25);
  state->previousSeconds = now;
  state->accumulator += frame;

  int updates = 0;
  while (state->accumulator >= step && updates < 8) {
    state->update(step);
    state->accumulator -= step;
    ++updates;
  }
  if (updates == 8 && state->accumulator >= step) state->accumulator = 0.0;
  state->render(static_cast<float>(state->accumulator / step));
}
} // namespace
#endif

void GameLoop::run(const PollEvents& pollEvents, const Update& update, const Render& render) {
  constexpr double step = 1.0 / 60.0;

#ifdef __EMSCRIPTEN__
  auto* state = new BrowserLoopState{pollEvents, update, render,
                                     emscripten_get_now() / 1000.0, 0.0};
  // Emscripten owns the browser event loop; this call intentionally does not return.
  emscripten_set_main_loop_arg(browserFrame, state, 0, 1);
#else
  using Clock = std::chrono::steady_clock;
  auto previous = Clock::now();
  double accumulator = 0.0;
  bool running = true;
  while (running) {
    running = pollEvents();
    const auto now = Clock::now();
    const double frame = std::clamp(std::chrono::duration<double>(now - previous).count(), 0.0, 0.25);
    previous = now;
    accumulator += frame;
    while (accumulator >= step) {
      update(step);
      accumulator -= step;
    }
    render(static_cast<float>(accumulator / step));
  }
#endif
}

} // namespace afterlight
