#ifndef ENG_RENDERER_H
#define ENG_RENDERER_H

#include "public/irenderer.h"
#include "vk/vk_context.h"

class Window;

class CRendererSystem : public IRenderSystem
{
public:
    
    //~CRendererSystem() { Shutdown(); }


    int Init( const char *pTitle, int minWidth, int winHeight ) override;
    void Shutdown( void ) override;

    void StartFrame( void ) override;
    void EndFrame( void ) override;

    void* GetWindow( void ) const override;


    void DrawModel( model_t* mdl, Vector& origin ) override;
private:
    VulkanContext *m_pVk;
};

#endif
