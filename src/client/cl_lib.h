#ifndef CL_LIB_H
#define CL_LIB_H

#include "core/interface.h"


#include "public/clientlib.h"

class CClientLib : public IClientLib
{
public:
    int Init() override;
    void Shutdown() override;
};


EXPOSE_INTERFACE(CClientLib, IClientLib, "ClientVersion0");

#endif