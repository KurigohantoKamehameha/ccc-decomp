#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"

extern "C" {
extern struct EffectTrackPool g_EffectTrackPool;

char *EffectTrackPool_InitList(char *base, int n, int arg2, int arg3)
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
}
