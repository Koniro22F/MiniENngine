#pragma once
#include "easyx.h"
#include <unordered_map>

namespace mini
{
    class Resorcemanager
    {

    private:
    std::unordered_map<std::string,IMAGE*> m_cache;
    };
}