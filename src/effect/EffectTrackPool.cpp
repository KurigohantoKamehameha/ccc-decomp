#include "game/effect_track.h"
#include "game/effect_track_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"

char *EffectTrackPool_InitList(char *base, int capacity)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + capacity * 0x4C;
    g_EffectTrackPool.items = (struct EffectTrack *)base;
    g_EffectTrackPool.capacity = capacity;
    g_EffectTrackPool.count = 0;
    g_EffectTrackPool.last = 0;
    for (i = 0; i < capacity; i++)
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

void EffectTrackPool_FreeIndex(int index)
{
    if (index >= 0 && index < g_EffectTrackPool.capacity) {
        g_EffectTrackPool.last = index;
        func_08955060_Fail((Item *)&g_EffectTrackPool.items[index]);
        if (g_EffectTrackPool.count > 0)
            g_EffectTrackPool.count--;
    }
}

int EffectTrackPool_Init(int base, int capacity)
{
    return (int)EffectTrackPool_InitList((char *)base, capacity);
}

struct I {
    int v;

    I(int x) : v(x) {}
};

int EffectTrackPool_New(int data, int entry)
{
    I hb(entry);
    I ha(data);
    EffectTrack *track = EffectTrackPool_Take();
    entry = hb.v;
    data = ha.v;
    if (track) {
        EffectTrack_Setup(track, data, (unsigned short *)entry);
        return track->id;
    }
    return -1;
}

void EffectTrackPool_Free(int index)
{
    EffectTrackPool_FreeIndex(((index << 16) >> 16));
}

int EffectTrackPool_Get(int index)
{
    int result;
    int offset;
    offset = ((short)index) * 0x4C;
    result = 0;
    if ((((short)index) >= 0) && (((short)index) < (*((int *)(((signed char *)(&g_EffectTrackPool)) + 4))))) {
        result = (*((int *)(((signed char *)(&g_EffectTrackPool)) + 0))) + offset;
    }
    return result;
}
