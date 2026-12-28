#include <stdio.h>
#include <SDL3/SDL.h>

#include "public/inputsystem/input.h"
#include "core/dbg.h"


#include "engine/clientlib.h"

typedef enum 
{
    KEY_TARGET_ANY = 0,
    KEY_TARGET_GUI,
    KEY_TARGET_CLIENT,
    KEY_TARGET_ENGINE
} KeyTarget_t;

struct KeyInfo_t
{
    KeyTarget_t uptarget = KEY_TARGET_CLIENT;
    char *binding = NULL;
    bool down = false;
};

static KeyInfo_t s_pKeyInfo[BUTTONCODE_COUNT];


static inline bool ShouldPassKeyUpToTarget( KeyCode_t code, KeyTarget_t target)
{
    return (s_pKeyInfo[code].uptarget == target || s_pKeyInfo[code].uptarget == KEY_TARGET_ANY);
}

typedef bool (*FilterKeyFunc_t)( const InputEvent_t& event );
static bool FilterKey( const InputEvent_t& event, KeyTarget_t target, FilterKeyFunc_t func )
{
    bool bDown = event.type != IE_ButtonReleased;
    KeyCode_t code = (KeyCode_t)event.data[0];

    if (!bDown && !ShouldPassKeyUpToTarget(code, target)){
        return false;
    }

    bool bFiltered = func( event );
    
    // We make sure the same system that received the down motion receives the release
    if (bDown){
        Assert( s_pKeyInfo[code].uptarget != KEY_TARGET_ANY );
        s_pKeyInfo[code].uptarget = target;
    }else{
        // Key was released
        if (s_pKeyInfo[code].uptarget == target){
            s_pKeyInfo[code].uptarget = KEY_TARGET_ANY; // Reset targetting
            bFiltered = true; // success
        }else{
            // We have just given the release to the wrong target
            Assert( bFiltered );
        }
    }

    return bFiltered;
}

static bool HandleClientKey( const InputEvent_t& event)
{
    printf("Client key my beloved\n"); 
    KeyCode_t code = (KeyCode_t)event.data[0];
    // If the client DLL is present  and the client input parsed it correctly
    if (g_ClientLib && g_ClientLib->IN_KeyEvent( event.type, code, s_pKeyInfo[code].binding )){
        return true; // Successfully filtered, tell the engine to return the KeyUp to the client
    }
    return false;
}

static bool HandleEngineKey( const InputEvent_t& event )
{
    return false;
}

static bool HandleGUIKey( const InputEvent_t& event )
{
    return false; // No gui yet 
}

void Key_Event( const InputEvent_t &event )
{
    KeyCode_t code = (KeyCode_t)event.data[0];
    bool bDown = event.type != IE_ButtonReleased;
    
    if (s_pKeyInfo[code].down && bDown){
        // This key is already down
        return;
    }

    s_pKeyInfo[code].down = bDown;    
    if ( FilterKey( event, KEY_TARGET_GUI, HandleGUIKey ) )     
        return;
    
    if ( FilterKey( event, KEY_TARGET_CLIENT, HandleClientKey ) )
        return;

    FilterKey( event, KEY_TARGET_ENGINE, HandleEngineKey );
}
