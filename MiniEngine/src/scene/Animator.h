#pragma once

#include "ActorComponent.h"
#include "Animation.h"
#include "RenderComponent.h"
#include "../core/ResourceManager.h"
#include "../MyDebug.h"

#include <string>
#include <unordered_map>


namespace mini
{
    // 动画播放器：只管"当前播哪段、播到第几帧"，把帧推给 RenderComponent。
    class Animator : public ActorComponent
    {
    public:
        void setUpAttachment(RenderComponent* pr) { m_prenderComp = pr; }

        bool add(const std::string& state, const std::wstring& folder, int count,
                 float interval = 0.1f, bool looping = true)
        {
            if (count <= 0)
            {
                DBG_STRING("[Animator]:图片资源加载失败,count不得<=0")
                return false;
            }

            Animation a;
            a.m_interval = interval;
            a.m_looping  = looping;
            a.m_frames.reserve(static_cast<size_t>(count));

            for (int i = 0; i < count; ++i)
            {
                const std::wstring path = folder + L"/" + std::to_wstring(i) + L".png";
                IMAGE* pimg = ResourceManager::get().load(path);
                if (!pimg)
                {
                    DBG_STRING("[Animator]:图片资源加载失败,路径不存在")
                    return false;
                }
                a.m_frames.push_back(pimg);
            }

            m_animations[state] = std::move(a);
            return true;
        }

        bool play(const std::string& state)
        {
            auto it = m_animations.find(state);
            if (it == m_animations.end())
            {
                std::printf("[Animator]: unknown state: %s\n", state.c_str());
                return false;
            }
            if (m_pcurAnm == &it->second && !it->second.isFinished()) { return true; }

            m_pcurAnm    = &it->second;
            m_curAnmName = state;
            m_pcurAnm->reset();
            pushToRenderer(/*force=*/true);
            return true;
        }

        bool playIfNot(const std::string& state)
        {
            return isPlaying(state) ? true : play(state);
        }

        bool isPlaying(const std::string& state) const
        {
            auto it = m_animations.find(state);
            return it != m_animations.end() && m_pcurAnm == &it->second;
        }

        bool isCurrentFinished() const { return m_pcurAnm && m_pcurAnm->isFinished(); }

        void setOnFinished(const std::string& state, std::function<void()> fn)
        {
            auto it = m_animations.find(state);
            if (it != m_animations.end()) { it->second.setOnFinished(std::move(fn)); }
        }
        void setOnWrap(const std::string& state, std::function<void()> fn)
        {
            auto it = m_animations.find(state);
            if (it != m_animations.end()) { it->second.setOnWrap(std::move(fn)); }
        }
        void addNotification(const std::string& state, int frame, std::function<void()> fn)
        {
            auto it = m_animations.find(state);
            if (it != m_animations.end()) { it->second.addNotification(frame, std::move(fn)); }
        }

        void update(float dt) override
        {
            if (!m_pcurAnm) { return; }
            m_pcurAnm->tick(dt);
            pushToRenderer(false);//默认不强制切换
        }

        Animation* getCurrentAnimation() { return m_pcurAnm; }
        const std::string& getState() const { return m_curAnmName; }

    private:
        void pushToRenderer(bool force)
        {
            if (!m_pcurAnm || !m_prenderComp) { return; }
            IMAGE* pimg = m_pcurAnm->current();
            if (!pimg) { return; }
            if (force || pimg != m_lastPushed)
            {
                m_prenderComp->setImage(pimg);
                m_lastPushed = pimg;
            }
        }

        RenderComponent* m_prenderComp = nullptr;
        std::unordered_map<std::string, Animation> m_animations;
        Animation*   m_pcurAnm = nullptr;
        std::string  m_curAnmName;
        IMAGE*       m_lastPushed = nullptr;
    };
}