#include "SceneComponent.h"
#include "easyx.h"

namespace mini
{
    class RenderComponent : public SceneComponent
    {
        public:
        ~RenderComponent() override {if(m_pImage && m_ownImage){delete m_pImage;}}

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

        private:
        IMAGE* m_pImage = nullptr;
        bool m_ownImage = false;
        Vec2 m_offSet{0.f,0.f};
        Vec2 m_size{0.f,0.f};
        COLORREF m_color = RGB(200,200,200);
        unsigned char m_alpha = 255;
        int m_layer = 0;
        int m_order = 0;
        bool m_visible = ture;
    };
}