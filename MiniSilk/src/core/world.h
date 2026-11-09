#pragma once
#include <vector>
#include "object.h"
#include <unordered_set>

//对象管理器 / 注册表（Registry）：持有所有活跃对象，提供查询、计数；
//生命周期调度器：Spawn → BeginPlay → Update → EndPlay → delete 的固定流程

namespace mini
{
    class World
    {
        public:
        template<typename T,typename... Args>
        T* spawn(Args&&... args)
        {
            T* obj = new T(std::forward<Args>(args)...);
            toAdd_.push_back(obj);
            return obj;
        }
        void destroy(Object* pobj)
        {
            if(pobj)toDelete.insert(pobj);
        }

        void update(float dt)
        {
            for (Object* pobj : objects_) pobj->update(dt);
            for (Object* obj : toAdd_) { objects_.insert(obj); obj->beginPlay(); }
            toAdd_.clear();
            for(Object* pobj:toDelete)
            {
                if(objects_.erase(pobj)==0) continue;
                pobj->endPlay();
                delete pobj;
            }
            toDelete.clear();
        }

        void clear()
        {
            for(Object* pobj:objects_)
            {
                pobj->endPlay();
                delete pobj;
            }
            for(Object* pobj:toAdd_)
            {
                delete pobj;
            }
            toAdd_.clear();
            toDelete.clear();
        }

        const std::unordered_set<Object*>& getAll()
        {
            return objects_;
        }
        size_t getCount() const{return objects_.size();}
        private:
        std::unordered_set<Object*> objects_;//活跃集合
        std::vector<Object*>toAdd_;//待加入
        std::unordered_set<Object*>toDelete;//待删除

    };
    extern World gWorld;
}

