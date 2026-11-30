add_library(miniengine STATIC     
src/core/object.cpp
src/core/world.cpp
src/core/Math.cpp
src/scene/ActorComponent.cpp
src/scene/RenderComponent.cpp)

target_sources(miniengine PUBLIC
src/core/ResourceManager.h
src/scene/Effect.h
src/scene/Actor.h
src/scene/ActorComponent.h
src/scene/Animation.h
src/scene/Camera.h
src/scene/RenderComponent.h
src/scene/SceneComponent.h
src/MyDebug.h
src/pch.h
)

target_link_libraries(miniengine PRIVATE project_unicode)

set(EASYX_ROOT "E:/EasyX")

# 头文件：easyx.h / graphics.h
target_include_directories(miniengine PUBLIC "${EASYX_ROOT}/include")
target_include_directories(miniengine PUBLIC "${CMAKE_SOURCE_DIR}")

##当前编译环境下，一个 void* 指针占几个字节（Byte）
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(EASYX_LIB_DIR "${EASYX_ROOT}/lib/x64")
else()
    set(EASYX_LIB_DIR "${EASYX_ROOT}/lib/x86")
endif()

target_link_directories(miniengine PUBLIC "${EASYX_LIB_DIR}")

target_precompile_headers(miniengine PRIVATE "src/pch.h")

target_compile_definitions(miniengine PUBLIC 
$<$<CONFIG:Debug,RelWithDebInfo>:MY_PROJECT_DEBUG>
)

target_link_libraries(miniengine PUBLIC
    user32 gdi32 gdiplus msimg32 winmm imm32
    ole32 oleaut32 uuid shell32 advapi32 comdlg32 winspool)

# ---------------------------------------------------------------------------
# 头文件依赖（原因见根 CMakeLists.txt 顶部说明）：中文版 MSVC + Ninja 下
# /showIncludes 的前缀对不上，头文件依赖表是空的，改 .h 不会触发重编译。
# 项目很小，把 src 下所有头文件挂成每个 .cpp 的显式依赖即可。
# ---------------------------------------------------------------------------
file(GLOB_RECURSE MINIENGINE_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
get_target_property(MINIENGINE_SOURCES miniengine SOURCES)
foreach(_src IN LISTS MINIENGINE_SOURCES)
    if(_src MATCHES "\\.cpp$")
        set_source_files_properties("${_src}" PROPERTIES OBJECT_DEPENDS "${MINIENGINE_HEADERS}")
    endif()
endforeach()

