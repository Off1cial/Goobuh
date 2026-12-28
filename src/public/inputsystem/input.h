#ifndef IS_INPUT_H
#define IS_INPUT_H

#include "shared/defs.h"
#include <SDL3/SDL.h>

enum KeyCode_t
{
    BUTTONCODE_INVALID = -1,
    KEY_INVALID = BUTTONCODE_INVALID,

    // Keyboard codes directly match SDL_Scancode.
    KEY_NONE = SDL_SCANCODE_UNKNOWN,
    KEY_FIRST = SDL_SCANCODE_A,
    KEY_LAST = SDL_SCANCODE_SLEEP,

    // Mouse input follows the SDL scancode range.
    MOUSE_FIRST = SDL_SCANCODE_COUNT,
    MOUSE_LEFT = MOUSE_FIRST,
    MOUSE_RIGHT,
    MOUSE_MIDDLE,
    MOUSE_4,
    MOUSE_5,
    MOUSE_WHEEL_UP,
    MOUSE_WHEEL_DOWN,

    BUTTONCODE_LAST = MOUSE_WHEEL_DOWN,
    BUTTONCODE_FIRST = KEY_NONE,
    BUTTONCODE_COUNT = BUTTONCODE_LAST - BUTTONCODE_FIRST + 1
};



enum InputEventType_t
{
    IE_ButtonPressed = 0,
    IE_ButtonReleased,
    IE_ButtonDoubleClicked,
    IE_Quit
};

typedef struct InputEvent_t
{
    uint8_t type;
    uint32_t tick;
    uint32_t data[3]; // generic data
} InputEvent_t;

KeyCode_t IN_StringToCode( const char* str );




#endif
