cmake_minimum_required(VERSION 3.26)
project(MiniSilk LANGUAGES CXX)

# ---------------------------------------------------------------------------
# 头文件依赖（中文版 MSVC + Ninja 的一个真实坑）
#   ninja 记录头文件依赖靠 cl /showIncludes 的输出前缀 msvc_deps_prefix。
#   中文版 MSVC 输出"注意: 包含文件:"（GBK 字节），CMake 写进 rules.ninja 的
#   是 UTF-8 字节，两边对不上 → 依赖表是空的 → 改 .h 完全不触发重编译，
#   现象是"我明明改了代码，跑起来还是老样子"。
#   项目只有十来个文件，直接把所有头文件挂成每个 .cpp 的显式依赖，绕过这个坑。
# ---------------------------------------------------------------------------
file(GLOB_RECURSE MINISILK_HEADERS CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/MiniEngine/src/*.h")
file(GLOB_RECURSE MINISILK_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/MiniEngine/src/*.cpp")
foreach(_src IN LISTS MINISILK_SOURCES)
    set_source_files_properties("${_src}" PROPERTIES OBJECT_DEPENDS "${MINISILK_HEADERS}")
endforeach()

set(CMAKE_CXX_STANDARD 17)
# add_compile_options(/utf-8)


add_library(project_unicode INTERFACE)
if(MSVC)
    # 头文件依赖跟踪：ninja 靠 "Note: including file:" 前缀从头文件包含输出里
    # 提取依赖，前缀对不上（例如中文版 MSVC 输出"注意: 包含文件:"，而 CMake 写进
    # rules.ninja 的是 UTF-8 字节、cl 输出的是 GBK 字节）时，改 .h 不会触发重编译。
    # 这里固定成 ASCII 前缀，同时要求构建环境设 VSLANG=1033（见 CMakePresets.json）。
    set(CMAKE_CL_SHOWINCLUDES_PREFIX "Note: including file: ")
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