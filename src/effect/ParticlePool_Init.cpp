#include "game/particle.h"
#include "game/vfpu_funcs.h"
#include "game/particle_pool_funcs.h"

extern "C" {
extern ParticleNode *g_ParticleNodes;

char *ParticlePool_Init(int base, int capacity)
{
    int i;
    int size;
    g_ParticleNodes = (ParticleNode *)(((int)ParticlePool_InitList((char *)base, capacity) + 0x1F) & ~0x1F);
    size = capacity * sizeof(ParticleNode);
    sceVfpuMemset((unsigned char *)g_ParticleNodes, 0, size);
    for (i = 0; i < capacity; i++)
        Vfpu_Mat4Identity(&g_ParticleNodes[i].matrix);
    return (char *)((char *)g_ParticleNodes + size);
}
}
