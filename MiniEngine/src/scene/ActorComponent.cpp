#include "ActorComponent.h"
#include "Actor.h"

namespace mini
{
        void ActorComponent::destruct()
    {
        if(m_powner){m_powner->destructComponent(this);}
    }
}
