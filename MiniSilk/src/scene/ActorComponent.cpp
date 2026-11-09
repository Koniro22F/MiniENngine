#include "ActorComponent.h"
#include "Actor.h"

namespace mini
{
        void ActorComponent::destruct()
    {
        if(m_pOwner){m_pOwner->destructComponent(this);}
    }
}
