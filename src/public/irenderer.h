#ifndef PUBLIC_RENDERER_INTERFACE_H
#define PUBLIC_RENDERER_INTERFACE_H

class model_t;
class Vector;

#define RENDERER_INTERFACE_VERSION "IRendererVersion0"

class IRenderSystem
{
public:
    virtual int Init( 
        const char *pTitle, 
        int winWidth, 
        int winHeight ) = 0;

    virtual void Shutdown( void ) = 0;

    virtual void StartFrame( void ) = 0;
    virtual void EndFrame( void ) = 0;

    virtual void* GetWindow( void ) const = 0;

    // Drawing primitives
    virtual void DrawModel( model_t *mdl, Vector& origin ) = 0;
};

#endif
