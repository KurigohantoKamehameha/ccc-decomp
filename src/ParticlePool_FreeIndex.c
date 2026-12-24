#include "game/particle.h"

typedef struct Item {
    int f[0x250 / 4];
} Item;

extern ParticlePool g_ParticlePool;
void Slot_ClearNoFail_089498A8(Item *);

void ParticlePool_FreeIndex(int i)
{
    if (i >= 0 && i < g_ParticlePool.capacity) {
        g_ParticlePool.last = i;
        Slot_ClearNoFail_089498A8(&g_ParticlePool.items[i]);
        if (g_ParticlePool.count > 0)
            g_ParticlePool.count--;
    }
}
