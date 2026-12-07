#pragma once

#include <algorithm>
#include <cmath>

namespace afterlight {

struct Vec2 {
  float x{0.0F};
  float y{0.0F};

  constexpr Vec2 operator+(Vec2 rhs) const noexcept { return {x + rhs.x, y + rhs.y}; }
  constexpr Vec2 operator-(Vec2 rhs) const noexcept { return {x - rhs.x, y - rhs.y}; }
  constexpr Vec2 operator*(float scalar) const noexcept { return {x * scalar, y * scalar}; }
  Vec2& operator+=(Vec2 rhs) noexcept { x += rhs.x; y += rhs.y; return *this; }
};

struct Rect {
  float x{0.0F};
  float y{0.0F};
  float w{0.0F};
  float h{0.0F};
};

struct Color {
  unsigned char r{255};
  unsigned char g{255};
  unsigned char b{255};
  unsigned char a{255};
};

inline bool intersects(const Rect& a, const Rect& b) noexcept {
  return a.x < b.x + b.w && a.x + a.w > b.x &&
         a.y < b.y + b.h && a.y + a.h > b.y;
}

inline float lengthSquared(Vec2 value) noexcept {
  return value.x * value.x + value.y * value.y;
}

inline Vec2 normalized(Vec2 value) noexcept {
  const float squared = lengthSquared(value);
  if (squared <= 0.000001F) return {};
  const float inverseLength = 1.0F / std::sqrt(squared);
  return value * inverseLength;
}

inline float clamp(float value, float low, float high) noexcept {
  return std::clamp(value, low, high);
}

} // namespace afterlight
