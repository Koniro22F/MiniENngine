#include "RenderComponent.h"
#include "Camera.h"
#include "../core/Math.h"

namespace mini
{
    void renderAll( std::vector<RenderComponent*>& rCmps,const Camera& cam,int& drawn,int& culled)
    {
        std::sort(rCmps.begin(),rCmps.end(),[](RenderComponent* a,RenderComponent* b)
        {
            if (a->getLayer() != b->getLayer()) return a->getLayer() < b->getLayer();
            if (a->getOrder() != b->getOrder()) return a->getOrder() < b->getOrder();
            return reinterpret_cast<std::uintptr_t>(a) < reinterpret_cast<std::uintptr_t>(b);
        });
        drawn = culled = 0;

        RenderComponent::DrawRect r;
        for(RenderComponent* rCmp:rCmps)
        {
                if (!rCmp->isVisible())          { ++culled; continue; }
                if (!rCmp->computeRect(cam, r))  { ++culled; continue; }
                rCmp->render(r);      
                ++drawn;
        }
    }

    bool RenderComponent::computeRect(const Camera& cma,DrawRect& outRect) const //计算矩形
        {
            const Vec2 wp = getWorldPosition() + m_offset;
            const Vec2 sp = cma.worldToScreen(wp);

            const Vec2 ws = getWorldScale();
            const float bw = m_pImage?m_pImage->getwidth():m_size.x;
            const float bh = m_pImage?m_pImage->getheight():m_size.y;

            const float fw = std::fabs(bw * ws.x)*cma.zoom;
            const float fh = std::fabs(bh * ws.y)*cma.zoom;
            if(fw <= 0.5f ||fh <= 0.5f ){return false;}

            outRect.h = static_cast<int>(std::lround(fh));
            outRect.w = static_cast<int>(std::lround(fw));
            outRect.x = static_cast<int>(std::lround(sp.x - fw*0.5f));//减去渲染位置相对世界位置的偏移
            outRect.y = static_cast<int>(std::lround(sp.y - fh*0.5f));

            return !(outRect.x + outRect.w <= 0 || outRect.x >= WIN_W ||
         outRect.y + outRect.h <= 0 || outRect.y >= WIN_H);
        }
        
        void RenderComponent::render(const DrawRect& r) const
        {
                if (m_pImage)
            {
                BLENDFUNCTION bf{AC_SRC_ALPHA, 0, m_alpha, AC_SRC_ALPHA};
                AlphaBlend(GetImageHDC(), r.x, r.y, r.w, r.h,
                        GetImageHDC(m_pImage), 0, 0,
                        m_pImage->getwidth(), m_pImage->getheight(), bf);
            }
            else
            {
                setfillcolor(m_color);
                solidrectangle(r.x, r.y, r.x + r.w, r.y + r.h);
            }
        }
}


