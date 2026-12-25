#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"

char *EffectTrackPool_InitList(char *base, int n)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + n * 0x4C;
    g_EffectTrackPool.items = (struct EffectTrack *)base;
    g_EffectTrackPool.capacity = n;
    g_EffectTrackPool.count = 0;
    g_EffectTrackPool.last = 0;
    for (i = 0; i < n; i++)
        EffectTrack_Clear(&g_EffectTrackPool.items[i]);
    return end;
}

static inline void SetId(EffectTrack *track, short id)
{
    track->id = id;
}

EffectTrack *EffectTrackPool_Take(void)
{
    if (g_EffectTrackPool.count < g_EffectTrackPool.capacity) {
        int start = g_EffectTrackPool.last;
        int i = start;
        for (;;) {
            EffectTrack *track = &g_EffectTrackPool.items[i];
            if (track->id < 0) {
                EffectTrack_Clear(&g_EffectTrackPool.items[i]);
                int next = (i + 1) % g_EffectTrackPool.capacity;
                EffectTrack *track = &g_EffectTrackPool.items[i];
                SetId(track, i);
                g_EffectTrackPool.count++;
                g_EffectTrackPool.last = next;
                return track;
            }
            i = (i + 1) % g_EffectTrackPool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}

typedef struct Item {
    int f[19];
} Item;

extern "C" {
void func_08955060_Fail(Item *);
}

void EffectTrackPool_FreeIndex(int i)
{
    if (i >= 0 && i < g_EffectTrackPool.capacity) {
        g_EffectTrackPool.last = i;
        func_08955060_Fail((Item *)&g_EffectTrackPool.items[i]);
        if (g_EffectTrackPool.count > 0)
            g_EffectTrackPool.count--;
    }
}

int EffectTrackPool_Init(int a, int b)
{
    return (int)EffectTrackPool_InitList((char *)a, b);
}

struct I {
    int v;

    I(int x) : v(x) {}
};

int EffectTrackPool_New(int a, int b)
{
    I hb(b);
    I ha(a);
    EffectTrack *track = EffectTrackPool_Take();
    b = hb.v;
    a = ha.v;
    if (track) {
        EffectTrack_Setup(track, a, (unsigned short *)b);
        return track->id;
    }
    return -1;
}

void EffectTrackPool_Free(int p0)
{
    EffectTrackPool_FreeIndex(((p0 << 16) >> 16));
}

int EffectTrackPool_Get(int arg0)
{
    int var_v0;
    int new_var;
    new_var = ((short)arg0) * 0x4C;
    var_v0 = 0;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_EffectTrackPool)) + 4))))) {
        var_v0 = (*((int *)(((signed char *)(&g_EffectTrackPool)) + 0))) + new_var;
    }
    return var_v0;
}
