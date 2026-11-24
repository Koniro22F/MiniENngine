#pragma once

#include <vector>
#include "easyx.h"
#include <functional>

namespace mini
{
class Animation//动画数据
{
    public:
    float m_interval = 0.125f;
    std::vector<IMAGE*> m_frames;
    bool m_looping = true;
    bool m_finished = false;

    void reset(){m_index = 0;m_acc = 0.f;m_finished = false;}

    bool tick(float dt)
    {
        if(m_frames.empty() || m_finished){return false;}
        m_acc += dt;

        bool wrapped = false;

        while(m_acc >= m_interval)
        {
            m_acc -= m_interval;
            if((m_index + 1)>=(m_frames.size()))
            {
                if(m_looping)
                {
                    m_index = 0;
                    wrapped = true;
                    if(m_onWrap){m_onWrap();}
                }
                else
                {
                    m_finished = true;
                    m_index = m_frames.size()-1;
                    break;
                }
            }
            else {m_index++;}
            //帧事件
            auto it = m_notifications.find(m_index);
            if(it != m_notifications.end())
            {
                it->second();
            }
        }
        return wrapped;
    }

    void addNotification(int frameIndex_,std::function<void()>fun_)//在对应帧序列增加帧事件
    {
        if(frameIndex_ >= 0)
        m_notifications[frameIndex_] =fun_;
    }

    void setOnWrap(std::function<void()> func_)
    {
        m_onWrap = std::move(func_);
    }

    int getIndex() const {return m_index;}

    IMAGE* current() const {return m_frames.empty()?nullptr:m_frames[m_index];}

    int count() const {return m_frames.size();}
    
    private:
    float m_acc = 0.f;//accumulator累加器
    int m_index;
    std::unordered_map<int,std::function<void()>> m_notifications;//存储每帧事件
    std::function<void()> m_onWrap;//循环首帧动画
};
}