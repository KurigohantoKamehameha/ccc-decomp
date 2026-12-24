#include "game/particle.h"
#include "game/particle_pool_funcs.h"
#include "game/slot_funcs.h"
#include "game/particle_pool_globals.h"

extern "C" {
typedef struct Item {
    int f[0x250 / 4];
} Item;

void ParticlePool_FreeIndex(int i)
{
    if (i >= 0 && i < g_ParticlePool.capacity) {
        g_ParticlePool.last = i;
        Slot_ClearNoFail_089498A8((Item *)&g_ParticlePool.items[i]);
        if (g_ParticlePool.count > 0)
            g_ParticlePool.count--;
    }
}
}
