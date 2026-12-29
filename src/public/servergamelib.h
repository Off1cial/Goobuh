#ifndef PUBLIC_SERVERGAME_INTERFACE_H
#define PUBLIC_SERVERGAME_INTERFACE_H


// What the game lib exposes
class IServerGameLib
{
public:
    // Called when the DLL is loaded
    virtual bool LibInit( void ) = 0;

    virtual bool GameInit( void ) = 0; // New game - server restart, map change etc
    virtual bool LevelInit( void ) = 0; // Called after GameInit and on level transitions

    // Updates the server, reads packets, acts on them etc
    // Maybe this shouldn't be here. Why should a game dictate this behaviour?
    //virtual void Think( void ) = 0;

    // Simulate a game tick
    virtual void RunFrame( void ) = 0; 
    // Changing levels
    virtual void LevelShutdown( void ) = 0;
    // Server shutdown
    virtual void GameShutdown( void ) = 0;
    // Lib/DLL shutdown
    virtual void LibShutdown( void ) = 0;

};

#endif
