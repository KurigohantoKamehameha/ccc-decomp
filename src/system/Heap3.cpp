#include "game/addr.h"
#include "game/heap3_funcs.h"
#include "game/heap3_globals.h"
#include "game/heap_funcs.h"

void *Heap3_NewTagged(int size, int tagged)
{
    if (tagged)
        return Heap_NewTaggedOrFail(
            Heap_Get(HEAP_GAME), size, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
    return Heap_NewOrFail(
        Heap_Get(HEAP_GAME), size, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

static inline void *New(Addr size, const char *file, int tagged)
{
    if (tagged)
        return Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), size, 2, 0x10, file, 0x9E);
    return Heap_NewOrFail(Heap_Get(HEAP_GAME), size, 2, 0x10, file, 0x9D);
}

void *Heap3_NewArrayTagged(Addr size, int tagged)
{
    return New(size, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", tagged);
}

void Heap3_Delete(void *ptr)
{
    Heap_FreeOrFail(Heap_Get(HEAP_GAME), ptr);
}
