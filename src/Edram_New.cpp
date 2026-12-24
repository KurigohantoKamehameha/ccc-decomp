#include "game/edram_funcs.h"
#include "game/heap_funcs.h"
#include "game/edram_globals.h"

extern "C" {

void *Edram_New(unsigned int size, const char *file, int line)
{
    return Heap_NewOrFail(g_EdramHeap, size, 0xFFFFF, 0x10, file, line);
}
}
