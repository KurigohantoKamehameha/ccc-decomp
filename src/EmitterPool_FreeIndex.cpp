#include "game/emitter.h"
#include "game/elem_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pool_globals.h"

extern "C" {
typedef struct Item {
    int f[0x3F];
} Item;

void EmitterPool_FreeIndex(int i)
{
    if (i >= 0 && i < g_EmitterPool.capacity) {
        EmitterPool_FreeIndexStub(i);
        g_EmitterPool.last = i;
        Elem_ClearNoFail((Item *)&g_EmitterPool.items[i]);
        if (g_EmitterPool.count > 0)
            g_EmitterPool.count--;
    }
}
}
