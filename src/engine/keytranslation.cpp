#include <SDL3/SDL_scancode.h>
#include <array>

#include "shared/defs.h"

#include "public/inputsystem/input.h"



static const auto s_pKeyNames = [] {
    std::array<const char*, BUTTONCODE_LAST + 1> t{};   // all nullptr

    t[SDL_SCANCODE_0] = "0";
    t[SDL_SCANCODE_1] = "1";
    t[SDL_SCANCODE_2] = "2";
    t[SDL_SCANCODE_3] = "3";
    t[SDL_SCANCODE_4] = "4";
    t[SDL_SCANCODE_5] = "5";
    t[SDL_SCANCODE_6] = "6";
    t[SDL_SCANCODE_7] = "7";
    t[SDL_SCANCODE_8] = "8";
    t[SDL_SCANCODE_9] = "9";

    t[SDL_SCANCODE_A] = "a";
    t[SDL_SCANCODE_B] = "b";
    t[SDL_SCANCODE_C] = "c";
    t[SDL_SCANCODE_D] = "d";
    t[SDL_SCANCODE_E] = "e";
    t[SDL_SCANCODE_F] = "f";
    t[SDL_SCANCODE_G] = "g";
    t[SDL_SCANCODE_H] = "h";
    t[SDL_SCANCODE_I] = "i";
    t[SDL_SCANCODE_J] = "j";
    t[SDL_SCANCODE_K] = "k";
    t[SDL_SCANCODE_L] = "l";
    t[SDL_SCANCODE_M] = "m";
    t[SDL_SCANCODE_N] = "n";
    t[SDL_SCANCODE_O] = "o";
    t[SDL_SCANCODE_P] = "p";
    t[SDL_SCANCODE_Q] = "q";
    t[SDL_SCANCODE_R] = "r";
    t[SDL_SCANCODE_S] = "s";
    t[SDL_SCANCODE_T] = "t";
    t[SDL_SCANCODE_U] = "u";
    t[SDL_SCANCODE_V] = "v";
    t[SDL_SCANCODE_W] = "w";
    t[SDL_SCANCODE_X] = "x";
    t[SDL_SCANCODE_Y] = "y";
    t[SDL_SCANCODE_Z] = "z";

    t[MOUSE_LEFT] = "mouse1";
    t[MOUSE_RIGHT] = "mouse2";
    t[MOUSE_MIDDLE] = "mouse3";
    t[MOUSE_4] = "mouse4";
    t[MOUSE_5] = "mouse5";
    t[MOUSE_WHEEL_UP] = "mwheelup";
    t[MOUSE_WHEEL_DOWN] = "mwheeldown";

    return t;
}();

KeyCode_t IN_StringToCode(const char *str)
{
    if (!str || !str[0])
        return BUTTONCODE_INVALID;

    for (int i = 0; i <= BUTTONCODE_LAST; ++i)
    {
        if (s_pKeyNames[i] && stricmp(str, s_pKeyNames[i]) == 0)
            return (KeyCode_t)i;
    }

    return BUTTONCODE_INVALID;
}
