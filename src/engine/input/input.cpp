#include <SDL3/SDL.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_video.h>

#include "shared/interface.h"
#include "public/inputsystem/inputsystem.h"
#include "public/inputsystem/input.h"


#include "input/input.h"
#include "core/dbg.h"

#include "keys.h"


EXPOSE_INTERFACE( CInputSystem, IInputSystem, INPUTSYSTEM_INTERFACE_NAME );


struct WindowData
{
    int width = 0, height = 0;
};

WindowData s_sWindowData{};

void CInputSystem::AttachWindow( Window* win )
{
    m_pWindow = win;
    Msg("CInputSystem::AttachWindow()\n");
}

void CInputSystem::ActivateMouse()
{
    if (m_bMouseActivated || !m_pWindow)
        return;
    
    SDL_Window* sdl = reinterpret_cast<SDL_Window*>(m_pWindow);
    SDL_SetWindowRelativeMouseMode( sdl, true );
    m_bMouseActivated = true;
}

void CInputSystem::DeactivateMouse()
{
    if (!m_bMouseActivated || !m_pWindow)
        return;

    SDL_Window* sdl = reinterpret_cast<SDL_Window*>(m_pWindow);
    SDL_SetWindowRelativeMouseMode( sdl, false );
    CentreMousePosition();
    m_bMouseActivated = false;
}

void CInputSystem::GetMousePosition( float *x, float *y )
{
    Assert( x && y && m_pWindow);
    SDL_GetMouseState( x, y );
}

void CInputSystem::SetMousePosition(int x, int y)
{
    Assert(
            m_pWindow && 
            ( 0 <= x  && x <= s_sWindowData.width) && 
            ( 0 <= y && y <= s_sWindowData.height)
            );

    SDL_WarpMouseInWindow( reinterpret_cast<SDL_Window*>(m_pWindow), x, y );
}

void CInputSystem::CentreMousePosition()
{
    SDL_GetWindowSizeInPixels(
            (SDL_Window*)m_pWindow,
            &s_sWindowData.width,
            &s_sWindowData.height
            );
    SetMousePosition(s_sWindowData.width * 0.5, s_sWindowData.height * 0.5);
}

InputEvent_t& CInputSystem::LatestEvent()
{
    return m_latestEvent;
}

void CInputSystem::Poll()
{
    SDL_Event sdl_event;
    InputEvent_t event = {.type = 255};

    while( SDL_PollEvent( &sdl_event ) )
    {
        switch( sdl_event.type )
        {
        case SDL_EVENT_KEY_DOWN:
            event.data[0] = sdl_event.key.scancode;
            event.data[1] = sdl_event.key.repeat;
            event.type = IE_ButtonPressed;
            break;
        case SDL_EVENT_KEY_UP:
            event.data[0] = sdl_event.key.scancode;
            event.type = IE_ButtonReleased;
            break;
        
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            event.data[0] = (KeyCode_t)sdl_event.button.button;
            event.data[1] = (KeyCode_t)sdl_event.button.clicks;
            event.type = (event.data[1] > 1) ? IE_ButtonDoubleClicked : IE_ButtonPressed;
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            event.data[0] = (KeyCode_t)sdl_event.button.button;
            event.data[1] = (KeyCode_t)sdl_event.button.clicks;
            event.type = IE_ButtonReleased;
            break;
        case SDL_EVENT_QUIT:
            event.type = IE_Quit;
            break;
        }
    }
    m_latestEvent = event;
    Key_Event(event);
}
