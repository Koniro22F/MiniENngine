#include "world.h"
#include "easyx.h"
#include <cstdio>
#include <vector>
#include "../scene/RenderComponent.h"
#include "../scene/Actor.h"

namespace mini
{
    World gWorld;

    void World::destroy(Object* pObj)
    {
        if(!pObj){return;}
        std::vector<Object*> dsc;
        pObj->collectDescendants(dsc);
        for(Object* pobjzi:dsc)
        {
            m_toDelete.insert(pobjzi);
        }
        m_toDelete.insert(pObj);
    }

    void World::registerRenderer(RenderComponent* rc)
    {
        if (rc) { m_renderComponents.push_back(rc); }
    }

    void World::unregisterRenderer(RenderComponent* rc)
    {
        auto it = std::find(m_renderComponents.begin(), m_renderComponents.end(), rc);
        if (it != m_renderComponents.end()) { m_renderComponents.erase(it); }
    }

    void World::render()
    {
        static int drawn = 0, culled = 0, acc = 0;

        ::cleardevice();

        renderAll(m_renderComponents, m_camera, drawn, culled);

        if (m_overlay) { m_overlay(); }          // HUD / 调试层

        if (++acc % 60 == 0)   // 每 60 帧打一次统计
        {
            std::printf("[render] drawn=%d culled=%d actors=%zu total=%zu cam=(%.1f,%.1f)\n",
                        drawn, culled, m_actors.size(), gWorld.getCount(),
                        m_camera.m_position.x, m_camera.m_position.y);
            std::fflush(stdout);
        }

        ::FlushBatchDraw();
    }    

    void World::update(float dt)
    {
            for (Object* pobj : m_objects)
            {
                if (m_toDelete.find(pobj) != m_toDelete.end()) { continue; }
                pobj->update(dt);
            }

            //结算新增 ,通过adding缓存避免在新增beginplay中新增导致迭代器失效
            if(!m_toAdd.empty())
            {
                std::vector<Object*> adding;
                std::vector<Actor*> addingActors;
                adding.swap(m_toAdd);
                addingActors.swap(m_toAddActors);

                for (Object* pobj : adding)      m_objects.insert(pobj);
                for (Actor*  pact : addingActors) m_actors.push_back(pact);
                for (Object* pobj : adding)      pobj->beginPlay();
            }

            //结算删除
            if(!m_toDelete.empty())
            {
                for(Object* pobj:m_toDelete)
                {
                    if(m_objects.erase(pobj) == 0)
                    {
                        auto it = std::find(m_toAdd.begin(),m_toAdd.end(),pobj);
                        if(it != m_toAdd.end())
                        {
                            m_toAdd.erase(it);
                            if(Actor* pact = dynamic_cast<Actor*>(pobj))
                            {
                                m_toAddActors.erase(std::remove(m_toAddActors.begin(),m_toAddActors.end(),pact),m_toAddActors.end());
                            }
                            delete pobj;
                        }
                        continue;
                    }
                    pobj->endPlay();
                    if (Actor* pact = dynamic_cast<Actor*>(pobj))
                    {
                        m_actors.erase(std::remove(m_actors.begin(),m_actors.end(),pact),m_actors.end());
                    }
                    delete pobj;
                }
            }
            
            m_toDelete.clear();
    }


}

