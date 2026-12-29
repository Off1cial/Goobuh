#ifndef PUBLIC_INPUT_INTERFACE_H
#define PUBLIC_INPUT_INTERFACE_H


class InputEvent_t;
class Window;

#define INPUTSYSTEM_INTERFACE_NAME "IInputSystemVersion0"
class IInputSystem 
{
public:
    virtual void AttachWindow( Window* win ) = 0;

    virtual void ActivateMouse( void ) = 0;
    virtual void DeactivateMouse( void ) = 0;

    virtual void GetMousePosition( float *x, float *y ) = 0; 
    virtual void SetMousePosition( int x, int y ) = 0;

    virtual void CentreMousePosition( void ) = 0;

    virtual void Poll( void ) = 0;

    virtual InputEvent_t& LatestEvent( void ) = 0;
};

#endif
