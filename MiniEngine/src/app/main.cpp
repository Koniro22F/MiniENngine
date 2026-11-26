#include <iostream>
#include <chrono>
#include <easyx.h>
#include <cstdio>
#include <random>
#include "../core/world.h"
#include "../core/Math.h"
#include "../core/ResourceManager.h"
#include "../scene/Actor.h"
#include "../scene/ActorComponent.h"
#include "../scene/SceneComponent.h"
#include "../scene/RenderComponent.h"
#include "../scene/Animation.h"
#include "../scene/Animator.h"
#include "../scene/Effect.h"

using namespace mini;

namespace
{
    constexpr wchar_t* idleDir = L"Asset\\Animations\\Player\\Idle";
    constexpr wchar_t* walkDir    = L"Asset\\Animations\\Player\\Walk";
    constexpr wchar_t* attackDir  = L"Asset\\Animations\\Player\\Attack_0";

    void drawHud(float fps, size_t objs)
    {
        TCHAR buf[128] = { 0 };
        _stprintf_s(buf, 128, _T("FPS: %.0f   objects: %zu   ESC 退出 / K 特效 / V 显隐"), fps, objs);
        settextcolor(RGB(255, 200, 15));
        outtextxy(10, 8, buf);
    }
}

class Block : public Actor
{
public:
    Block(const Vec2& size, COLORREF color, int layer, int order = 0)
        : m_size(size), m_color(color), m_layer(layer), m_order(order) {}

    void beginPlay() override
    {
        Actor::beginPlay();

        m_render = constructComponent<RenderComponent>();
        m_render->attachTo(getRoot());
        m_render->setSize(m_size);
        m_render->setColor(m_color);
        m_render->setLayer(m_layer);
        m_render->setOrder(m_order);
    }

    RenderComponent* getRender() const { return m_render; }

private:
    RenderComponent* m_render = nullptr;
    Vec2     m_size;
    COLORREF m_color;
    int      m_layer;
    int      m_order;
};

class Player : public Actor
{
public:
    explicit Player(int layer = 1, int order = 1) : m_layer(layer), m_order(order) {}

    void beginPlay() override
    {
        Actor::beginPlay();

        m_prender = constructComponent<RenderComponent>();
        m_prender->attachTo(getRoot());
        m_prender->setLayer(m_layer);
        m_prender->setOrder(m_order);

        m_panim = constructComponent<Animator>();
        m_panim->setUpAttachment(m_prender);

        m_panim->add("idle",idleDir,  6, 0.1f, true);
        m_panim->add("walk",walkDir,     8, 0.1f, true);
        m_panim->add("attack",attackDir,  5, 0.1f, false);

        m_panim->setOnFinished("attack", [this]() { m_panim->play("idle"); });

        m_panim->play("idle");
        getRoot()->setLocalScale(Vec2{ 0.5f, 0.5f });
    }

    void setFacingRight(bool right)
    {
        if (!m_prender) { return; }
        m_prender->setFlipX(!right);          // 用镜像，而不是把 scale 设成负数
    }

    Animator* getAnim() const { return m_panim; }
    RenderComponent* getRender() const { return m_prender; }

private:
    int m_layer;
    int m_order;
    RenderComponent* m_prender = nullptr;
    Animator*        m_panim = nullptr;
};

int main()
{
    ::initgraph(WIN_W, WIN_H);
    ::BeginBatchDraw();
    ::setbkmode(TRANSPARENT);

    Actor* ground = gWorld.spawn<Block>(Vec2{ 4000.f, 120.f }, RGB(55, 55, 65), 0);
    ground->setLocalPosition(Vec2{ 0.f, 300.f });

    // 三层重叠：layer 越大越后画；同 layer 同 order 现在也按注册序号稳定排序
    Actor* back  = gWorld.spawn<Block>(Vec2{ 300.f, 300.f }, RGB(120, 60, 60), 1);
    Actor* mid   = gWorld.spawn<Block>(Vec2{ 300.f, 300.f }, RGB(60, 120, 60), 2);
    Actor* front = gWorld.spawn<Block>(Vec2{ 300.f, 300.f }, RGB(60, 60, 120), 3);
    back->setLocalPosition(Vec2{ -220.f, 100.f });
    mid->setLocalPosition(Vec2{    0.f, 100.f });
    front->setLocalPosition(Vec2{ 220.f, 100.f });


    Player* player = gWorld.spawn<Player>(5, 0);
    player->setLocalPosition(Vec2{ 0.f, 240.f });

    double last = mini::now();
    double fpsAcc = 0.0;
    int    fpsCnt = 0;
    float  fps = 0.f;
    bool   bFrontVisible = true;

    // HUD 必须画在 cleardevice 之后、FlushBatchDraw 之前，
    // 所以走 World 的覆盖层钩子，而不是在 render() 之后再 outtextxy（那样下一帧就被擦了）。
    gWorld.setOverlay([&]() { drawHud(fps, gWorld.getCount()); });

    while (true)
    {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { break; }

        const double tNow = mini::now();
        const float  rawDt = static_cast<float>(tNow - last);
        last = tNow;
        const float dt = (std::min)(rawDt, 0.05f);   // 钳制：拖窗口/断点后不要一步跳太远

        gWorld.update(dt);

        Animator* anim = player->getAnim();
        if (!anim) { continue; }                     // spawn 后第一帧 beginPlay 还没跑

        Vec2 dir{ 0.f, 0.f };
        if (GetAsyncKeyState('A') & 0x8000) { dir.x -= 1.f; player->setFacingRight(false); }
        if (GetAsyncKeyState('D') & 0x8000) { dir.x += 1.f; player->setFacingRight(true); }
        if (GetAsyncKeyState('W') & 0x8000) { dir.y -= 1.f; }
        if (GetAsyncKeyState('S') & 0x8000) { dir.y += 1.f; }

        if (dir.x != 0.f || dir.y != 0.f)
        {
            player->setLocalPosition(player->getLocalPosition() + dir.nomallized() * (300.f * dt));
            anim->playIfNot("walk");
        }
        else if (!anim->isPlaying("attack"))
        {
            anim->playIfNot("idle");              // 攻击中不要被站姿打断
        }

        if (GetAsyncKeyState('J') & 0x0001) { anim->playIfNot("attack"); }

        gWorld.getCamera().setPosition(player->getWorldPosition());
        gWorld.render();

        // 4) FPS 统计
        fpsAcc += rawDt; ++fpsCnt;
        if (fpsAcc >= 0.5) { fps = static_cast<float>(fpsCnt / fpsAcc); fpsAcc = 0.0; fpsCnt = 0; }

        Sleep(1);
    }

    ::EndBatchDraw();
    ::closegraph();

    std::printf("loaded images: %zu\n", ResourceManager::get().loadedCount());
    return 0;
}