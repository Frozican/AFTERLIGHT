#pragma once

#include "afterlight/engine/math/Math.hpp"
#include <string_view>

namespace afterlight {

class Renderer {
public:
  virtual ~Renderer() = default;
  virtual bool initialize(void* nativeWindow) = 0;
  virtual void beginFrame() = 0;
  virtual void clear(Color color) = 0;
  virtual void fillRect(Rect rectangle, Color color) = 0;
  virtual void drawRect(Rect rectangle, Color color) = 0;
  virtual void drawLine(Vec2 from, Vec2 to, Color color) = 0;
  virtual void drawText(Vec2 position, std::string_view text, Color color) = 0;
  virtual void present() = 0;
  virtual void shutdown() = 0;
};

Renderer* createSDLRenderer();

} // namespace afterlight
