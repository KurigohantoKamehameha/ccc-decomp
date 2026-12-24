#include "game/edram_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern char g_EdramHeap[];

int Edram_GetFreeSize(void)
{
    return Heap_GetFreeSize(g_EdramHeap);
}
}
