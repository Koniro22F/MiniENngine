#pragma once

#include "./Mover.h"
#include "../core/Math.h"

#include <windows.h>

namespace mini
{
class Player : public Mover
{
    public:
    void beginPlay() override
    {
        Mover::beginPlay();
        createvisual();

    }

    void update(float dt) override
    {
        Mover::update(dt);
        updateAnimState();
        m_pRender->setFlipX(!m_facingRight);

    }
    protected:
    void gatherInput(float dt) override
    {
        m_inputState.levelDirection = 0.f;
        if (GetAsyncKeyState('A') & 0x8000) m_inputState.levelDirection = -1.f;
        if (GetAsyncKeyState('D') & 0x8000) m_inputState.levelDirection = 1.f;

        m_inputState.jumpHeld =  (GetAsyncKeyState('K') & 0x8000) != 0;;
        m_inputState.jumpPressed = m_inputState.jumpHeld && !m_prevJump;
        m_inputState.jumpReleased = !m_inputState.jumpHeld && m_prevJump;
        m_prevJump            = m_inputState.jumpHeld;

        bool dashHeld  = (GetAsyncKeyState('L') & 0x8000) != 0;
        m_inputState.dashPressed = dashHeld && !m_prevDash;
        m_prevDash            = dashHeld;

        m_inputState.runHeld =  (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    }
    virtual void consumeInput(float dt) override
    {
        if(m_inputState.jumpPressed) {m_jumpTimer = m_jumpTime;}
        if(m_jumpTimer > 0)m_jumpTimer -= dt;
        if((m_jumpTimer > 0) && m_onGround)
        {
            jump();
            m_onGround = false;
        }
        if(m_inputState.jumpReleased){jumpCut();}

        if(m_inputState.dashPressed && m_moveState != MoveState::Dashing)
        {
            startDash();
        }
    }

    private:
    void createvisual()
    {
        m_pRender = constructComponent<RenderComponent>();
        m_pAnim = constructComponent<Animator>();
        m_pRender->attachTo(getRoot());
        m_pAnim->setUpAttachment(m_pRender);

        m_pRender->setLayer(5);
        setLocalScale({0.5f,0.5f});

        m_pAnim->add("idle", L"asset/Animations/Player/Idle",  6, 0.08f, true);
        m_pAnim->add("run",  L"asset/Animations/Player/Walk", 5, 0.07f, true);
        m_pAnim->add("jump", L"asset/Animations/Player/Jump",  6, 0.06f, false);
        m_pAnim->add("fall", L"asset/Animations/Player/Fall",  5, 0.08f, true);
        m_pAnim->add("dash", L"asset/Animations/Player/Dash",  9, 0.03f, false);

        m_pAnim->play("idle");
    }

    void updateAnimState()
    {
        const char* pState = "idle";
        switch (m_moveState)
        {
            case MoveState::Ground:
                pState =(abs(getVelocity().x)>10.f)?"run":"idle";
                break;
            case MoveState::Dashing:
                pState = "dash";
                break;
            case MoveState::Air:
                pState = (getVelocity().y < 0.f) ? "jump" : "fall";
                break;
            default:
                break;
        }
        if(!m_pAnim->isPlaying(pState)) {m_pAnim->play(pState);}
    }

    private:
    float m_jumpTimer = 0.f;
    float m_jumpTime = 0.1f;
    bool m_prevJump = false;
    bool m_prevDash = false;
    RenderComponent* m_pRender = nullptr;
    Animator* m_pAnim = nullptr;
};
}