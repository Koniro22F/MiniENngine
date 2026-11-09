#include "Math.h"
#include <chrono>

double Now()
{
    using namespace std::chrono;
    static const auto t0 = steady_clock::now();
    return duration<double>(steady_clock::now()-t0).count();
}