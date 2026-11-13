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

        for(Actor* pAct:m_actors)
        {
            for(ActorComponent* pC:pAct->getComponents())
            {
                if(auto* rC = dynamic_cast<RenderComponent*>(pC)){m_renderComponents.push_back(rC);}
            }
        }

        if(++acc % 30 == 0)//每30帧显示一次
        {
            std::printf("[render] drawn=%d culled=%d actors=%zu\n", drawn, culled, m_actors.size());
        }

        ::FlushBatchDraw();
    }    
}

