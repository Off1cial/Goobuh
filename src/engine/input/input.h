#ifndef ENG_INPUT_H
#define ENG_INPUT_H

#include "shared/defs.h"
#include "shared/interface.h"
#include "public/inputsystem/input.h"
#include "public/inputsystem/inputsystem.h"

class CInputSystem : public IInputSystem
{
public:
    void AttachWindow( Window* win ) override;

    void ActivateMouse( void ) override;
    void DeactivateMouse( void ) override;

    void GetMousePosition( float *x, float *y ) override;
    void SetMousePosition( int x, int y ) override;

    void CentreMousePosition( void ) override;

    void Poll( void ) override;

    InputEvent_t& LatestEvent( void ) override;

private:
    Window* m_pWindow = NULL;
    bool m_bMouseActivated = false;

    InputEvent_t m_latestEvent;
};


#endif
