

cmake_minimum_required(VERSION 3.20)
project(MiniSilk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(/utf-8)

add_executable(minisilk MiniEngine/src/app/main.cpp)

target_link_libraries(minisilk PRIVATE miniengine)

##子目录
add_subdirectory(MiniEngine)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#   C:/ming64/x86_64-w64-mingw32/include/{easyx.h,graphics.h}
#   C:/ming64/x86_64-w64-mingw32/lib/libeasyx.a

add_custom_target(check_layers ALL
    COMMAND ${CMAKE_COMMAND} -DSRC_DIR=${CMAKE_SOURCE_DIR}/src
    -P ${CMAKE_SOURCE_DIR}/LayeringCheck.cmake
    COMMENT "检查 Engine/Game 分层"
)

add_dependencies(minisilk check_layers)  

##开启测试
# include (CTest)
# enable_testing()