# 分层守卫：引擎目录（core/scene/...）里不许出现 #include "game/..."
# 由根 CMakeLists.txt 的 check_layers 目标调用：cmake -DSRC_DIR=... -P LayeringCheck.cmake
if(NOT EXISTS "${SRC_DIR}")
    message(FATAL_ERROR "LayeringCheck: SRC_DIR 不存在 -> ${SRC_DIR}")
endif()

file(GLOB_RECURSE FILES "${SRC_DIR}/*.h" "${SRC_DIR}/*.cpp")

set(VIOLATIONS "")

foreach(f ${FILES})
    # app / tests 目录允许越层（它们是顶层装配代码，天然可以 include 任何东西）
    if(f MATCHES "/app/" OR f MATCHES "/tests/")
        continue()
    endif()
    file(READ "${f}" CONTENT)
    if(CONTENT MATCHES "#include[ \t]*[\"<]game/")
        list(APPEND VIOLATIONS "${f}")
    endif()
endforeach()

if(VIOLATIONS)
    message(FATAL_ERROR "分层违规（引擎代码 include 了 game/）:\n ${VIOLATIONS}")
endif()

message(STATUS "LayeringCheck: ${SRC_DIR} 检查通过")
