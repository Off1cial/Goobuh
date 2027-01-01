#ifndef CORE_BITFIELD_H
#define CORE_BITFIELD_H

#include <stdlib.h>
#include "shared/types.h"

class bf_write
{
public: 

    bf_write();
    bf_write( void* pData, int nBytes, int nBits = -1 );
    bf_write( const char *pOwner, void *pData, int nBytes, int nBits = -1 );

    void Reset( void );
    void SetAssertUsage( bool bUseAsserts );
    byte *BasePointer( void );

    int BytesWritten( void ) const ;
    int BitsWritten( void ) const;

    int BytesLeft( void ) const;
    int BitsLeft( void ) const;
public:
    void SeekToBit( int nBit );
    void WriteBit( int nValue );
    void WriteBitAt( int nPos, int nValue );
public:
    void WriteChar( char value );
    void WriteByte( byte value );
    void WriteS16( int16_t value );
    void WriteS32( int32_t value );
    void WriteS64( int64_t value );
    void WriteU16( uint16_t value );
    void WriteU32( uint32_t value );
    void WriteU64( uint64_t value );
    void WriteFloat( float value );
    bool WriteBytes( const void *pBytes, int nBytes );

private:
    byte *m_pBuff = NULL;
    // Buffer size
    int m_nBuffBytes = 0;
    int m_nBuffBits = 0;

    // Writing head
    uint32_t m_nBit = 0;

    // Debug properties
    bool m_bOverflow = false;
    bool m_bUseAsserts = false;
    const char* pOwner = NULL;
};

inline byte* bf_write::BasePointer(){
    return m_pBuff;
}

inline int bf_write::BytesWritten() const {
    return (m_nBit + 7) >> 3; // Ceiling division
}
inline int bf_write::BitsWritten() const{
    return m_nBit;
}

inline int bf_write::BytesLeft() const {
    return m_nBuffBytes - BytesWritten();
}

inline int bf_write::BitsLeft() const {
    return m_nBuffBits - BitsWritten();
}

class bf_read
{
public:
    bf_read();
    bf_read( void *pData, int nBytes, int nBits = -1 );
    bf_read( const char *pOwner, void *pData, int nBytes, int nBits = -1 );

    void Reset( void );
    byte *BasePointer( void );
public:
    void SeekToBit( int nBit );
    void SeetToBitRelative( int nOffset ){ SeekToBit( m_nBit + nOffset); }
public:
    int ReadBit();
    void ReadBits( void *pOut, int nBits ); 
    int _ReadBitsClampedPtr( void *pOut, int bufflen, int nBits );

    template <typename T, size_t N>
    int ReadBitsClamped( T (&pOut)[N], size_t nBits ){
        return _ReadBitsClampedPtr( pOut, N * sizeof(T), nBits);
    } 




private:
    byte *m_pBuff = NULL;
    // Buffer size
    int m_nBuffBytes = 0;
    int m_nBuffBits = 0;
    // Writing head
    uint32_t m_nBit = 0;
    // Debug
    bool m_bOverflow = false;
    bool m_bUseAsserts = false;
    const char *pOwner = NULL;
};

#endif
