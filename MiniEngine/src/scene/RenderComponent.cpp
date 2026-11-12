#include "RenderComponent.h"
#include "Camera.h"

void mini::renderAll(const std::vector<RenderComponent*>& rCmps,const Camera& cam,int& drawn,int& culled)
{
    std::vector<RenderComponent*> sorted = rCmps;
    std::sort(sorted.begin(),sorted.end(),[](RenderComponent* a,RenderComponent* b)
    {
        if (a->getLayer() != b->getLayer()) return a->getLayer() < b->getLayer();
        return a->getOrder() < b->getOrder(); 
    });
    drawn = culled = 0;
    for(RenderComponent* rCmp:sorted)
    {
        if(rCmp->isVisible())
        {
            int w, h; Vec2 c;
            if(rCmp->computerRect(cam.m_position,cam.zoom,w,h,c))
            {
                rCmp->render(cam.m_position,cam.zoom);
                drawn++;
            }
            else
            {
                culled++;
            }
        }
        
    }
}