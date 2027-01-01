#ifndef NETMESSAGE_H
#define NETMESSAGE_H

#include "shared/types.h"
#include "core/rc.h"
#include "core/mempool.h"
#include "core/bitfield.h"
#include "net/net.h"


class CNetPacket : public RcObject
{
public:

    DECLARE_FIXEDSIZE_ALLOCATION( CNetPacket );

    CNetPacket();
    ~CNetPacket();
public:
    netaddr_t m_from;
    size_t m_lNumBytes;
    byte *m_pData;
    bf_read m_bfMessage;
};

#endif
