#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"
#include "game/heap_globals.h"

void *Heap_Get(int index)
{
    void *heap = 0;
    if (index == 0)
        heap = g_HeapSound;
    if (index == 1)
        heap = g_HeapNewWork;
    if (index == 2)
        heap = g_HeapSystem;
    if (index == 3)
        heap = g_HeapGame;
    if (index == 4)
        heap = g_HeapMaster;
    if (index == 5)
        heap = g_HeapServant;
    if (index == 6)
        heap = g_HeapCri;
    return heap;
}

void Heap_Create(int heap, int name, int size)
{
    BlockHeap_Create((BlockHeap *)heap, size, 0);
}

void Heap_InitBlock(int block, int heap, int name, int size, int arg4)
{
    BlockHeap_Init((BlockHeap *)heap, (BlockHeapBlock *)block, size, 1);
}

void *Heap_NewOrFail(void *heap, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewFront((BlockHeap *)heap, size, align, file, line);
}

void *Heap_NewTaggedOrFail(void *heap, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewBack((BlockHeap *)heap, size, align, file, line);
}

void Heap_FreeOrFail(void *heap, void *ptr)
{
    BlockHeap_Free(heap, ptr);
}

int Heap_GetFreeSize(void *heap)
{
    return BlockHeap_GetFreeSize((BlockHeap *)heap);
}
