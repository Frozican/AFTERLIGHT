cmake_minimum_required(VERSION 3.24)
project(AFTERLIGHT VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EMSCRIPTEN)
  include(FetchContent)
  set(SDL_SHARED OFF CACHE BOOL "" FORCE)
  set(SDL_STATIC ON CACHE BOOL "" FORCE)
  set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
  set(SDL_TESTS OFF CACHE BOOL "" FORCE)
  set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.10
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(SDL3)
else()
  find_package(SDL3 CONFIG REQUIRED)
endif()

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
  target_link_options(afterlight PRIVATE
    "-sALLOW_MEMORY_GROWTH=1"
    "-sMIN_WEBGL_VERSION=2"
    "-sMAX_WEBGL_VERSION=2"
    "-sEXIT_RUNTIME=0"
    "--shell-file=${CMAKE_SOURCE_DIR}/web/shell.html"
  )
  set_target_properties(afterlight PROPERTIES SUFFIX ".html")
endif()
