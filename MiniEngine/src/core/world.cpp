#include "world.h"
#include "easyx.h"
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

    void World::render()
    {
        static int drawn = 0,culled = 0,acc = 0;

        ::cleardevice();

        m_renderComponents.clear(); 

        for(Actor* pAct:m_actors)
        {
            for(ActorComponent* pC:pAct->getComponents())
            {
                if(auto* rC = dynamic_cast<RenderComponent*>(pC)){m_renderComponents.push_back(rC);}
            }
        }

        drawn = 0;
        culled = 0;
        
        renderAll(m_renderComponents, m_camera, drawn, culled); 

        if(++acc % 30 == 0)//每30帧显示一次
        {
            std::printf("[render] drawn=%d culled=%d actors=%zu\n", drawn, culled, m_actors.size());
        }

        ::FlushBatchDraw();
    }    

    void World::update(float dt)
    {
            for (Object* pobj : m_objects) pobj->update(dt);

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

