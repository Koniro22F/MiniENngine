#pragma once
#include <vector>
#include <functional>
#include "object.h"
#include <unordered_set>
#include <type_traits>
#include <algorithm>
#include "../scene/Camera.h"//此处向下依赖
#include "../scene/Actor.h"//此处向下依赖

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
                if constexpr(std::is_base_of_v<Actor,T>)
                {
                    m_toAddActors.push_back(pobj);
                }
                return pobj;
        }
        
        void destroy(Object* pobj);

        void update(float dt);

        // 渲染组件自注册：构造时登记、析构时注销。
        // 这样 render() 不用每帧遍历所有 Actor 的所有组件再 dynamic_cast。
        void registerRenderer(RenderComponent* rc);
        void unregisterRenderer(RenderComponent* rc);

        

        void clear()
        {
            for(Object* pobj:m_objects)
            {
                pobj->endPlay();
                delete pobj;
            }
            for(Object* pobj:m_toAdd)
            {
                delete pobj;
            }
            m_objects.clear();
            m_toAdd.clear();
            m_toAddActors.clear();
            m_toDelete.clear();
            m_actors.clear();
            m_renderComponents.clear();
        }

        const std::unordered_set<Object*>& getAll(){return m_objects;}
        const std::vector<Actor*>& getActors() const { return m_actors; }
        size_t getCount() const{return m_objects.size();}
        
        Camera&  getCamera() { return m_camera; }

        void render();

        // 覆盖层回调：在 cleardevice 之后、FlushBatchDraw 之前执行。
        // 用来画 HUD / 调试信息 —— 否则你在 render() 之后 outtextxy，下一帧就被擦了。
        void setOverlay(std::function<void()> fn) { m_overlay = std::move(fn); }

        private:
        Camera m_camera;
        std::function<void()> m_overlay; 

        std::unordered_set<Object*> m_objects;//活跃集合
        std::vector<Object*>m_toAdd;//待加入
        std::unordered_set<Object*>m_toDelete;//待删除

        std::vector<Actor*> m_actors;
        std::vector<Actor*> m_toAddActors;
        std::vector<RenderComponent*> m_renderComponents;
    };
    extern World gWorld;
}

