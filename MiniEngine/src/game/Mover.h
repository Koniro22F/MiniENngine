#pragma once

#include "../scene/Actor.h"
#include <cmath>

namespace mini
{
enum class MoveState{Ground,Air,Dashing};

struct FInputState
{
    float levelDirection    = 0.f;
    bool jumpPressed        = false;
    bool jumpHeld           = false;
    bool jumpReleased       = false;
    bool dashPressed        = false;
    bool runHeld            = false;
};

//外部接口
//    virtual void gatherInput(float dt) {}
//    virtual void consumeInput(float dt) {}
class Mover : public Actor
{
    public:
    FInputState m_inputState = {};
    bool m_onGround = false;
    MoveState m_moveState = MoveState::Ground;
    bool m_facingRight = true;

    void dashInit(float dashtime_,float dashSpeed_)
    {
        m_dashtime  = dashtime_;
        m_dashSpeed = dashSpeed_;
    }

    void walkInit(float walkSpeed_,float runSpeed_)
    {
        m_walkSpeed  = walkSpeed_;
        m_runSpeed = runSpeed_;
    }

    void jumpInit(float jumpSpeed_)
    {
        m_jumpSpeed = jumpSpeed_;
    }

    void update(float dt) override
    {
        Actor::update(dt);
        gatherInput(dt);
        if (m_inputState.levelDirection != 0.f)
            m_facingRight = (m_inputState.levelDirection > 0.f);
        consumeInput(dt);
        simulate(dt);
    }

    void jump()
    {
        m_velocity.y = -m_jumpSpeed;
        m_onGround = false;
        m_moveState = MoveState::Air;
    }

    void jumpCut()
    {
        if (m_velocity.y < 0.f){m_velocity.y *= jumpCutNum;}
    }

    Vec2 velocity() const { return m_velocity; }

    //1/2速度乘持续时间近似等于冲刺位移像素值
    void startDash()
    {
        m_moveState = MoveState::Dashing;
        m_dashTimer = m_dashtime;
        m_dashAccel = m_dashSpeed/m_dashtime;
    }

    const Vec2& getVelocity() {return m_velocity; }

    protected:
    virtual void gatherInput(float dt) {}
    virtual void consumeInput(float dt) {}

    private:
    //物理演算
    void simulate(float dt)
    {
        if(m_moveState == MoveState::Dashing)
        {
            m_velocity.y = 0;
            float dashSpeed = ((m_facingRight?(1.f):(-1.f))) * m_dashSpeed;
            m_velocity.x = moveToward(m_velocity.x, dashSpeed, m_dashAccel*dt);
            m_dashTimer -= dt;
            if(m_dashTimer <= 0) {m_moveState = m_onGround?MoveState::Ground:MoveState::Air;}
        }
        else
        {
            m_velocity.x = moveToward(m_velocity.x,(m_moveState == MoveState::Air)?m_velocity.x:levelSpeed(),levelAccel * dt);
            m_velocity.y += gravity*dt;
        }

        addLocalPosition(m_velocity * dt);

        //临时地面
        const float groundY = 200.f;
        if (getLocalPosition().y >= groundY)
        {
            setLocalPosition({getLocalPosition().x, groundY});
            if (m_velocity.y > 0.f) m_velocity.y = 0.f;
            if (!m_onGround)
            {
                m_onGround = true;
                if (m_moveState == MoveState::Air) m_moveState = MoveState::Ground;
            }
        }
    }



    float levelSpeed()
    {
        if(m_inputState.levelDirection == 0.f) {return 0.f;}
        float speed = m_inputState.runHeld ? m_runSpeed : m_walkSpeed;
        return (m_inputState.levelDirection > 0.f) ? speed : -speed;
    }

    float moveToward(float cur,float target,float step)
    {
        if(cur > target) {return max(cur-step,target);}
        if(cur < target) {return min(cur+step,target);}
        return target;
    }

    //dash
    float m_dashTimer = 0.f;
    float m_dashtime  = 0.2f;
    float m_dashSpeed = 1600.f;
    float m_dashAccel = m_dashSpeed/m_dashtime;

    //walk
    float m_walkSpeed = 300.f;
    float m_runSpeed  = 500.f;
    
    //jump
    float m_jumpSpeed = 1000.f;

    

    Vec2 m_velocity = {};

    static constexpr float gravity   = 2700.f;
    static constexpr float levelAccel  = 4200.f;
    static constexpr float jumpCutNum  = 0.4f;

    
};
}
