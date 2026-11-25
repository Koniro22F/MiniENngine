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
                    if (pAct->m_pRoot) pAct->m_pRoot->detatch(); 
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

        // 组件的 beginPlay：Actor 已经被 World 收进活跃集合时，再创建的组件立即 beginPlay，
        // 避免出现"组件永远收不到 beginPlay"这种半成品 API。
        void beginPlay() override
        {
            if (m_beganPlay) { return; }   // 幂等：重复调用不会重复创建组件
            m_beganPlay = true;
            for (ActorComponent* c : m_components) { c->beginPlay(); }
        }

        template<typename T,typename... Args>
        T* constructComponent(Args&&... args)
        {
            T* c = new T(std::forward<Args>(args)...);
            c->setOwner(this);
            m_components.insert(c);
            if (m_beganPlay) { c->beginPlay(); }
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
        const Vec2& getLocalPosition() const { return m_pRoot->getLocalPosition(); }
        float getLocalRotation() const { return m_pRoot->getLocalRotation(); }
        const Vec2& getLocalScale() const { return m_pRoot->getLocalScale(); }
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
            // 用复用的快照缓冲遍历：组件在自己 update 里再 constructComponent 时，
            // 会往 m_components（unordered_set）里插入并可能 rehash —— 直接遍历会崩。
            m_updateScratch.assign(m_components.begin(), m_components.end());
            for(ActorComponent* pcmp:m_updateScratch)
            {
                if (pcmp->isPendingKill()) { continue; }   // 待删组件本帧不该再跑逻辑
                pcmp->update(dt);
            }
            m_updateScratch.clear();
            flushPendingComponents();
        }

        

        const std::unordered_set<ActorComponent*>& getComponents() const { return m_components; }
        protected:
        SceneComponent* m_pRoot;
        std::unordered_set<ActorComponent*> m_components;
        bool m_beganPlay = false;
        // 延迟销毁保住的是对象的生命周期，保不住容器的遍历状态。
        std::vector<ActorComponent*>        m_pendingRemove;   // 待摘除队列（帧末清空）:仅容器尾添加数据，从头到尾依次遍历，vector效率最高
        std::vector<ActorComponent*>        m_updateScratch;   // 遍历快照缓冲（复用，避免每帧分配）
        Actor* m_pParent;
        std::unordered_set<Actor*> m_children;
        
    };
}
