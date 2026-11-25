#pragma once
#include "easyx.h"
#include <unordered_map>
#include <string>

namespace mini
{
    // 全局唯一的图片缓存。
    // 设计要点：
    //  1) 单例用函数内 static，避免全局对象静态初始化顺序问题（IMAGE 必须先有 EasyX 环境）；
    //  2) 同一个路径只解码一次 —— 多个 Animator 引用同一目录时不会重复吃内存；
    //  3) 这里返回的 IMAGE* 归 ResourceManager 所有，调用方【不得 delete】。
    class ResourceManager
    {
    public:
        static ResourceManager& get()
        {
            static ResourceManager s_instance;   // 首次调用时构造，退出时析构
            return s_instance;
        }

        // 加载失败返回 nullptr（而不是返回一个半坏的 IMAGE）
        IMAGE* load(const std::wstring& path, int w = 0, int h = 0)
        {
            auto it = m_cache.find(path);
            if (it != m_cache.end()) { return it->second; }

            IMAGE* pImg = new IMAGE();
            if (::loadimage(pImg, path.c_str(), w, h) != 0)
            {
                delete pImg;
                return nullptr;
            }
            m_cache.emplace(path, pImg);
            ++m_hitMiss;   // 可选：用于统计到底加载了多少张
            return pImg;
        }

        // 水平镜像缓存：一张图只翻转一次，之后所有翻转绘制都复用。
        // 为什么要放到这里而不是每个 RenderComponent 自己存：
        //   动画每帧都会换 IMAGE*，组件级缓存等于每帧重新翻转一次（正是原工程掉帧的原因）；
        //   而"某张图的镜像"是全局唯一的，按 IMAGE* 缓存最省。
        IMAGE* getMirrored(IMAGE* src)
        {
            if (!src) { return nullptr; }
            auto it = m_mirrorCache.find(src);
            if (it != m_mirrorCache.end()) { return it->second; }

            const int w = src->getwidth();
            const int h = src->getheight();
            if (w <= 0 || h <= 0) { return nullptr; }

            IMAGE* dst = new IMAGE(w, h);
            DWORD* s = GetImageBuffer(src);
            DWORD* d = GetImageBuffer(dst);
            if (!s || !d) { delete dst; return nullptr; }

            for (int y = 0; y < h; ++y)
            {
                const DWORD* sr = s + y * w;
                DWORD*       dr = d + y * w;
                for (int x = 0; x < w; ++x) { dr[x] = sr[w - 1 - x]; }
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
        std::unordered_map<IMAGE*, IMAGE*>       m_mirrorCache;   // 原图 -> 镜像（都归本类所有）
        size_t m_hitMiss = 0;
    };
}