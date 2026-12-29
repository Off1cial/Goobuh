#include "physics.h"
#include "core/dbg.h"


#define PHYSBLOCK_BYTES (9 * sizeof(f32*) * PHYSBLOCK_SIZE)
// 9 Float arrays for PHYSBLOCK_SIZE objects
// KEEP UPDATED WITH PhysicsBodyBlock

PhysicsBodyBlock::PhysicsBodyBlock(size_t size)
{
#define STRIDE_BYTES (sizeof(f32) * size)
#define STRIDE_FLOATS (size)


    pBase = calloc(1, 9 * sizeof(f32*) * size); 
    Assert(pBase);
    x = (f32*)pBase;
    y = x + STRIDE_FLOATS;
    z = y + STRIDE_FLOATS;

    vx = z + STRIDE_FLOATS;
    vy = vx + STRIDE_FLOATS;
    vz = vy + STRIDE_FLOATS;

    ax = vz + STRIDE_FLOATS;
    ay = ax + STRIDE_FLOATS;
    az = ay + STRIDE_FLOATS;

#undef STRIDE_FLOATS
#undef STRIDE_BYTES
}

PhysicsBodyBlock::~PhysicsBodyBlock()
{
    if (pBase)
        free(pBase);
}
