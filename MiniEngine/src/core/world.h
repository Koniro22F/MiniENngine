#pragma once
#include <vector>
#include "object.h"
#include <unordered_set>
#include "../scene/Camera.h"//此处向下依赖

//对象管理器 / 注册表（Registry）：持有所有活跃对象，提供查询、计数；
//生命周期调度器：Spawn → BeginPlay → Update → EndPlay → delete 的固定流程

namespace mini
{
    class World
    {
        public:
        ~World() {clear();}
        
        template<typename T,typename... Args>
        T* spawn(Args&&... args)
        {
            T* obj = new T(std::forward<Args>(args)...);
            m_toAdd.push_back(obj);
            return obj;
        }
        void destroy(Object* pobj);

        void update(float dt)
        {
            for (Object* pobj : m_objects) pobj->update(dt);
            for (Object* obj : m_toAdd) { m_objects.insert(obj); obj->beginPlay(); }
            m_toAdd.clear();
            for(Object* pobj:m_toDelete)
            {
                if(m_objects.erase(pobj)==0) continue;
                pobj->endPlay();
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
            m_toAdd.clear();
            m_toDelete.clear();
        }

        const std::unordered_set<Object*>& getAll()
        {
            return m_objects;
        }
        size_t getCount() const{return m_objects.size();}
        
        Camera& GetCamera() { return m_camera; }

        void render();        

        private:
        Camera m_camera; 
        std::unordered_set<Object*> m_objects;//活跃集合
        std::vector<Object*>m_toAdd;//待加入
        std::unordered_set<Object*>m_toDelete;//待删除

    };
    extern World gWorld;
}

