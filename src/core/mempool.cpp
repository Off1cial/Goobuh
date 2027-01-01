#include "core/mempool.h"
#include "core/dbg.h"

#include "shared/defs.h"

CUtlMemoryPool::CUtlMemoryPool( 
        int blockSize, 
        int numElements, 
        int growMode,
        const char *pOwner,
        int nAlignment
        )
{
    Msg( "Creating CUtlMemoryPool with owner: %s\n", pOwner );

    m_nAlignment = (nAlignment != 0) ? nAlignment : sizeof(void*);
    Assert( IsPowerOfTwo(m_nAlignment) );   
    
    m_nBlockSize = ((size_t)blockSize < sizeof(void*)) ? sizeof(void*) : blockSize;
    m_nBlockSize = AlignValue(m_nBlockSize, m_nAlignment);
    
    m_nBlocksPerChunk = numElements;
    m_eGrowthMode = growMode;
    
    CreateChunk();
}

CUtlMemoryPool::~CUtlMemoryPool()
{
    if (m_nBlocksAllocated > 0){
        ReportLeaks();
    }
    Clear();
}

void CUtlMemoryPool::Clear()
{
    MemChunk_t *next = NULL;
    
    for (MemChunk_t* pCur = m_chunkHead.pNext; pCur != &m_chunkHead; pCur = next){
        next = pCur->pNext;
        free( pCur );
    }
}

void CUtlMemoryPool::Reset()
{
    m_nNumChunks = 0;
    m_nBlocksAllocated = 0;
    m_chunkHead.pNext = &m_chunkHead;
}

void CUtlMemoryPool::CreateChunk()
{
    
    // Grow fast - doubles, or do I do geometric, 1x 2x 3x 4x (*= numBlobs + 1)
    // Grow slow - + 1 elements

    size_t numElements = m_nBlocksPerChunk;
    if (m_eGrowthMode != GROW_NONE){
        numElements = (m_eGrowthMode == GROW_DOUBLE) ? 
            (m_nBlocksPerChunk * 2) * (1 << m_nNumChunks) :  // GROW_DOUBLE
            (m_nBlocksPerChunk + 1) * (m_nNumChunks + 1)  ;  // GROW_PLUSONE
        
    }
    size_t allocSize = numElements * m_nBlockSize; // Additional
    size_t c = sizeof(MemChunk_t) + (m_nAlignment - 1) + allocSize;
    MemChunk_t* pChunk = (MemChunk_t*)calloc(1, c);
    Assert( pChunk ); 
    
    // Add the chunk to the list
    pChunk->pNext = &m_chunkHead;
    m_chunkHead.pNext = pChunk;

    // Now we need to add the blocks
    // The first bytes of a block is a pointer to another free block
    void* pData = Payload(pChunk);
    void** pBlock = (void**)pData;
    for (size_t i = 0; i < numElements; i++){
        void *pNextBlock = (char*)pData + m_nBlockSize;
        if (i == numElements - 1){
            pNextBlock = m_pFreeList;
        }
        *pBlock = pNextBlock; // Set of the address the block holds to the next one
        pBlock = (void**)pNextBlock;
    }
    m_pFreeList = pData;
    m_nNumChunks++;
}


void *CUtlMemoryPool::Alloc()
{
    return CUtlMemoryPool::Alloc(m_nBlockSize); 
}

void *CUtlMemoryPool::Alloc( size_t size )
{
    if (size > m_nBlockSize)
        return NULL;

    if (!m_pFreeList){
        if (m_eGrowthMode == GROW_NONE && m_nNumChunks > 0){
            return NULL;
        }

        CreateChunk();
    
        // no free blocks after this = fail
        if (!m_pFreeList){
            Assert( !"CUtlMemoryPool::Alloc(), failed to fetch new memory\n" );
            return NULL;
        }
    }
    m_nBlocksAllocated++;
    void* block = m_pFreeList;
    // Move the free list along
    m_pFreeList = *((void**)(m_pFreeList));
    return block;
}


void CUtlMemoryPool::Free( void *pMem )
{
    if (!pMem)
        return;
    Msg("CUtlMemoryPool::Free(), attempted double free\n");
    
#ifdef _DEBUG
    // Check that this pointer does belong to this allocator
    bool bOk = false;
    
    for (MemChunk_t* pChunk = m_chunkHead.pNext; pChunk != &m_chunkHead; pChunk = pChunk->pNext){
        void *payload = Payload(pChunk);
        if ( payload <= pMem && pMem <= (char*)payload + pChunk->m_nNumBytes){
            bOk = true;
            break;
        }
    }
    Assert(bOk);
#endif


    m_nBlocksAllocated--;
    *((void**)pMem) = m_pFreeList; // The block now points to the first free block
    m_pFreeList = pMem;
}

void CUtlMemoryPool::ReportLeaks()
{
    // Do nothing on release
#ifndef _DEBUG
    return;
#endif

    Msg("CUtlMemoryPool: %d Leak(s) detected: %s\n", m_nBlocksAllocated);
}
