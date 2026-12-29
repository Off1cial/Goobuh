#ifndef ENGINE_LIB_H
#define ENGINE_LIB_H

#include "inputsystem/inputsystem.h"
#include "iphysicslib.h"
#include "public/enginelib.h"
#include "public/convar.h"

class IInputSystem;
class IRenderSystem;
class IPhysicsSystem;

class CEngine : public IEngineLib
{
public:
    int Init( void ) override;
    void Shutdown( void ) override;

    void Run( void ) override;
private:
    bool m_bRunning = false;

    IInputSystem* m_pInputSystem;
    IRenderSystem* m_pRenderSystem;
    IPhysicsSystem* m_pPhysicsSystem;
};

extern ConVar cv_max_fps;

#endif
