#pragma once

#include "afterlight/engine/platform/Input.hpp"
#include <string_view>

namespace afterlight {

class Platform {
public:
  virtual ~Platform() = default;
  virtual bool initialize() = 0;
  virtual void shutdown() = 0;
  virtual bool pollEvents() = 0;
  virtual bool isKeyDown(Key key) const = 0;
  virtual bool isKeyPressed(Key key) const = 0;
  virtual void* nativeWindowHandle() const = 0;
  virtual std::string_view name() const = 0;
};

Platform* createSDLPlatform();

} // namespace afterlight
