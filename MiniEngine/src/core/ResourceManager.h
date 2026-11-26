#pragma once
#include "easyx.h"
#include <unordered_map>
#include <string>
#include "../MyDebug.h"

namespace mini
{
    class ResourceManager
    {
    public:
        static ResourceManager& get()
        {
            static ResourceManager s_instance;
            return s_instance;
        }

        // w、h 都为 0 时按原图尺寸加载；传非 0 则缩放到指定尺寸。
        IMAGE* load(const std::wstring& path, int w = 0, int h = 0)
        {
            auto it = m_cache.find(path);
            if (it != m_cache.end()) { return it->second; }

            IMAGE* pImg = new IMAGE();
            if (::loadimage(pImg, path.c_str(), w, h) != 0)
            {
                delete pImg;
                DBG_STRING("[ResourceManager]:图片资源加载失败")
                return nullptr;
            }
            m_cache.emplace(path, pImg);
            return pImg;
        }

        IMAGE* getMirrored(IMAGE* src)
        {
            if (!src) { return nullptr; }
            auto it = m_mirrorCache.find(src);
            if (it != m_mirrorCache.end()) { return it->second; }

            const int w = src->getwidth();
            const int h = src->getheight();
            if (w <= 0 || h <= 0) { return nullptr; }

            IMAGE* dst = new IMAGE(w, h);
            //像素搬运
            DWORD* s = GetImageBuffer(src);
            DWORD* d = GetImageBuffer(dst);
            if (!s || !d) { delete dst; return nullptr; }

            for (int y = 0; y < h; ++y)
            {
                const DWORD* sr = s + y * w;// 源图第 y 行首地址
                DWORD*       dr = d + y * w; // 目标图第 y 行首地址
                for (int x = 0; x < w; ++x) { dr[x] = sr[w - 1 - x]; }// 目标第 x 列 = 源第 (w-1-x) 列
            }
            m_mirrorCache.emplace(src, dst);
            return dst;
        }

        ~ResourceManager()
        {
            clear();
        }

        void clear()
        {
            for (auto& kv : m_mirrorCache) { delete kv.second; }
            m_mirrorCache.clear();
            for (auto& kv : m_cache) { delete kv.second; }
            m_cache.clear();
        }

        size_t loadedCount() const { return m_cache.size(); }

    private:
        ResourceManager() = default;
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        std::unordered_map<std::wstring, IMAGE*> m_cache;
        std::unordered_map<IMAGE*, IMAGE*>       m_mirrorCache;
    };
}