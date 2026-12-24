#include "game/edram_funcs.h"
#include "game/heap_funcs.h"
#include "game/edram_globals.h"

extern "C" {

int Edram_GetFreeSize(void)
{
    return Heap_GetFreeSize(g_EdramHeap);
}
}
