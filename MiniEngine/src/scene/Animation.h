#pragma once

#include <vector>
#include <functional>
#include <unordered_map>
#include <cstddef>
#include "easyx.h"

namespace mini
{
    // 一段动画的【数据 + 播放进度】。
    // 生命周期约定：m_frames 里的 IMAGE* 归 ResourceManager 所有，
    //   所以本类不 delete、也不需要析构函数（原来每帧 new 出来的图会全部泄漏）。
    class Animation
    {
    public:
        float m_interval = 0.125f;              // 每帧秒数
        std::vector<IMAGE*> m_frames;           // 非拥有指针
        bool  m_looping  = true;
        bool  m_finished = false;

        void reset() { m_index = 0; m_acc = 0.f; m_finished = false; }

        // 返回 true 表示本次 tick 内发生过"循环回绕"
        bool tick(float dt)
        {
            if (m_frames.empty() || m_finished) { return false; }

            const int last = static_cast<int>(m_frames.size()) - 1;
            m_acc += dt;
            bool wrapped = false;

            // 用 while 而不是 if：掉帧时一帧内补多帧，保证【动画总时长】不变
            while (m_acc >= m_interval)
            {
                m_acc -= m_interval;

                int next = m_index + 1;
                if (next > last)
                {
                    if (!m_looping)
                    {
                        // 非循环：停在最后一帧，补发最后一帧事件，然后只通知一次"播完"
                        m_finished = true;
                        m_index = last;
                        fireNotification(m_index);
                        if (m_onFinished) { m_onFinished(); }
                        return wrapped;
                    }
                    next = 0;
                    wrapped = true;
                    if (m_onWrap) { m_onWrap(); }
                }
                m_index = next;
                fireNotification(m_index);
            }
            return wrapped;
        }

        void addNotification(int frameIndex, std::function<void()> fun)
        {
            if (frameIndex >= 0) { m_notifications[frameIndex] = std::move(fun); }
        }
        void setOnWrap(std::function<void()> func)     { m_onWrap = std::move(func); }
        void setOnFinished(std::function<void()> func) { m_onFinished = std::move(func); }

        int    getIndex() const { return m_index; }
        int    count()    const { return static_cast<int>(m_frames.size()); }
        bool   isFinished() const { return m_finished; }
        IMAGE* current()  const { return m_frames.empty() ? nullptr : m_frames[m_index]; }

    private:
        void fireNotification(int idx)
        {
            auto it = m_notifications.find(idx);
            if (it != m_notifications.end()) { it->second(); }
        }

        float m_acc = 0.f;
        int   m_index = 0;                      // ← 必须初始化，否则 reset() 之前就是未定义值
        std::unordered_map<int, std::function<void()>> m_notifications;
        std::function<void()> m_onWrap;         // 循环回绕到第 0 帧
        std::function<void()> m_onFinished;     // 非循环播完一次
    };
}