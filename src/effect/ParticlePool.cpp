#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"
#include "game/slot_funcs.h"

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

void ParticlePool_FreeIndex(int i)
{
    if (i >= 0 && i < g_ParticlePool.capacity) {
        g_ParticlePool.last = i;
        Slot_ClearNoFail_089498A8((Item *)&g_ParticlePool.items[i]);
        if (g_ParticlePool.count > 0)
            g_ParticlePool.count--;
    }
}

template <class T> struct V {
    T v;

    V(T x) : v(x) {}
};

int ParticlePool_New(int k)
{
    V<int> h(k);
    Particle *particle = ParticlePool_Take(h.v);
    int kk = h.v;
    if (particle) {
        if (Particle_Setup((ParticleView *)particle, (ParticleSpawn *)kk))
            return particle->node;
        ParticlePool_FreeParticle(particle);
    }
    return -1;
}

void ParticlePool_Free(int p0)
{
    ParticlePool_FreeIndex(((p0 << 16) >> 16));
}

int ParticlePool_Get(int arg0)
{
    int new_var;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_ParticlePool)) + 4))))) {
        new_var = *((int *)(((signed char *)(&g_ParticlePool)) + 0));
        return new_var + (((short)arg0) * 0x250);
    }
    return 0;
}

inline int inline_fn(int arg0, int arg1, int arg2, int arg3)
{
    return (arg0 << arg1) + (arg2 << arg3);
}

int ParticlePool_GetMatrix(int p0)
{
    if (((p0 << 16) >> 16) < 0) {
        return 0;
    }
    if ((((p0 << 16) >> 16) < g_ParticlePool.capacity) == 0) {
        return 0;
    }
    return D_08AF08F8 + inline_fn((p0 << 16) >> 16, 6, (p0 << 16) >> 16, 4);
}

int ParticlePool_GetMatrixOrNull(int p0)
{
    int ret;
    int r0 = ParticlePool_GetMatrix(((p0 << 16) >> 16));
    if (r0 != 0) {
        ret = r0;
    } else {
        ret = 0x0;
    }
    return ret;
}

int ParticlePool_GetColor(short arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = ParticlePool_GetMatrix(arg0);
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = temp_v0 + 0x40;
    }
    return var_v0;
}
