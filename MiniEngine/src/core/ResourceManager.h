#pragma once
#include "easyx.h"
#include <unordered_map>

namespace mini
{
    class ResourceManager
    {
        public:
        ~ResourceManager() {for (auto iPair:m_cache){delete iPair.second;}}

        IMAGE* load(const std::wstring& path,int w,int h)
        {
            //取已经创建的现有image
            std::unordered_map<std::wstring,IMAGE*>::iterator it = m_cache.find(path);
            if(it != m_cache.end()) {return (*it).second;}
            //没有则创建再返回
            IMAGE* pImg = new IMAGE();
            if(::loadimage(pImg,path.c_str(),w,h) != 0)
            {
                delete pImg;
                pImg = nullptr;
                return nullptr;
            }
            //创建成功
            m_cache[path] = pImg;  
            return pImg;
        }
    private:
    std::unordered_map<std::wstring,IMAGE*> m_cache;
    };
}