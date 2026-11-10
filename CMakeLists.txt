

cmake_minimum_required(VERSION 3.20)
project(MiniSilk LANGUAGES CXX)

add_executable(minisilk MiniEngine/src/app/main.cpp MiniEngine/src/scene/ActorComponent.cpp)

target_link_libraries(minisilk PRIVATE miniengine)


##add_subdirectory(test)

add_subdirectory(MiniEngine/src/core)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#   C:/ming64/x86_64-w64-mingw32/include/{easyx.h,graphics.h}
#   C:/ming64/x86_64-w64-mingw32/lib/libeasyx.a
include (CTest)
enable_testing()
