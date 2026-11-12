#include <iostream>
#include <chrono>
#include <easyx.h>
#include "../core/world.h"
#include "../core/Math.h"
#include "../core/ResourceManager.h"
#include <random>
#include <cstdio>
#include <tchar.h>
#include "../scene/Actor.h"
#include "../scene/ActorComponent.h"
#include "../scene/SceneComponent.h"
#include "../scene/RenderComponent.h"



using namespace mini;

std::mt19937 rng(12345);
std::uniform_real_distribution<float> posx(0.f,WIN_W),posy(0.f,WIN_H);


class Block:public Actor
{
    public:
    Block(Vec2 pos,Vec2 size,COLORREF color)
    {
        setLocalPosition(pos);
        m_pRoot->setLocalScale(size);
        m_color = color;
    }
    void draw()
    {
        setfillcolor(m_color);
        Vec2 pos = getWorldPosition();
        float half = 20.f * getWorldScale().x;
        solidrectangle(static_cast<int>(pos.x-half),static_cast<int>(pos.y-half),static_cast<int>(pos.x+half),static_cast<int>(pos.y+half));
    }
    void update(float dt) override
    {

    }
    private:
    COLORREF m_color;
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

    // float x = WIN_W/2;
    // float y = WIN_H/2;
    int frames = 0;
    TCHAR buf[64]{};//帧数显示字符串缓冲区（UNICODE 下 TCHAR = wchar_t）


    double last = Now();
    double fpsTimer = 0.f;
    double spwanTimer = 0.f;
    int spwanCount = 0;

    Vec2 pos1 = Vec2{200.f,200.f};
    Vec2 pos2 = Vec2{500.f,500.f};

    Vec2 size1 = Vec2{2,2};
    Vec2 size2 = Vec2{1,1};

    Block* pBig = gWorld.spawn<Block>(pos1,size1,RGB(60,60,60));
    Block* pSmall = gWorld.spawn<Block>(pos2,size2,RGB(60,60,60));

    pSmall->attachTo(pBig,false);

    while(true)
        {
            if(GetAsyncKeyState(VK_ESCAPE)&0x8000)  break;

            double now = Now();
            float dt = static_cast<float>(now-last);//Delta Time，时间增量
            last = now;

            
            gWorld.update(dt);

            if(GetAsyncKeyState('A') & 0x8000)
            {
                pBig->addLocalPosition(Vec2{-10.f,0.f});
            }
            if(GetAsyncKeyState('D') & 0x8000)
            {
                pBig->addLocalPosition(Vec2{10.f,0.f});
            }
            if(GetAsyncKeyState('W') & 0x8000)
            {
                pBig->addLocalPosition(Vec2{0.f,-10.f});
            }
            if(GetAsyncKeyState('S') & 0x8000)
            {
                pBig->addLocalPosition(Vec2{0.f,10.f});
            }
            if(GetAsyncKeyState('Q') & 0x8000)
            {
                pBig->addLocalRotation(1.f);
            }
            if(GetAsyncKeyState('E') & 0x8000)
            {
                pBig->addLocalRotation(-1.f);
            }
            if(GetAsyncKeyState('Z') & 0x8000)
            {
                pBig->addLocalScale(Vec2{0.1f,0.1f});
            }
            if(GetAsyncKeyState('X') & 0x8000)
            {
                pBig->addLocalScale(Vec2{-0.1f,-0.1f});
            }
            if(GetAsyncKeyState(VK_SPACE) & 0x0001)
            {
                gWorld.spawn<Block>(Vec2{posx(rng),posy(rng)},size2,RGB(60,60,60))->attachTo(pBig);
            }
            if(GetAsyncKeyState(VK_DELETE) & 0x0001)
            {
                if (pBig) gWorld.destroy(pBig);
                pBig = nullptr; pSmall = nullptr;   // 级联销毁会带走 pSmall
            }
            //渲染
            ::cleardevice();//清理后台缓冲

            for (Object* p : gWorld.getAll())
            static_cast<Block*>(p)->draw();   // 清屏之后再画

            frames++;
            fpsTimer += dt;
            if(fpsTimer >= 0.5)
            {
                _stprintf_s(buf, 64, _T("FPS: %.0f   frame: %.2f ms"), frames / fpsTimer, fpsTimer * 1000.0 / frames);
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



