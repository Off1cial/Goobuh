#ifndef PHYSICS_H
#define PHYSICS_H

#include <stdlib.h>

#include "core/utlmemory.h"
#include "core/utlvector.h"
#include "public/iphysicslib.h"


class CPhysicsLib : public IPhysicsLib
{
public:
    bool Init( void ) override;
    void Shutdown( void ) override;
};



// Store physics bodies in a SoA format, allocated in blocks
#define PHYSBLOCK_SIZE ( 8 * sizeof(long) ) // fuck it, store this many bodies
#ifdef PHYS_DP
#define f32 double
#else
#define f32 float
#endif

struct PhysicsBodyBlock
{
public:
        
    PhysicsBodyBlock(size_t size = PHYSBLOCK_SIZE);
    ~PhysicsBodyBlock();

    void* pBase; // The base allocation
    // x begins at base, y at base + blocksize
    f32 *x, *y, *z;
    f32 *vx, *vy, *vz;
    f32 *ax, *ay, *az;
};


struct PhysicsBlockManager
{
public:
    bool CreateBlock( size_t size = PHYSBLOCK_SIZE );


    void Purge( void );
private:
    CUtlVector<PhysicsBodyBlock*> m_pBlocks; 
};



#endif
