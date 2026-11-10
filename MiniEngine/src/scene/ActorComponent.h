#pragma once
#include "../core/object.h"

// Object
//  ├─ Actor                    // 场景实体：有变换、有父子层级、持有组件
//  └─ ActorComponent           // 能力组件：无空间位置，只认 owner_
//       └─ SceneComponent      // 空间组件：组件 + 变换，能嵌套子组件

namespace mini
{
    class Actor;//实体节点
    class SceneComponent;//ActorComponent 的特化，额外带有变换

    class ActorComponent:public Object//挂载的能力组件
    {
        public:
        ActorComponent():m_pOwner(nullptr){}
        virtual ~ActorComponent() = default;
        void setOwner(Actor* a){m_pOwner = a;}
        Actor* getOwner() const {return m_pOwner;}
        bool isPendingKill() const { return m_pendingKill_; }
        virtual void destruct();
        void markPendingKill(){m_pendingKill_ = true;}
        protected:
        bool m_pendingKill_ = false;//标志位查重防止重复入队
        Actor* m_pOwner;
    };
}