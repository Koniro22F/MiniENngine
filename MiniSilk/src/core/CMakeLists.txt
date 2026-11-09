add_library(minisilk_engine STATIC     
    object.cpp
    world.cpp
    Math.cpp)

    
target_link_libraries(minisilk PUBLIC easyx winmm msimg32)