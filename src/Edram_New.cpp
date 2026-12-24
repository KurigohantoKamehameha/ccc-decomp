#include "game/edram_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern char g_EdramHeap[];

void *Edram_New(unsigned int size, const char *file, int line)
{
    return Heap_NewOrFail(g_EdramHeap, size, 0xFFFFF, 0x10, file, line);
}
}
