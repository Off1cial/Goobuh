#include "net/netchan.h"
#include "net/net.h"
#include "net/networksystem.h"
#include "net/udpsocket.h"
#include <algorithm>

CNetChannel::CNetChannel()
{
    m_fastStream.Reset();
    m_secureStream.Reset();
}

void CNetChannel::Init(const netaddr_t &remote, CUDPSocket *socket)
{
    m_remote = remote;
    m_pSocket = socket;

    m_nOutSequence = 0;
    m_nOutSequenceAck = 0;
    m_nInSequence = 0;

    m_flLastRecv = g_NetworkSystem->GetTime();
    m_flConnectTime = m_flLastRecv;
    
    m_fastStream.Reset();
    m_secureStream.Reset();
}

size_t CNetChannel::Transmit( bool bOnlyReliable )
{
    if (bOnlyReliable)
        m_fastStream.Reset();

    return SendDatagram( NULL );
}

size_t CNetChannel::SendDatagram(bf_write *pData)
{
    byte sendbuff[ NET_MAX_DATAGRAM_PAYLOAD ];
    
    bf_write send( 
            "CNetChannel::SendDatagram(), 'send'", 
            sendbuff, 
            sizeof(sendbuff));

    // Fill in sequencing information
    send.WriteU64(m_nOutSequence);
    send.WriteU64(m_nInSequence);
    // Add the datagram if it exists and there is space
    if (pData){
        // Is there space?
        if (pData->BytesWritten() < send.BytesLeft()){
            send.WriteBytes( pData, pData->BytesWritten());
        }else{
            Msg("CNetChannel::SendDatagram(), datagram would overflow!\n");
        }
    }

    // Add the fast stream if there is space
    if (m_fastStream.BytesWritten() < send.BytesLeft()){
        send.WriteBytes(m_fastStream.BasePointer(), m_fastStream.BytesWritten());
    }else{
        Msg("CNetChannel::SendDatagram(), fast stream would overflow!\n");
    }
    m_fastStream.Reset();
    
    while(send.BytesWritten() < NET_MIN_PACKET){
        send.WriteByte(0);
    }
    
    size_t sendsize = send.BytesWritten();
    m_pSocket->SendTo( m_remote, send.BasePointer(), sendsize );
    
    
    m_flNextSend = g_NetworkSystem->GetTime() + ((float)sendsize / (float)m_nRate);
    return m_nOutSequence++;
}


bool CNetChannel::CanSendPacket() const
{
    return m_flNextSend < g_NetworkSystem->GetTime(); 
}

bool CNetChannel::IsTimedOut() const
{
    return (g_NetworkSystem->GetTime() - m_flLastRecv) >=  m_flTimeout;
}

void CNetChannel::SetRate( int nRate )
{
    m_nRate = nRate;
    // Do I adjust m_flNextSend?
}

bool CNetChannel::AddData( bf_write &msg, bool bReliable )
{
    if (msg.BytesWritten() <= 0)
        return true;

    bf_write *buff = (bReliable) ? m_secureStream : m_fastStream;
    
    // Do we have space?
    if (msg.BytesWritten > buff->BytesLeft()){

        if (bReliable){
            Msg("CNetChannel::AddData(), input message is too large!\n");
            return false;
        }
    }

    return buff->WriteBytes( msg.BasePointer(), msg.BytesWritten() );

}
