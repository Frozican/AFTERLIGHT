cmake_minimum_required(VERSION 3.24)
project(AFTERLIGHT VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED)

add_executable(afterlight
  src/main.cpp
  src/engine/core/Application.cpp
  src/engine/core/GameLoop.cpp
  src/engine/platform/SDLPlatform.cpp
  src/engine/graphics/SDLRenderer.cpp
  src/engine/world/Camera2D.cpp
  src/engine/world/World.cpp
  src/game/AFTERLIGHTGame.cpp
)
target_include_directories(afterlight PRIVATE include)
target_link_libraries(afterlight PRIVATE SDL3::SDL3)

if(MSVC)
  target_compile_options(afterlight PRIVATE /W4 /permissive-)
else()
  target_compile_options(afterlight PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EMSCRIPTEN)
  message(STATUS "Emscripten detected. Browser main-loop integration is not implemented yet.")
  target_link_options(afterlight PRIVATE
    "-sUSE_SDL=3"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sMIN_WEBGL_VERSION=2"
    "-sMAX_WEBGL_VERSION=2"
    "-sWASM=1"
  )
  set_target_properties(afterlight PROPERTIES SUFFIX ".html")
endif()
