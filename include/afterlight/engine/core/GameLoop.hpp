#pragma once
#include <functional>
namespace afterlight {
class GameLoop {
public:
  using PollEvents = std::function<bool()>;
  using Update = std::function<void(double)>;
  using Render = std::function<void(float)>;
  void run(const PollEvents&, const Update&, const Render&);
};
}
