#include "game/edram_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern char g_EdramHeap[];
extern char D_FFFFF[];

void *Edram_New(unsigned int size, const char *file, int line)
{
    return Heap_NewOrFail(g_EdramHeap, size, (int)D_FFFFF, 0x10, file, line);
}
}
