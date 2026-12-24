#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern const char D_089BE000[1];

void *Heap3_NewTagged(int size, int tagged)
{
    if (tagged)
        return Heap_NewTaggedOrFail(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9E);
    return Heap_NewOrFail(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9D);
}
}
