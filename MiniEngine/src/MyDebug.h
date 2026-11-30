#pragma once

#include <iostream>

#ifdef MY_PROJECT_DEBUG

    #define DBG_STRING(string) std::cout<<(string)<<std::endl;
    #define DBG_ONLY(code) do\
    {\
        std::cerr<<"["<<__FILE__<<":"<<__LINE__<<"]";\
        std::cerr<<code<<std::endl;\
    }while(0)

#else
    #define DBG_ONLY(code) do{}while(0)
    #define DBG_STRING(string) do{}while(0)

#endif