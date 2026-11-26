#pragma once

#include "SceneComponent.h"
#include "easyx.h"

namespace mini
{
    class Camera;

    class RenderComponent : public SceneComponent
    {
    public:
        class DrawRect { public: int x = 0, y = 0, w = 0, h = 0; };

        RenderComponent();                              // 构造时向 World 自注册（见 .cpp）
        ~RenderComponent() override;                    // 析构时自注销

        bool isVisible() const { return m_visible && (m_pImage || m_size.x > 0.f); }

        bool load(const wchar_t* path, int w, int h)
        {
            IMAGE* pImg = new IMAGE();
            if (::loadimage(pImg, path, w, h) != 0) { delete pImg; return false; }
            releaseImage();
            m_pImage   = pImg;
            m_ownImage = true;
            return true;
        }

        void releaseImage()
        {
            if (m_pImage && m_ownImage) { delete m_pImage; }
            m_pImage   = nullptr;
            m_ownImage = false;
        }

        void setImage(IMAGE* pImg)
        {
            if (pImg == m_pImage) { return; }
            releaseImage();
            m_pImage   = pImg;
            m_ownImage = false;
        }

        void setFlipX(bool flip) { m_flipX = flip; }
        bool getFlipX() const { return m_flipX; }

        bool computeRect(const Camera& cma, DrawRect& outRect) const;
        void render(const DrawRect& r) const;

        int getLayer() const { return m_layer; }
        int getOrder() const { return m_order; }
        int getRegId() const { return m_regId; }

        void setSize(const Vec2& s)    { m_size = s; }
        void setOffset(const Vec2& o)  { m_offset = o; }
        void setColor(COLORREF c)      { m_color = c; }
        void setAlpha(unsigned char a) { m_alpha = a; }
        void setLayer(int l)           { m_layer = l; }
        void setOrder(int o)           { m_order = o; }
        void setVisible(bool v)        { m_visible = v; }

    private:
        static int s_nextRegId;

        IMAGE* m_pImage   = nullptr;
        bool   m_ownImage = false;
        bool   m_flipX    = false;

        Vec2       m_offset{0.f, 0.f};
        Vec2       m_size{0.f, 0.f};
        COLORREF   m_color = RGB(200, 200, 200);
        unsigned char m_alpha = 255;
        int  m_layer  = 0;
        int  m_order  = 0;
        int  m_regId  = 0;
        bool m_visible = true;
    };

    void renderAll(std::vector<RenderComponent*>& rCmps, const Camera& cam, int& drawn, int& culled);
}