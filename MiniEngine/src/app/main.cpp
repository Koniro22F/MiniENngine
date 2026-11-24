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
#include "../scene/Animation.h"
#include "../scene/Animator.h"

using namespace mini;

class Block : public Actor
    {
    public:
        Block(const Vec2& size, COLORREF color, int layer, int order = 0)
            : m_size(size), m_color(color), m_layer(layer), m_order(order) {}
        
        void beginPlay() override
        {
            m_render = constructComponent<RenderComponent>();
            m_render->attachTo(getRoot()); 
            m_render->setSize(m_size);
            m_render->setColor(m_color);
            m_render->setLayer(m_layer);
            m_render->setOrder(m_order);
        }

        private:
        RenderComponent* m_render = nullptr;
        Vec2     m_size;
        COLORREF m_color;
        int      m_layer;
        int      m_order;
    };

    class Player:public Actor
    {
        public:
        Player(int layer,int order):m_layer(layer), m_order(order){}

        void beginPlay() override
        {
            m_prender = constructComponent<RenderComponent>();
            m_panim = constructComponent<Animator>();
            m_prender->attachTo(m_pRoot);
            m_panim->setUpAttachment(m_prender);
            m_panim->add("walk",L"./asset/Character/walk",8);
            m_panim->add("standby",L"./asset/Character/standby",8);
            m_panim->add("attack",L"./asset/Character/attack",24);
            
            getRoot()->setLocalScale(Vec2{0.5f, 0.5f}); 
        }

        Animator* getAnim() {return m_panim;}

        private:
        std::wstring m_path;
        RenderComponent* m_prender = nullptr;
        Animator* m_panim = nullptr;
        int  m_layer;
        int  m_order;
    };

int main()
{
    ::initgraph(WIN_W,WIN_H);
    ::BeginBatchDraw();

    Actor* ground = gWorld.spawn<Block>(Vec2{4000.f, 120.f}, RGB(55, 55, 65), 0);
    ground->setLocalPosition(Vec2{0.f, 300.f});

    // 三层重叠：layer 越大越后画
    Actor* back  = gWorld.spawn<Block>(Vec2{300.f, 300.f}, RGB(120, 60, 60), 1);
    Actor* mid   = gWorld.spawn<Block>(Vec2{300.f, 300.f}, RGB(60, 120, 60), 2);
    Actor* front = gWorld.spawn<Block>(Vec2{300.f, 300.f}, RGB(60, 60, 120), 3);
    back->setLocalPosition (Vec2{-220.f, 100.f});
    mid->setLocalPosition  (Vec2{   0.f, 100.f});
    front->setLocalPosition(Vec2{ 220.f, 100.f});

    Player* player = gWorld.spawn<Player>(1,1);
    player->setLocalPosition(Vec2{0.f, 240.f});

    Actor* lastSpawned = nullptr;


    double last     = now();
    double fpsTimer = 0.0;
    int    frames   = 0;
    TCHAR  buf[96]{};
    
    while(true)
        {
            if(GetAsyncKeyState(VK_ESCAPE)&0x8000)  break;

            double now = mini::now();
            float rawDt = static_cast<float>(now-last);//Delta Time，时间增量
            last = now;
            float dt = (std::min)(rawDt, 0.05f); // 钳制

            gWorld.update(dt);

            Vec2 dir{0.f, 0.f};
            if (GetAsyncKeyState('A') & 0x8000) {dir.x -= 1.f;if(!player->getAnim()->isPlaying("walk")) {player->getAnim()->play("walk");}   }
            if (GetAsyncKeyState('D') & 0x8000) {dir.x += 1.f;if(!player->getAnim()->isPlaying("walk")) {player->getAnim()->play("walk");}   }
            if (GetAsyncKeyState('W') & 0x8000) {dir.y -= 1.f;if(!player->getAnim()->isPlaying("walk")) {player->getAnim()->play("walk");}   }
            if (GetAsyncKeyState('S') & 0x8000) {dir.y += 1.f;if(!player->getAnim()->isPlaying("walk")) {player->getAnim()->play("walk");}   }
                        
            if (dir.x != 0.f || dir.y != 0.f)
            {

                player->setLocalPosition(player->getWorldPosition()
                                        + dir.nomallized() * (300.f * dt));  // ★ 乘 dt
            }
            else
            {
                if(!player->getAnim()->isPlaying("standby")) {player->getAnim()->play("standby");}
            }

            if (GetAsyncKeyState('J') & 0x0001)
            {
                if(!player->getAnim()->isPlaying("attack")) 
                {
                    // printf("攻击");
                    player->getAnim()->play("attack");
                }
            }




            //渲染
            gWorld.getCamera().setPosition(player->getWorldPosition());

            gWorld.render();

            frames++;
            fpsTimer += dt;

            Sleep(1);

        }
    ::EndBatchDraw();
    ::closegraph();

    return 0;

}



