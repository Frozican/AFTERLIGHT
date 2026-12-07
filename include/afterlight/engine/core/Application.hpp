#pragma once
#include <memory>
namespace afterlight {
class Platform;
class Renderer;
class AFTERLIGHTGame;
class Application {
public:
  Application();
  ~Application();
  Application(const Application&) = delete;
  Application& operator=(const Application&) = delete;
  int run();
private:
  std::unique_ptr<Platform> platform_;
  std::unique_ptr<Renderer> renderer_;
  std::unique_ptr<AFTERLIGHTGame> game_;
};
}
