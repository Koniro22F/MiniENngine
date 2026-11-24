#pragma once

#include "ActorComponent.h"
#include "Animation.h"
#include <unordered_map>

namespace mini
{  
    class RenderComponent;
    class Animator:public ActorComponent//播放器
    {
        public:
        void setUpAttachment(RenderComponent* pr){m_prenderComp = pr;}

        bool add(const std::string& state,const std::wstring& folder,int count)
        {
            Animation a;
            for(int i = 0;i<count;i++)
            {
                std::wstring path = folder +L"/"+ std::to_wstring(i)+L".png";
                IMAGE* pimg = new IMAGE();
                if(loadimage(pimg,path.c_str(),0,0) != 0)
                {
                    std::wcerr << L"[Animator] load failed: " << path << std::endl;
                    delete pimg;
                    for(IMAGE* f:a.m_frames){delete f;}
                    return false;
                }
                a.m_frames.push_back(pimg);
            }
            m_animations[state] = std::move(a);
            return true;
        }

        void play(const std::string& state)//调用某个动画数据并显示首帧
        {
            auto it = m_animations.find(state);
            if(it == m_animations.end()){ printf("[Animator] unknown state: %s\n", state.c_str()); return;}
            m_pcurAnm = &(*it).second;
            m_curAnmName = state;
            m_pcurAnm->reset();
            pushToRenderer();
        }

        bool isPlaying(const std::string& state)
        {
            return m_pcurAnm == &(*(m_animations.find(state))).second;
        }

        void update(float dt) override
        {
            if(!m_pcurAnm){return;}
            m_pcurAnm->tick(dt);
            pushToRenderer();
        }

        Animation* getCurrentAnimation(){return m_pcurAnm;}

        private:
        void pushToRenderer()//提取动画帧数据给渲染器
        {
            if(!m_pcurAnm || !m_prenderComp){return;}
            IMAGE* pimg = m_pcurAnm->current();
            if(pimg != m_lastPushed){m_prenderComp->setImage(pimg);m_lastPushed = pimg;}
        }

        RenderComponent* m_prenderComp = nullptr;
        std::unordered_map<std::string,Animation> m_animations;//该播放器管理下的所有动画数据，通过add方法添加
        Animation* m_pcurAnm = nullptr;//当前在使用的动画数据
        std::string m_curAnmName;
        IMAGE* m_lastPushed = nullptr;
    };
}