#pragma once

#include "../scene/Actor.h"
#include <windows.h>

namespace mini
{
enum class Movestate{Ground,Air,Dashing};

class Character : public Actor
{
    public:
    Vec2  m_velocity = {};
    float m_gravity   = 2750.f;   // 像素/秒²（y 轴向下为正）
    float m_walkSpeed = 400.f;    // 像素/秒
    float m_jumpSpeed = 1250.f;   // 初速度向上为正
    bool  m_onGround  = false;
    Movestate m_state = Movestate::Ground;

    float m_groundY = 190.f;//临时地面线

    void update(float dt)   override
    {
        Actor::update(dt);

        // ---- 水平输入：只改位置，直接按 dt 积分 ----
        float axis = 0.f;
        if (GetAsyncKeyState('A') & 0x8000) { axis -= 1.f; }
        if (GetAsyncKeyState('D') & 0x8000) { axis += 1.f; }
        if (axis != 0.f) { addLocalPosition(Vec2{axis * m_walkSpeed * dt, 0.f}); }

        const bool kDown = (GetAsyncKeyState('K') & 0x8000) != 0;

        if (kDown && m_onGround)
        {
            m_velocity.y = -m_jumpSpeed;      // 负号 = 向上
            m_onGround   = false;
        }

        // ---- 重力：是“加速度 × dt”，不是“每帧减 2750” ----
        m_velocity.y += m_gravity * dt;

        // ---- 位置积分 ----
        addLocalPosition(m_velocity * dt);

        // ---- 临时地面兜底（阶段 7 换成碰撞盒判定）----
        if (getLocalPosition().y >= m_groundY)
        {
            setLocalPosition(Vec2{getLocalPosition().x, m_groundY});
            m_velocity.y = 0.f;
            m_onGround   = true;
        }
    }
};
}