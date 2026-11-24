#pragma once

#include "Actor.h"
#include "RenderComponent.h"
#include "Animator.h"
#include "../core/world.h"

namespace mini
{
class Effect:public Actor
{
    public:
    void beginPlay() override
    {
        m_prc = constructComponent<RenderComponent>();
        m_panim = constructComponent<Animator>();
        m_panim->setUpAttachment(m_prc);
    }

    void play(const std::string& state){m_panim->play(state);}

    Animator* getAnimator(){return m_panim;}

    void AutoDestroyOnWrap()
    {
        if(auto* a = m_panim->getCurrentAnimation())
        {
            a->setOnWrap([this](){gWorld.destroy(this);});
        }
    }


    private:
    RenderComponent*    m_prc = nullptr;
    Animator*           m_panim = nullptr;
};
}