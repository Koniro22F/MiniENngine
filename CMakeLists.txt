

cmake_minimum_required(VERSION 3.20)
project(MiniSilk LANGUAGES CXX)

add_executable(minisilk MiniSilk/src/app/main.cpp)

target_link_libraries(minisilk PRIVATE minisilk_engine)


add_subdirectory(test)
add_subdirectory(MiniSilk/src/core)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#   C:/ming64/x86_64-w64-mingw32/include/{easyx.h,graphics.h}
#   C:/ming64/x86_64-w64-mingw32/lib/libeasyx.a
include (CTest)
enable_testing()
