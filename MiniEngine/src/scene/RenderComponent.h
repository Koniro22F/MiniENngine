#pragma once

#include "SceneComponent.h"
#include "easyx.h"

namespace mini
{


    class Camera;
    class RenderComponent : public SceneComponent
    {
        public:
        class DrawRect
        {
            public:
            int x = 0,y = 0,w = 0,h = 0;
        };

        ~RenderComponent() override {if(m_pImage && m_ownImage){delete m_pImage;}}

        bool isVisible() const { return m_visible && (m_pImage || m_size.x > 0.f); }

        bool load(const wchar_t* path,int w,int h )
        {
            IMAGE* pImg = new IMAGE();
            if(::loadimage(m_pImage,path,w,h)!=0)
            {
                delete pImg;
                return false;
            }
            releaseImage();
            m_pImage = pImg;
            m_ownImage = true;
            return true;
        }

        void releaseImage()
        {
            if(m_pImage && m_ownImage)
            {
                delete m_pImage;
                m_pImage = nullptr;
                m_ownImage = false;
            }
        }

        void setImage(IMAGE* pImg)
        {
            if(pImg ==m_pImage){return;}
            releaseImage();
            m_pImage = pImg;
            m_ownImage = false;
        }

        bool computeRect(const Camera& cma,DrawRect& outRect) const; //计算矩形


        void render(const DrawRect& r) const;


        int getLayer() const {return m_layer;}
        int getOrder() const {return m_order;}

        void setSize(const Vec2& s)     { m_size = s; }
        void setOffset(const Vec2& o)   { m_offset = o; }
        void setColor(COLORREF c)       { m_color = c; }
        void setAlpha(unsigned char a)  { m_alpha = a; }
        void setLayer(int l)            { m_layer = l; }
        void setOrder(int o)            { m_order = o; }
        void setVisible(bool v)         { m_visible = v; }

        private:
        IMAGE* m_pImage = nullptr;
        bool m_ownImage = false;
        Vec2 m_offset{0.f,0.f};//图片放置位置相对actorComponent逻辑位置（getworldposition）的偏移
        Vec2 m_size{0.f,0.f};//调试矩形尺寸
        COLORREF m_color = RGB(200,200,200);
        unsigned char m_alpha = 255;//图片全局透明度，默认不透明
        int m_layer = 0;
        int m_order = 0;
        bool m_visible = true;
    };

    // 注意：这里不能加 const。实现里要对 vector 原地排序（std::sort 需要可变引用），
    // 声明成 const& 会得到一个"只有声明、没有定义"的重载 —— 编译能过，链接报 LNK2019。
    void renderAll(std::vector<RenderComponent*>& rCmps,const Camera& cam,int& drawn,int& culled);
}