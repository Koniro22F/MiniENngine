#pragma once

#include "Actor.h"
#include "RenderComponent.h"
#include "Animator.h"
#include "../core/ResourceManager.h"
#include "../core/world.h"

namespace mini
{
    // 一次性特效：播完自己删自己。
    // 注意：gWorld.destroy 是【延迟删除】，回调里删自己是安全的。
    class Effect : public Actor
    {
    public:
        void beginPlay() override
        {
            Actor::beginPlay();                       // ← 幂等，重复调用不会重复建组件

            m_prc = constructComponent<RenderComponent>();
            m_prc->attachTo(getRoot());
            m_prc->setLayer(10);                      // 特效默认盖在最上面
            m_prc->setOrder(0);

            m_panim = constructComponent<Animator>();
            m_panim->setUpAttachment(m_prc);

            if (m_bPending) { applyPending(); }       // spawn 之后、beginPlay 之前就调了 playOnce 的情况
        }

        // 播一次，播完自毁。可以在 spawn 之后立刻调用（此时组件还没创建，会先记下来）。
        bool playOnce(const std::string& state, const std::wstring& folder, int count, float interval = 0.05f)
        {
            m_pendingState   = state;
            m_pendingFolder  = folder;
            m_pendingCount   = count;
            m_pendingInterval = interval;
            m_bPending       = true;

            if (m_panim) { return applyPending(); }
            return true;
        }

        void play(const std::string& state) { if (m_panim) { m_panim->play(state); } }
        Animator* getAnimator() { return m_panim; }
        RenderComponent* getRender() { return m_prc; }

    private:
        bool applyPending()
        {
            if (!m_panim) { return false; }
            if (!m_panim->add(m_pendingState, m_pendingFolder, m_pendingCount, m_pendingInterval, false))
            {
                gWorld.destroy(this);                 // 素材缺失也别留个隐形对象在场景里
                return false;
            }
            m_panim->play(m_pendingState);
            m_panim->setOnFinished(m_pendingState, [this]() { gWorld.destroy(this); });
            m_bPending = false;
            return true;
        }

        RenderComponent* m_prc = nullptr;
        Animator*        m_panim = nullptr;

        bool         m_bPending = false;
        std::string  m_pendingState;
        std::wstring m_pendingFolder;
        int          m_pendingCount = 0;
        float        m_pendingInterval = 0.05f;
    };
}