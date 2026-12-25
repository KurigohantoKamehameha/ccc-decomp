#include "game/particle.h"
#include "game/vfpu_funcs.h"
#include "game/particle_pool_funcs.h"

extern "C" {
extern ParticleNode *D_08AF08F8;

char *ParticlePool_Init(int base, int capacity)
{
    int i;
    int size;
    D_08AF08F8 = (ParticleNode *)(((int)ParticlePool_InitList((char *)base, capacity) + 0x1F) & ~0x1F);
    size = capacity * sizeof(ParticleNode);
    sceVfpuMemset((unsigned char *)D_08AF08F8, 0, size);
    for (i = 0; i < capacity; i++)
        Vfpu_Mat4Identity(&D_08AF08F8[i].matrix);
    return (char *)((char *)D_08AF08F8 + size);
}
}
