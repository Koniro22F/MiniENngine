#pragma once

#include <vector>
#include "easyx.h"

namespace mini
{
class Animation//动画数据
{
    public:
    float m_interval = 0.1f;
    std::vector<IMAGE*> m_frames;
    bool m_looping = true;
    bool m_finished = false;

    void reset(){m_index = 0;m_acc = 0.f;m_finished = false;}

    bool tick(float dt)
    {
        if(m_frames.empty() || m_finished){return false;}
        m_acc += dt;

        while(m_acc >= m_interval)
        {
            m_acc -= m_interval;
            if((m_index + 1)>=(m_frames.size()))
            {
                if(m_looping)
                {
                    m_index = 0;
                }
                else
                {
                    m_finished = true;
                    m_index = m_frames.size()-1;
                    break;
                }
            }
            else {m_index++;}
        }
    }

    void addNotification()
    {
        
    }

    int getIndex() const {return m_index;}

    IMAGE* current() const {return m_frames.empty()?nullptr:m_frames[m_index];}

    int count() const {return m_frames.size();}
    
    private:
    float m_acc = 0.f;//accumulator累加器
    int m_index;
};
}