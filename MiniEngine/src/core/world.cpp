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
        ::cleardevice();

        std::vector<RenderComponent*> renderVector;
        for(Object* pObj:m_objects)
        {
            if(Actor* pact = dynamic_cast<Actor*>(pObj))
            {
                for(RenderComponent* rCmp:pact->getComponentsByClass<RenderComponent>())
                {
                    renderVector.push_back(rCmp);
                }
            }
            
        }
        int drawn,culled = 0;
        renderAll(renderVector,m_camera,drawn,culled);

        //调试
        static int acc = 0;
        if (++acc % 30 == 0)
        printf("[render] drawn=%d culled=%d\n", drawn, culled);

        ::FlushBatchDraw();

    }    
}

