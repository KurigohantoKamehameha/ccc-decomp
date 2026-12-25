#include "game/edram_funcs.h"
#include "game/edram_globals.h"
#include "game/heap_funcs.h"

extern "C" {
extern char D_EC000[];
unsigned int sceGeEdramGetAddr(void);
extern const char D_089BE0B0[];
}

void Edram_Init(void)
{
    g_EdramHeapBase = (char *)((unsigned int)D_EC000 + sceGeEdramGetAddr());
    Edram_InitHeap();
}

void Edram_InitHeap(void)
{
    Heap_InitBlock((int)g_EdramHeapBase, (int)g_EdramHeap, (int)D_089BE0B0, 0xE0000, 0);
}

void *Edram_New(unsigned int size, const char *file, int line)
{
    return Heap_NewOrFail(g_EdramHeap, size, 0xFFFFF, 0x10, file, line);
}

void Edram_Delete(void *ptr)
{
    Heap_FreeOrFail(g_EdramHeap, ptr);
}

int Edram_GetFreeSize(void)
{
    return Heap_GetFreeSize(g_EdramHeap);
}
