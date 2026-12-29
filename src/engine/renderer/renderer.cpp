#include "renderer/renderer.h"
#include "irenderer.h"
#include "shared/interface.h"

EXPOSE_SINGLETON_INTERFACE(CRendererSystem, IRenderSystem, RENDERER_INTERFACE_VERSION);

int CRendererSystem::Init( const char *pTitle, int winWidth, int winHeight )
{
    Assert( 640 <= winWidth && winWidth <= 15360 );
    Assert( 480 <= winHeight && winHeight <= 8640 );
    m_pVk = new VulkanContext( pTitle, winWidth, winHeight );

    if (!m_pVk)
        return 0;
    
    return 1;
}

void CRendererSystem::Shutdown()
{
    delete m_pVk;
}


void* CRendererSystem::GetWindow() const
{
    return m_pVk->window();
}

void CRendererSystem::StartFrame()
{
    m_pVk->StartFrame();
} 
void CRendererSystem::EndFrame()
{
    m_pVk->EndFrame();
}

void CRendererSystem::DrawModel(model_t *mdl, Vector &origin) {}
