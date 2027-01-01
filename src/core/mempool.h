#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <stdlib.h>
#include <stdint.h>

#include "shared/defs.h"

class CUtlMemoryPool
{
public:
    enum PoolGrowthMode
    {
        GROW_NONE = 0,
        GROW_PLUSONE = 1,
        GROW_DOUBLE = 2, // Allocates n more elements
    };

    CUtlMemoryPool( int blockSize, int numElements, int growMode, const char* pOwner, int nAlignment );
    ~CUtlMemoryPool();

    void *Alloc();
    void *Alloc( size_t size );
    void *AllocZero();
    void *AllocZero( size_t size );

    void Free( void *pMem );

protected:
    void Reset( void );
    void CreateChunk( void );
    void Clear( void );

    void ReportLeaks( void );
protected:
    // A chunk stores blocks, which can be instances of a class or any type etc
    struct MemChunk_t
    {
        MemChunk_t *pNext = NULL; 
        int m_nNumBytes = 0;
        // Payload sits at (void*)(this chunk) + sizeof(MemChunk_t)
    };
    static_assert( sizeof(MemChunk_t) % sizeof(int) == 0);
    
    inline void *Payload(MemChunk_t* pChunk){
        return (void*)AlignValue((uintptr_t)pChunk + 1, m_nAlignment);
    }

    MemChunk_t m_chunkHead;

    uint16_t m_nAlignment = sizeof(void*);
    size_t m_nBlockSize = 0;
    int m_nBlocksPerChunk = 0;
    int m_nNumChunks = 0; // num chucks?
    int m_eGrowthMode = GROW_NONE;

    void *m_pFreeList = NULL;

    // Allocation tracking
    int m_nBlocksAllocated = 0;

    const char* m_pOwner = NULL;
};

// Useful macros to define classes that use this allocator
#define DECLARE_FIXEDSIZE_ALLOCATION( _class )                                      \
public:                                                                             \
    inline void* operator new( size_t size ) { return s_Allocator.Alloc(size); }        \
    inline void operator delete( void *p ) { s_Allocator.Free(p); }                 \
private:                                                                            \
    static CUtlMemoryPool s_Allocator

#define DEFINED_FIXEDSIZE_ALLOCATOR( _class, _initSize, _growth ) \
CUtlMemoryPool _class::s_Allocator( sizeof(_class), _initSize, _growth, #_class "pool", alignof(_class) )


#endif
