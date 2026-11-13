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



int main()
{
    ::initgraph(WIN_W,WIN_H);
    ::BeginBatchDraw();

    // float x = WIN_W/2;
    // float y = WIN_H/2;
    int frames = 0;
    TCHAR buf[64]{};//帧数显示字符串缓冲区（UNICODE 下 TCHAR = wchar_t）


    double last = mini::now();
    double fpsTimer = 0.f;
    double spwanTimer = 0.f;
    int spwanCount = 0;

    while(true)
        {
            if(GetAsyncKeyState(VK_ESCAPE)&0x8000)  break;

            double now = mini::now();
            float dt = static_cast<float>(now-last);//Delta Time，时间增量
            last = now;

            gWorld.update(dt);
            //渲染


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

            gWorld.render();
            Sleep(1);

        }
    ::EndBatchDraw();
    ::closegraph();

    return 0;

}



