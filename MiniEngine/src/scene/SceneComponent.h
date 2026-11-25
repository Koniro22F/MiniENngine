#pragma once
#include "../core/Math.h"
#include "ActorComponent.h"
#include <unordered_set>

namespace mini
{
    class SceneComponent:public ActorComponent//空间坐标组件
    {
        public:

        ~SceneComponent() {if(m_pParent){m_pParent->m_children.erase(this);m_pParent = nullptr;}}

        void setLocalPosition(const Vec2& p){m_localPos = p;}
        void setLocalRotation(float deg){m_localRot = deg;}
        void setLocalScale(const Vec2& s){m_localScale = s;}
        

        const Vec2& getLocalPosition()  const {return m_localPos;}
        float getLocalRotation()        const {return m_localRot;}
        const Vec2& getLocalScale()     const {return m_localScale;}


        //世界坐标(绝对坐标：根据actor世界位置+相对坐标计算得来)
        Vec2 getWorldPosition()const
        {
            if(!m_pParent)
            {
                return m_localPos;
            }
            const Vec2 ps = m_pParent->getWorldScale();
            return m_pParent->getWorldPosition()+Vec2::rotate(m_pParent->getWorldRotation(),{(ps.x)*(m_localPos.x),(ps.y)*(m_localPos.y)});
        }

        float getWorldRotation() const
        {
            if (!m_pParent) return m_localRot;
            return m_pParent->getWorldRotation() + m_localRot; 
        }

        Vec2 getWorldScale() const
        {
            if (!m_pParent) return m_localScale;
            const Vec2 ps = m_pParent->getWorldScale();
            return {ps.x * m_localScale.x,ps.y * m_localScale.y}; 
        }

        /** 转移组件
         * keepRelative:是否沿用相对坐标
         * true:保留相对坐标；false：根据当前与newcmp的绝对坐标计算新相对坐标
         */
        void attachTo(SceneComponent* pcmp,bool keepRelative = true)
        {
            if(pcmp == m_pParent){return;}
            if(m_pParent){m_pParent->m_children.erase(this);}
            if(!keepRelative && pcmp)
            {
                const Vec2  oldPos  = getWorldPosition();
                const float oldRot  = getWorldRotation();
                const Vec2  oldSca  = getWorldScale();
                m_pParent = nullptr;
                Vec2 offset = oldPos - pcmp->getWorldPosition();//逆向量
                offset = Vec2::rotate(-(pcmp->getWorldRotation()),offset);//逆旋转
                m_localPos = { offset.x / pcmp->getWorldScale().x, offset.y / pcmp->getWorldScale().y };//逆缩放

                m_localRot = oldRot - pcmp->getWorldRotation();

                m_localScale = {  oldSca.x / pcmp->getWorldScale().x,oldSca.y / pcmp->getWorldScale().y };

            }
                m_pParent = pcmp;
                if(m_pParent) {m_pParent->m_children.insert(this);}
        }

        void detatch(){if(m_pParent){m_pParent->m_children.erase(this);m_pParent = nullptr;}}
        
        const std::unordered_set<SceneComponent*> getChildren() const {return m_children;}

        protected://逻辑组件不需要挂载
        SceneComponent* m_pParent = nullptr;
        std::unordered_set<SceneComponent*> m_children;

        Vec2    m_localPos{0.f,0.f};
        float   m_localRot = 0.f;//输入角度自动转化成弧度
        Vec2    m_localScale{1,1};//x，y轴放大系数
    };
   
}