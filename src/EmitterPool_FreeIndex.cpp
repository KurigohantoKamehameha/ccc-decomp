#include "game/emitter.h"

extern "C" {
typedef struct Item {
    int f[0x3F];
} Item;

extern EmitterPool g_EmitterPool;
void EmitterPool_FreeIndexStub(short);
void Elem_ClearNoFail(Item *);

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
