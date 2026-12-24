#include "game/edram_funcs.h"
#include "game/heap_funcs.h"
#include "game/edram_globals.h"

extern "C" {

void Edram_Delete(void *p)
{
    Heap_FreeOrFail(g_EdramHeap, p);
}
}
