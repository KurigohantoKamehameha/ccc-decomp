#include "game/edram_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern char g_EdramHeap[];

void Edram_Delete(void *p)
{
    Heap_FreeOrFail(g_EdramHeap, p);
}
}
