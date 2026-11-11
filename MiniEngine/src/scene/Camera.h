#pragma once
#include "../core/Math.h"

//屏幕坐标以屏幕中心为原点

namespace mini
{
    class Camera
    {
        public:
        Vec2 m_position;//相机坐标
        float zoom = 1.f;//放大系数

        //屏幕坐标转世界坐标
        Vec2 screenToWorld(const Vec2& sp) const
        {
            return (sp-Vec2{WIN_W*0.5f,WIN_H*0.5f}) / zoom+m_position;
        }

        //世界坐标转屏幕坐标
        Vec2 worldToScreen(const Vec2& wp) const
        {
            return (wp - m_position)*zoom + Vec2{WIN_W*0.5f,WIN_H*0.5f};
        }
    };
}