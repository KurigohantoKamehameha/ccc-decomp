#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"
#include "game/heap_globals.h"

void *Heap_Get(int i)
{
    void *h = 0;
    if (i == 0)
        h = g_HeapSound;
    if (i == 1)
        h = g_HeapNewWork;
    if (i == 2)
        h = g_HeapSystem;
    if (i == 3)
        h = g_HeapGame;
    if (i == 4)
        h = g_HeapMaster;
    if (i == 5)
        h = g_HeapServant;
    if (i == 6)
        h = g_HeapCri;
    return h;
}

void Heap_Create(int a, int b, int c)
{
    BlockHeap_Create((BlockHeap *)a, c, 0);
}

void Heap_InitBlock(int a, int b, int c, int d, int arg4)
{
    BlockHeap_Init((BlockHeap *)b, (BlockHeapBlock *)a, d, 1);
}

void *Heap_NewOrFail(void *h, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewFront((BlockHeap *)h, size, align, file, line);
}

void *Heap_NewTaggedOrFail(void *h, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewBack((BlockHeap *)h, size, align, file, line);
}

void Heap_FreeOrFail(void *h, void *p)
{
    BlockHeap_Free(h, p);
}

int Heap_GetFreeSize(void *h)
{
    return BlockHeap_GetFreeSize((BlockHeap *)h);
}
