#pragma once

#include <iostream>

#ifdef MY_PROJECT_DEBUG

    #define DBG_STRING(string) std::cout<<(string)<<std::endl;
    #define DBG_ONLY(code) code

#else

    #define DBG_STRING(string) (void(0))
    #define DBG_ONLY(code) (void(0))

#endif