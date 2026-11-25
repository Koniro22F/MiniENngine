#include "RenderComponent.h"
#include "Camera.h"
#include "../core/Math.h"
#include "../core/ResourceManager.h"
#include "../core/world.h"
#include <algorithm>
#include <cstdint>

namespace mini
{
    int RenderComponent::s_nextRegId = 0;

    RenderComponent::RenderComponent()
        : m_regId(++s_nextRegId)
    {
        // 自注册：World 每帧不再需要遍历所有 Actor 的所有组件做 dynamic_cast
        gWorld.registerRenderer(this);
    }

    RenderComponent::~RenderComponent()
    {
        gWorld.unregisterRenderer(this);
        if (m_pImage && m_ownImage) { delete m_pImage; }
    }

    void renderAll(std::vector<RenderComponent*>& rCmps, const Camera& cam, int& drawn, int& culled)
    {
        // 三键全序：layer -> order -> 注册序号。
        // 原来第三键用指针地址，删了重建后顺序会变，表现为"同层物体谁在上面看运气"。
        std::sort(rCmps.begin(), rCmps.end(),
                  [](const RenderComponent* a, const RenderComponent* b)
                  {
                      if (a->getLayer() != b->getLayer()) { return a->getLayer() < b->getLayer(); }
                      if (a->getOrder() != b->getOrder()) { return a->getOrder() < b->getOrder(); }
                      return a->getRegId() < b->getRegId();
                  });

        drawn = culled = 0;

        RenderComponent::DrawRect r;
        for (RenderComponent* rCmp : rCmps)
        {
            if (!rCmp->isVisible()) { ++culled; continue; }      // ← setVisible 现在真的生效
            if (!rCmp->computeRect(cam, r)) { ++culled; continue; }
            rCmp->render(r);
            ++drawn;
        }
    }

    bool RenderComponent::computeRect(const Camera& cma, DrawRect& outRect) const
    {
        const Vec2 wp = getWorldPosition() + m_offset;
        const Vec2 sp = cma.worldToScreen(wp);

        const Vec2  ws = getWorldScale();
        const float bw = m_pImage ? static_cast<float>(m_pImage->getwidth())  : m_size.x;
        const float bh = m_pImage ? static_cast<float>(m_pImage->getheight()) : m_size.y;

        // 用 fabs 取尺寸：缩放为负时不再把宽度算成负数
        const float fw = std::fabs(bw * ws.x) * cma.zoom;
        const float fh = std::fabs(bh * ws.y) * cma.zoom;
        if (fw <= 0.5f || fh <= 0.5f) { return false; }

        outRect.w = static_cast<int>(std::lround(fw));
        outRect.h = static_cast<int>(std::lround(fh));
        outRect.x = static_cast<int>(std::lround(sp.x - fw * 0.5f));   // 锚点在图心
        outRect.y = static_cast<int>(std::lround(sp.y - fh * 0.5f));

        return !(outRect.x + outRect.w <= 0 || outRect.x >= WIN_W ||
                 outRect.y + outRect.h <= 0 || outRect.y >= WIN_H);
    }

    void RenderComponent::render(const DrawRect& r) const
    {
        IMAGE* img = m_flipX ? ResourceManager::get().getMirrored(m_pImage) : m_pImage;
        if (img)
        {
            BLENDFUNCTION bf{AC_SRC_OVER, 0, m_alpha, AC_SRC_ALPHA};
            AlphaBlend(GetImageHDC(), r.x, r.y, r.w, r.h,
                       GetImageHDC(img), 0, 0,
                       img->getwidth(), img->getheight(), bf);
        }
        else
        {
            setfillcolor(m_color);
            solidrectangle(r.x, r.y, r.x + r.w, r.y + r.h);
        }
    }
}