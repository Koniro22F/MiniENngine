#include "world.h"

namespace mini
{
    World gWorld;

    void World::destroy(Object* pobj)
    {
        if(!pobj){return;}
        std::vector<Object*> dsc;
        pobj->collectDescendants(dsc);
        for(Object* pobjzi:dsc)
        {
            toDelete.insert(pobjzi);
        }
        toDelete.insert(pobj);

    }
}
