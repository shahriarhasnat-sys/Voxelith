cmake_minimum_required(VERSION 3.20)
project(PixelGrid LANGUAGES C CXX)
include(FetchContent)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL2
    URL https://www.libsdl.org/release/SDL2-2.30.9.tar.gz
    URL_HASH SHA256=24b574f71c87a763f50704bbb630cbe38298d544a1f890f099a4696b1d6beba4)
FetchContent_MakeAvailable(SDL2)
add_executable(PixelGrid main.cpp)
target_compile_features(PixelGrid PRIVATE cxx_std_17)
target_link_libraries(PixelGrid PRIVATE SDL2::SDL2-static)
