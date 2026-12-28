#ifndef ENG_RENDERER_H
#define ENG_RENDERER_H

#include "public/irenderer.h"
#include "vk/vk_context.h"

class CRendererSystem : public IRenderSystem
{
public:
    int Init( const char *pTitle, int minWidth, int winHeight ) override;
    void Shutdown( void ) override;

    void StartFrame( void ) = 0;
    void EndFrame( void ) = 0;

    void DrawModel( model_t* mdl, Vector& origin ) override;
private:
    VulkanContext *m_pVk;
};

#endif