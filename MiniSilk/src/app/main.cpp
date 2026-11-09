#include <iostream>
#include <chrono>
#include <easyx.h>
#include "../core/world.h"
#include "../core/Math.h"
#include <random>
#include <cstdio>

using namespace mini;

class Dot:public Object
{
    public:
    Vec2 pos,vel;
    COLORREF color = RGB(230,230,230);
    int size = 3;

    Dot(Vec2 p,Vec2 v):pos(p),vel(v){}

    void update(float dt) override
    {
        pos += vel*dt;
        if(pos.x<0)     {pos.x = 0;      vel.x = -vel.x;}
        if(pos.x>WIN_W) {pos.x = WIN_W;  vel.x = -vel.x;}
        if(pos.y<0)     {pos.y = 0;      vel.y = -vel.y;}
        if(pos.y>WIN_H) {pos.y = WIN_H;  vel.y = -vel.y;}
    }

    void render() const
    {
        setfillcolor(color);
        solidrectangle(static_cast<int>(pos.x)-size,static_cast<int>(pos.y)-size,static_cast<int>(pos.x)+size,static_cast<int>(pos.y)+size);
    }
};

static double Now()
{
    using namespace std::chrono;
    static const auto t0 = steady_clock::now();
    return duration<double>(steady_clock::now()-t0).count();
}

int main()
{
    ::initgraph(WIN_W,WIN_H);
    ::BeginBatchDraw();

    std::mt19937 rng(12345);//随机数种子
    std::uniform_real_distribution<float> px(0.f,static_cast<float>(WIN_W)),py(0.f,static_cast<float>(WIN_H));//随机位置
    std::uniform_real_distribution<float> pv(-200.f,200.f);//随机速度


    for(int i = 0;i<10;i++)
    {
        gWorld.spawn<Dot>(Vec2{px(rng),py(rng)},Vec2{pv(rng),pv(rng)});
    }

    // float x = WIN_W/2;
    // float y = WIN_H/2;
    int frames = 0;
    char buf[64]{};//帧数显示字符串缓冲区
    std::vector<Dot*> alive; 


    double last = Now();
    double fpsTimer = 0.f;
    double spwanTimer = 0.f;
    int spwanCount = 0;

    while(true)
        {
            if(GetAsyncKeyState(VK_ESCAPE)&0x8000)  break;

            double now = Now();
            float dt = static_cast<float>(now-last);//Delta Time，时间增量
            last = now;
            
            //----更新
            bool sNow = (GetAsyncKeyState('S') & 0x8000) != 0;
            bool dNow = (GetAsyncKeyState('D') & 0x8000) != 0;

            if(sNow)
            {
                spwanTimer += dt;
                while(spwanTimer >= 0.01)
                {
                    spwanTimer -= 0.01;
                    Dot* pd = gWorld.spawn<Dot>(Vec2{px(rng),py(rng)},Vec2{pv(rng),pv(rng)});
                    alive.push_back(pd);
                    spwanCount++;
                }
            }
            else spwanTimer = 0.f;
            if(dNow)
            {
                gWorld.destroy(alive.front());
                alive.erase(alive.begin());
            }
            if(GetAsyncKeyState('R')&0x8000)
            {
                for(Dot* d:alive)
                {
                    gWorld.destroy(d);
                    alive.clear();
                }
            }
            
            // float vx = 0.f,vy = 0.f;//x,y方向速度
            // if((GetAsyncKeyState('A')&0x8000) )vx -= 1.f;
            // if((GetAsyncKeyState('D')&0x8000) )vx += 1.f;
            // if((GetAsyncKeyState('W')&0x8000) )vy -= 1.f;
            // if((GetAsyncKeyState('S')&0x8000) )vy += 1.f;
            // if(vx!=0.f && vy!=0.f)//斜向不加速
            // {   
            //     const float k = 0.7071f;
            //     vx *= k;
            //     vy *= k;
            // }
            // x += vx*400.f * dt;
            // y += vy*400.f * dt;
            
            gWorld.update(dt);
            //渲染
            ::cleardevice();//清理后台缓冲

            for(Object* pobj:gWorld.getAll())
            {
                static_cast<Dot*>(pobj)->render();
            }

            // ::setfillcolor(RGB(60,60,60));
            // ::solidrectangle(static_cast<int>(x)-20,static_cast<int>(y)-40,
            // static_cast<int>(x)+20,static_cast<int>(y)+40);
            frames++;
            fpsTimer += dt;
            if(fpsTimer >= 0.5)
            {
                std::snprintf(buf,sizeof buf,"FPS: %.0f   frame: %.2f ms",frames / fpsTimer,fpsTimer * 1000.0 / frames);
                fpsTimer = 0.f;
                frames = 0;
            }
            settextcolor(RGB(255, 200, 15));
            settextstyle(22, 0, _T("Consolas"));
            outtextxy(10, 8, buf);

            ::FlushBatchDraw();                         // 后台缓冲一次性呈现
            Sleep(1);

        }
    ::EndBatchDraw();
    ::closegraph();

    return 0;

}



