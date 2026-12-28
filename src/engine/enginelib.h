#ifndef ENGINE_LIB_H
#define ENGINE_LIB_H

#include "public/enginelib.h"


class CEngine : public IEngineLib
{
public:
    int Init( void ) override;
    void Shutdown( void ) override;

    void Run( void ) override;
private:
    bool m_bRunning = false;
};

#endif