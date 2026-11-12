#pragma once

#include "../core/object.h"
#include "SceneComponent.h"
#include <unordered_set>
#include <vector>
namespace mini
{
        class Actor:public Object
    {
        private:
        Actor(const Actor&) = delete;
        Actor& operator=(const Actor&) = delete;
        public:
        Actor():m_pRoot(nullptr),m_pParent(nullptr)
        {
            m_pRoot = new SceneComponent;
            m_pRoot->setOwner(this);
            m_components.insert(m_pRoot);
        }

        ~Actor() override
        {
            if (m_pParent) { m_pParent->m_children.erase(this); m_pParent = nullptr; }
            for(Actor* pAct:m_children)
            {
                if(pAct)
                {
                    pAct->m_pParent = nullptr;
                }
            }
            m_children.clear();
            for(ActorComponent* pcmp:m_pendingRemove)
            {
                if(m_components.erase(pcmp)){delete pcmp;}
            }
            m_pendingRemove.clear();
            for(ActorComponent* c:m_components)delete c;
        }

        void collectDescendants(std::vector<Object*>& obj) const override
        {
            for(Actor* pchd:m_children)
            {
                if(pchd)
                {
                    obj.push_back(pchd);
                    pchd->collectDescendants(obj);
                }
            }
        }

        template<typename T,typename... Args>
        T* constructComponent(Args&&... args)
        {
            T* c = new T(std::forward<Args>(args)...);
            c->setOwner(this);
            m_components.insert(c);
            return c;
        }

        template<typename T>
        std::vector<T*> getComponentsByClass()const
        {
            std::vector<T*> out;
            out.reserve(m_components.size());
            for(ActorComponent* c:m_components)
            {
                if(T* t = dynamic_cast<T*>(c))
                {
                    out.push_back(t);
                }
            }
            return out;
        }

// template<typename T>
// std::vector<T*> GetComponentsByClass() const
// {
//     std::vector<T*> out;
//     out.reserve(components_.size());
//     for (ActorComponent* c : components_)
//     {
//         if (c->IsPendingKill()) continue;      // 已排队待删的不要再画一帧
//         if (T* t = dynamic_cast<T*>(c)) out.push_back(t);
//     }
//     return out;                                // 返回 vector：容器顺序未定义，调用方自己排
// }

        void destructComponent(ActorComponent* c)
        {
            if (!c || c->isPendingKill()) return;
            c->markPendingKill();                 
            m_pendingRemove.push_back(c);          
        }

        void flushPendingComponents()
        {
            for(ActorComponent* pcmp:m_pendingRemove)
            {
                if(m_components.erase(pcmp)){delete pcmp;}
            }
            m_pendingRemove.clear();
        }

        void registerComponent(ActorComponent* c)   { if (c) m_components.insert(c); }
        void unregisterComponent(ActorComponent* c) { if (c) m_components.erase(c); }
        Actor* getOwner() const {return const_cast<Actor*>(this);}
        SceneComponent* getRoot() const {return m_pRoot;}

        Vec2 getWorldPosition() const {return m_pRoot->getWorldPosition();}
        float getWorldRotation() const {return m_pRoot->getWorldRotation();}
        Vec2 getWorldScale() const {return m_pRoot->getWorldScale();}

        void setLocalPosition(const Vec2& pos){ m_pRoot->setLocalPosition(pos);}
        void setLocalRotation(float deg){ m_pRoot->setLocalRotation(deg);}
        void setLocalScale(const Vec2& sca){ m_pRoot->setLocalScale(sca);}

        void addLocalPosition(Vec2 d){m_pRoot->setLocalPosition(m_pRoot->getLocalPosition()+d);}
        void addLocalRotation(float deg){m_pRoot->setLocalRotation(m_pRoot->getLocalRotation()+deg);}
        void addLocalScale(Vec2 d){m_pRoot->setLocalScale(m_pRoot->getLocalScale()+d);}

        /**实体挂载
         * 避免坐标系计算的“蝴蝶效应”:隔离了实体内部结构的复杂性，让坐标计算变成树形递归。
         */
        void attachTo(Actor* pAct,bool keepRelative = true)
        {  
            if (!pAct || pAct == this) return;
            if(m_pParent)
            {
                m_pParent->m_children.erase(this);
            }
            m_pRoot->attachTo(pAct->m_pRoot,keepRelative);
            pAct->m_children.insert(this);
            m_pParent = pAct;
        }

        void update(float dt) override
        {
            for(ActorComponent* pcmp:m_components)
            {
                pcmp->update(dt);
            }
            flushPendingComponents();
        }

        

        const std::unordered_set<ActorComponent*>& getComponents() const { return m_components; }
        protected:
        SceneComponent* m_pRoot;
        std::unordered_set<ActorComponent*> m_components;
        // 延迟销毁保住的是对象的生命周期，保不住容器的遍历状态。
        std::vector<ActorComponent*>        m_pendingRemove;   // 待摘除队列（帧末清空）:仅容器尾添加数据，从头到尾依次遍历，vector效率最高
        Actor* m_pParent;
        std::unordered_set<Actor*> m_children;
        
    };
}
