#include "game/addr.h"
#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"
#include "game/heap_globals.h"
#include "game/libc_funcs.h"

void Heap_InitAll(
    int sysSize, int gameSize, int soundSize, int masterSize, int servantSize, int newWorkSize, int criSize, int arg7)
{
    char buf[128];
    if (0 < soundSize)
        Heap_Create(g_HeapSound, "SOUND", soundSize, 0);
    if (0 < newWorkSize)
        Heap_Create(g_HeapNewWork, "NewWork", newWorkSize, 0);
    if (0 < sysSize)
        Heap_Create(g_HeapSystem, "SYSTEM", sysSize, 0);
    else
        sprintf(buf, "Error Zero System Heap Size : %d\n", sysSize);
    if (0 < gameSize)
        Heap_Create(g_HeapGame, "GDATA", gameSize, 0);
    else
        sprintf(buf, "Error Zero Game Heap Size : %d\n", gameSize);
    if (0 < masterSize)
        Heap_Create(g_HeapMaster, "MASTER", masterSize, 0);
    else
        sprintf(buf, "Error Zero Game Heap Size : %d\n", masterSize);
    if (0 < servantSize)
        Heap_Create(g_HeapServant, "SERVANT", servantSize, 0);
    else
        sprintf(buf, "Error Zero Game Heap Size : %d\n", servantSize);
    if (0 < criSize)
        Heap_Create(g_HeapCri, "CRI", criSize, 0);
    else
        sprintf(buf, "Error Zero CRI Heap Size : %d\n", criSize);
}

void *Heap_Get(int index)
{
    void *heap = 0;
    if (index == HEAP_SOUND)
        heap = g_HeapSound;
    if (index == HEAP_NEW_WORK)
        heap = g_HeapNewWork;
    if (index == HEAP_SYSTEM)
        heap = g_HeapSystem;
    if (index == HEAP_GAME)
        heap = g_HeapGame;
    if (index == HEAP_MASTER)
        heap = g_HeapMaster;
    if (index == HEAP_SERVANT)
        heap = g_HeapServant;
    if (index == HEAP_CRI)
        heap = g_HeapCri;
    return heap;
}

void Heap_Create(void *heap, const char *name, int size, int unused)
{
    BlockHeap_Create((BlockHeap *)heap, size, 0);
}

void Heap_InitBlock(Addr block, Addr heap, Addr name, int size, int arg4)
{
    BlockHeap_Init((BlockHeap *)heap, (BlockHeapBlock *)block, size, 1);
}

void *Heap_NewOrFail(void *heap, Addr size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewFront((BlockHeap *)heap, size, align, file, line);
}

void *Heap_NewTaggedOrFail(void *heap, UAddr size, int x, int align, const char *file, int line)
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
