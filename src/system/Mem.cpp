#include "game/heap3_globals.h"
#include "game/heap_funcs.h"
#include "game/heap_globals.h"
#include "game/mem_funcs.h"

void Mem_InitHeaps(void)
{
    Mem_InitHeapsStub();
    Heap_InitAll(0x400, 0x1067800, 0x80000, 0xE6666, 0x119999, 0x82000, 0xAF000, 0x500000);
    g_EffectWorkMemory = (char *)Mem_NewFromHeap(HEAP_NEW_WORK, 0x80000, 0x10);
}

void *Mem_New(unsigned int size)
{
    return Heap_NewOrFail(
        Heap_Get(HEAP_GAME), size, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

void *Mem_NewArray(unsigned int size)
{
    return Heap_NewOrFail(
        Heap_Get(HEAP_GAME), size, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

void Mem_Free(void *ptr)
{
    Heap_FreeOrFail(Heap_Get(HEAP_GAME), ptr);
}

void Mem_FreeHeap3(void *ptr)
{
    Heap_FreeOrFail(Heap_Get(HEAP_GAME), ptr);
}

// Has no return: the caller finds the result of Heap_NewOrFail still in the register.
void *Mem_NewFromHeap(int heap, unsigned int size, int align)
{
    Heap_NewOrFail(Heap_Get(heap), size, 1, align, "p:/Game2/Fate/Fate/IePSPlib/IePSPAllocMng.cpp", 0x123);
}

void Mem_InitHeapsStub(void)
{
}
