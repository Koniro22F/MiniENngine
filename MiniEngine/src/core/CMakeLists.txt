add_library(miniengine STATIC     
    object.cpp
    world.cpp
    Math.cpp)

    
target_link_libraries(miniengine PUBLIC easyx winmm msimg32)