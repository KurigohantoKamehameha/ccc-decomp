#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"
#include "game/slot_funcs.h"

char *ParticlePool_InitList(char *base, int capacity)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + capacity * 0x250;
    g_ParticlePool.items = (struct Particle *)base;
    g_ParticlePool.capacity = capacity;
    g_ParticlePool.count = 0;
    g_ParticlePool.last = 0;
    for (i = 0; i < capacity; i++)
        Particle_Clear(&g_ParticlePool.items[i]);
    return end;
}

static inline void SetId(Particle *particle, short id)
{
    particle->node = id;
}

Particle *ParticlePool_Take(int arg0)
{
    if (g_ParticlePool.count < g_ParticlePool.capacity) {
        int start = g_ParticlePool.last;
        int i = start;
        for (;;) {
            Particle *particle = &g_ParticlePool.items[i];
            if (particle->node < 0) {
                Particle_Clear(&g_ParticlePool.items[i]);
                int next = (i + 1) % g_ParticlePool.capacity;
                Particle *particle = &g_ParticlePool.items[i];
                SetId(particle, i);
                g_ParticlePool.count++;
                g_ParticlePool.last = next;
                return particle;
            }
            i = (i + 1) % g_ParticlePool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}

typedef struct Item {
    int f[0x250 / 4];
} Item;

void ParticlePool_FreeIndex(int index)
{
    if (index >= 0 && index < g_ParticlePool.capacity) {
        g_ParticlePool.last = index;
        Slot_ClearNoFail_089498A8((Item *)&g_ParticlePool.items[index]);
        if (g_ParticlePool.count > 0)
            g_ParticlePool.count--;
    }
}

template <class T> struct V {
    T v;

    V(T x) : v(x) {}
};

int ParticlePool_New(int spawn)
{
    V<int> holder(spawn);
    Particle *particle = ParticlePool_Take(holder.v);
    int spawnPtr = holder.v;
    if (particle) {
        if (Particle_Setup((ParticleView *)particle, (ParticleSpawn *)spawnPtr))
            return particle->node;
        ParticlePool_FreeParticle(particle);
    }
    return -1;
}

void ParticlePool_Free(int index)
{
    ParticlePool_FreeIndex(((index << 16) >> 16));
}

int ParticlePool_Get(int index)
{
    int items;
    if ((((short)index) >= 0) && (((short)index) < (*((int *)(((signed char *)(&g_ParticlePool)) + 4))))) {
        items = *((int *)(((signed char *)(&g_ParticlePool)) + 0));
        return items + (((short)index) * 0x250);
    }
    return 0;
}

inline int inline_fn(int arg0, int arg1, int arg2, int arg3)
{
    return (arg0 << arg1) + (arg2 << arg3);
}

int ParticlePool_GetMatrix(int index)
{
    if (((index << 16) >> 16) < 0) {
        return 0;
    }
    if ((((index << 16) >> 16) < g_ParticlePool.capacity) == 0) {
        return 0;
    }
    return D_08AF08F8 + inline_fn((index << 16) >> 16, 6, (index << 16) >> 16, 4);
}

int ParticlePool_GetMatrixOrNull(int index)
{
    int result;
    int matrix = ParticlePool_GetMatrix(((index << 16) >> 16));
    if (matrix != 0) {
        result = matrix;
    } else {
        result = 0x0;
    }
    return result;
}

int ParticlePool_GetColor(short index)
{
    int matrix;
    int result;

    matrix = ParticlePool_GetMatrix(index);
    result = 0;
    if (matrix != 0) {
        result = matrix + 0x40;
    }
    return result;
}
