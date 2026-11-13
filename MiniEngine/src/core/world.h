#pragma once
#include <vector>
#include "object.h"
#include <unordered_set>
#include "../scene/Camera.h"//此处向下依赖

//对象管理器 / 注册表（Registry）：持有所有活跃对象，提供查询、计数；
//生命周期调度器：Spawn → BeginPlay → Update → EndPlay → delete 的固定流程

namespace mini
{
    class Actor;
    class RenderComponent;

    class World
    {
        public:
        ~World() {clear();}
        
        template<typename T,typename... Args>
        T* spawn(Args&&... args)
        {
            T* pobj = new T(std::forward<Args>(args)...);
            m_toAdd.push_back(pobj);
            if constexpr(std::is_base_of<Actor,T>){m_toAddActors.push_back(pobj)}
            return pobj;
        }
        void destroy(Object* pobj);

        void update(float dt)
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
            for(Object* pobj:m_toDelete)
            {
                if(m_objects.erase(pobj) == 0) continue;
                pobj->endPlay();
                if (Actor* pact = dynamic_cast<Actor*>(pobj))
                {
                    m_actors.erase(std::remove(m_actors.begin(),m_actors.end(),pact),m_actors.end());
                }
                delete pobj;
            }
            m_toDelete.clear();
        }

        

        void clear()
        {
            for(Object* pobj:m_objects)
            {
                pobj->endPlay();
                delete pobj;
            }
            m_objects.clear();
            for(Object* pobj:m_toAdd)
            {
                delete pobj;
            }
            m_objects.clear();
            m_toAdd.clear();
            m_toAddActors.clear();
            m_toDelete.clear();
            m_actors.clear();
        }

        const std::unordered_set<Object*>& getAll(){return m_objects;}
        const std::vector<Actor*>& getActors() const { return m_actors; }
        size_t getCount() const{return m_objects.size();}
        
        Camera& GetCamera() { return m_camera; }

        void render();        

        private:
        Camera m_camera; 

        std::unordered_set<Object*> m_objects;//活跃集合
        std::vector<Object*>m_toAdd;//待加入
        std::unordered_set<Object*>m_toDelete;//待删除

        std::vector<Actor*> m_actors;
        std::vector<Actor*> m_toAddActors;
        std::vector<RenderComponent*> m_renderComponents;
    };
    extern World gWorld;
}

