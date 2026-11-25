cmake_minimum_required(VERSION 3.26)
project(MiniSilk LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
# add_compile_options(/utf-8)


add_library(project_unicode INTERFACE)
if(MSVC)
    target_compile_options(project_unicode INTERFACE /source-charset:utf-8)
else()##（GCC / Clang / MinGW）
    target_compile_options(project_unicode INTERFACE -finput-charset=UTF-8)
endif()
if(WIN32)
    target_compile_definitions(project_unicode INTERFACE UNICODE _UNICODE)
endif()

add_executable(minisilk MiniEngine/src/app/main.cpp)

target_link_libraries(minisilk PRIVATE project_unicode)
target_link_libraries(minisilk PRIVATE miniengine)

##子目录
add_subdirectory(MiniEngine)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#   C:/ming64/x86_64-w64-mingw32/include/{easyx.h,graphics.h}
#   C:/ming64/x86_64-w64-mingw32/lib/libeasyx.a

# add_custom_target(check_layers ALL
#     COMMAND ${CMAKE_COMMAND} -DSRC_DIR=${CMAKE_SOURCE_DIR}/MiniEngine/src
#     -P ${CMAKE_SOURCE_DIR}/LayeringCheck.cmake
#     COMMENT "检查 Engine/Game 分层"
# )
add_custom_target(check_layers
    COMMAND ${CMAKE_COMMAND} -DSRC_DIR=${CMAKE_SOURCE_DIR}/MiniEngine/src
            -P ${CMAKE_SOURCE_DIR}/LayeringCheck.cmake
    COMMENT "检查 Engine/Game 分层"
    VERBATIM
)

add_custom_command(TARGET minisilk POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    "${CMAKE_SOURCE_DIR}/asset"
    "$<TARGET_FILE_DIR:minisilk>/asset"
    COMMENT "同步 assert/ 到输出目录"
)


# add_dependencies(minisilk check_layers)  
# ↑ 想每次构建都跑分层检查，就把上面这行取消注释（或把 check_layers 加 ALL）  

##开启测试
# include (CTest)
# enable_testing()