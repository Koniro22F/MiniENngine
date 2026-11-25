#pragma once

#ifdef MY_PROJECT_DEBUG

    #define DBG_ONLY(code) code

#else

    #define DBG_ONLY(code) (void(0))

#endif