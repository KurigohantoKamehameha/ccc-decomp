#include "game/ref.h"
#include "game/addr.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"
#include "game/slot_funcs.h"
#include "game/vfpu_funcs.h"

char *ParticlePool_InitList(char *base, int capacity)
{
    int i;
    char *end;
    base = (char *)(((Addr)base + 0x1F) & ~0x1F);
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

int ParticlePool_New(Addr spawn)
{
    V<int> holder(spawn);
    Particle *particle = ParticlePool_Take(holder.v);
    Addr spawnPtr = holder.v;
    if (particle) {
        if (Particle_Setup(particle, (ParticleSpawn *)spawnPtr))
            return particle->node;
        ParticlePool_FreeParticle(particle);
    }
    return -1;
}

void ParticlePool_Free(int index)
{
    ParticlePool_FreeIndex(((index << 16) >> 16));
}

Addr ParticlePool_Get(int index)
{
    if ((short)index >= 0 && (short)index < g_ParticlePool.capacity) {
        return (Addr)g_ParticlePool.items + ((short)index * sizeof(Particle));
    }
    return 0;
}

Addr ParticlePool_GetMatrixOrNull(int index)
{
    Addr result;
    Addr matrix = ParticlePool_GetMatrix(((index << 16) >> 16));
    if (matrix != 0) {
        result = matrix;
    } else {
        result = 0x0;
    }
    return result;
}

Addr ParticlePool_GetColor(short index)
{
    Addr matrix;
    Addr result;

    matrix = ParticlePool_GetMatrix(index);
    result = 0;
    if (matrix != 0) {
        result = matrix + 0x40;
    }
    return result;
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

void ParticlePool_FreeParticle(Particle *particle)
{
    int index = particle->node;
    R<ParticlePool> holder(&g_ParticlePool);
    g_ParticlePool.last = index;
    Slot_ClearNoFail_089498A8((Item *)(g_ParticlePool.items + index));
    if (holder.p->count > 0)
        holder.p->count--;
}

char *ParticlePool_Init(Addr base, int capacity)
{
    int i;
    int size;
    g_ParticleNodes = (ParticleNode *)(((Addr)ParticlePool_InitList((char *)base, capacity) + 0x1F) & ~0x1F);
    size = capacity * sizeof(ParticleNode);
    sceVfpuMemset((unsigned char *)g_ParticleNodes, 0, size);
    for (i = 0; i < capacity; i++)
        Vfpu_Mat4Identity(&g_ParticleNodes[i].matrix);
    return (char *)g_ParticleNodes + size;
}

Addr ParticlePool_GetMatrix(int index)
{
    short slot = index;
    if (slot < 0) {
        return 0;
    }
    if (slot >= g_ParticlePool.capacity) {
        return 0;
    }
    return (Addr)&g_ParticleNodes[slot];
}
