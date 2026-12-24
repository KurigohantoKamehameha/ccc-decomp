#include "game/edram_funcs.h"
#include "game/heap_funcs.h"

extern "C" {
extern char *g_EdramHeapBase;
extern char g_EdramHeap[];
extern const char D_089BE0B0[];

void Edram_InitHeap(void)
{
    Heap_InitBlock((int)g_EdramHeapBase, (int)g_EdramHeap, (int)D_089BE0B0, 0xE0000, 0);
}
}
