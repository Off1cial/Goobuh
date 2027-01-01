#ifndef NETCHAN_H
#define NETCHAN_H

#include "core/bitfield.h"

#include "public/inetchannel.h"
#include "net/net.h"

class CUDPSocket;

class CNetChannel : public INetChannel
{
public:
    CNetChannel();
    ~CNetChannel();
    
    void Init( const netaddr_t& remote, CUDPSocket *socket );
    void Shutdown( const char* pReason );

    // Returns the outgoing seq number of this transmission
    size_t SendDatagram( bf_write* pData );
    size_t Transmit( bool bOnlyReliable = false );

    void SetRate( int nRate );
    void SetTimeout( float timeout );
    
    bool AddData( bf_write &msg, bool bReliable = false );

    bool CanSendPacket( void ) const;
    bool IsTimedOut( void ) const;
    netaddr_t GetRemoteAddress( void ) const;

private: // Network
    netaddr_t m_remote = {0};
    uint16_t m_sQport = 0;
    
    int socktype;
    CUDPSocket *m_pSocket = NULL;
    ConnectionState_t m_eConnectionState = CONNECTION_STATE_DISCONNECTED;
private: // Data
    bf_write m_fastStream;
    byte m_fastStreamBuff[NET_MAX_DATAGRAM_PAYLOAD];

    bf_write m_secureStream;
private: // Timing/sequencing
    uint64_t m_nOutSequence = 0;
    uint64_t m_nOutSequenceAck = 0; // The most recent acknowledgement
    uint64_t m_nInSequence = 0;

    float m_flNextSend = 0.0f;
    float m_flLastRecv = 0.0f;
    float m_flConnectTime = 0.0;
    float m_flTimeout = NET_SIGNON_TIMEOUT;
    
    int m_nRate = NET_DEFAULT_RATE;
};

#endif
