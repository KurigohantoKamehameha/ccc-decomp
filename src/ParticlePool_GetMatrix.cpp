#include "game/particle_pool_funcs.h"

extern "C" {
typedef struct S1 S1;
struct S1;

struct S1 {
    char pad0[0x4];
    int capacity;
};

extern S1 g_ParticlePool;
extern int D_08AF08F8;

inline int inline_fn(int arg0, int arg1, int arg2, int arg3)
{
    return (arg0 << arg1) + (arg2 << arg3);
}

extern int ParticlePool_GetMatrix(int p0)
{
    if (((p0 << 16) >> 16) < 0) {
        return 0;
    }
    if ((((p0 << 16) >> 16) < g_ParticlePool.capacity) == 0) {
        return 0;
    }
    return D_08AF08F8 + inline_fn((p0 << 16) >> 16, 6, (p0 << 16) >> 16, 4);
}
}
