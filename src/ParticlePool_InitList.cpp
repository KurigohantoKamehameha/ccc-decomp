#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"

extern "C" {
extern struct ParticlePool g_ParticlePool;

char *ParticlePool_InitList(char *base, int n)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + n * 0x250;
    g_ParticlePool.items = (struct Particle *)base;
    g_ParticlePool.capacity = n;
    g_ParticlePool.count = 0;
    g_ParticlePool.last = 0;
    for (i = 0; i < n; i++)
        Particle_Clear(&g_ParticlePool.items[i]);
    return end;
}
}
