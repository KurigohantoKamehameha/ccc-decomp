#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
extern struct EmitterPool g_EmitterPool;

char *EmitterPool_InitList(char *base, int n, int arg2, int arg3)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + n * 0xFC;
    g_EmitterPool.items = (struct Emitter *)base;
    g_EmitterPool.capacity = n;
    g_EmitterPool.count = 0;
    g_EmitterPool.last = 0;
    for (i = 0; i < n; i++)
        Emitter_Clear(&g_EmitterPool.items[i]);
    return end;
}
}
