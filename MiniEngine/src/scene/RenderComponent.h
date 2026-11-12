#include "SceneComponent.h"
#include "easyx.h"

namespace mini
{
    class Camera;
    class RenderComponent : public SceneComponent
    {
        public:
        ~RenderComponent() override {if(m_pImage && m_ownImage){delete m_pImage;}}

        bool isVisible() const { return m_visible && (m_pImage || m_size.x > 0.f); }

        bool load(const wchar_t* path,int w,int h )
        {
            m_pImage = new IMAGE();
            if(::loadimage(m_pImage,path,w,h)!=0)
            {
                delete m_pImage;
                m_pImage = nullptr;
                return false;
            }
            m_ownImage = true;
            return true;
        }

        void setImage(IMAGE* pImg)
        {
            if(m_pImage && m_ownImage){delete m_pImage;}
            m_pImage = pImg;
            m_ownImage = false;
        }

        static Vec2 WorldToScreen(const Vec2& world, const Vec2& camPos, float zoom)
            {
                return (world - camPos) * zoom + Vec2{WIN_W * 0.5f, WIN_H * 0.5f};
            }

        //通过引用直接返回宽高中心三个数据
        bool computerRect(const Vec2& camPos,float zoom,int& outW,int& outH,Vec2& outCenter) const //视锥剔除
        {
            const Vec2 wp = getWorldPosition() + m_offset;
            const Vec2 sc = getWorldScale();
            outCenter = WorldToScreen(wp,camPos,zoom);
            outW = (m_pImage?m_pImage->getwidth():m_size.x)*sc.x*zoom;
            outH = (m_pImage?m_pImage->getheight():m_size.y)*sc.y*zoom;
            if(outW <= 0 ||outH <= 0)return false;//避免缩放系数为负导致图片宽高为负报错
            return !(outCenter.x + outW * 0.5f < 0 || outCenter.x - outW * 0.5f > WIN_W ||
                 outCenter.y + outH * 0.5f < 0 || outCenter.y - outH * 0.5f > WIN_H);
        }

        void render(const Vec2& camPos,float zoom) const
        {
            // if(!isVisible) return;
            int w =0,h = 0;Vec2 c;
            if(!computerRect(camPos,zoom,w,h,c)){return;}//若不在视锥内则不绘制
            const int dx = (c.x-(w*0.5f));
            const int dy = (c.x-(h*0.5f));
            if(m_pImage)
            {
                BLENDFUNCTION bf {AC_SRC_ALPHA,0,m_alpha,AC_SRC_ALPHA};
                AlphaBlend(GetImageHDC(),dx,dy,w,h,GetImageHDC(m_pImage),0,0,m_pImage->getwidth(),m_pImage->getheight(),bf);
            }
            else
            {
                setfillcolor(m_color);
                solidrectangle(dx,dy,dx+w,dy+h);
            }
        }

        int getLayer() const {return m_layer;}
        int getOrder() const {return m_order;}

        private:
        IMAGE* m_pImage = nullptr;
        bool m_ownImage = false;
        Vec2 m_offset{0.f,0.f};//图片放置位置相对actorComponent逻辑位置（getworldposition）的偏移
        Vec2 m_size{0.f,0.f};
        COLORREF m_color = RGB(200,200,200);
        unsigned char m_alpha = 255;//图片全局透明度，默认不透明
        int m_layer = 0;
        int m_order = 0;
        bool m_visible = true;
    };

    void renderAll(const std::vector<RenderComponent*>& rCmps,const Camera& cam,int& drawn,int& culled);
}