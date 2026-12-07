#pragma once
#include <cstdint>
namespace afterlight {
class Renderer {
public:
  virtual ~Renderer() = default;
  virtual bool initialize(void*) = 0;
  virtual void beginFrame() = 0;
  virtual void clear(std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t) = 0;
  virtual void present() = 0;
  virtual void shutdown() = 0;
};
Renderer* createSDLRenderer();
}
