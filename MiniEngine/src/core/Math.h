#pragma once

#include <math.h>
#include <algorithm>

namespace  mini
{
    inline constexpr int WIN_W = 1200;
    inline constexpr int WIN_H = 800;

    double now();

    struct Vec2
    {
        float x = 0,y = 0;

        Vec2() = default;

        Vec2(float x_,float y_):x(x_),y(y_){}

        Vec2 operator+(const Vec2& other)const
        {
            return Vec2{x + other.x, y + other.y};
        }

        Vec2 operator-(const Vec2& other)const
        {
            return Vec2{x - other.x, y - other.y};
        }

        Vec2 operator*(float s)const
        {
            return Vec2{x * s, y * s};
        }

        Vec2 operator/(float s)const
        {
            return Vec2{x / s, y / s};
        }
        Vec2& operator*=(float s) { x *= s; y *= s; return *this; }
        Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }

        Vec2& operator+=(const Vec2& other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }

        static Vec2 rotate(float deg,const Vec2& v)
        {
            float rad = 3.1415926f*deg/180.f;
            float sindeg = std::sin(rad);
            float cosdeg = std::cos(rad);
            return {v.x * cosdeg - v.y * sindeg, v.x * sindeg + v.y * cosdeg};
        } 

        float length() const
        {
            return std::sqrt(x*x+y*y);
        }

        float dot(const Vec2& other) const//点积
        {
            return x*other.x+y*other.y;
        }
        Vec2 nomallized()const//向量归一化
        {
            float l = length();
            return l>1e-6f?Vec2{x/l,y/l}:Vec2{};
        }
        inline Vec2 lerp(const Vec2& a,const Vec2& b,float t)
        {
            return a + (b-a) * t;
        }
        inline float clamp(float v,float lo,float hi)
        {
            return (std::max)(lo,(std::min)(hi,v));
        }
    };
}

