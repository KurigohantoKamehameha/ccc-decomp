#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/heap_globals.h"

extern "C" {

void Mem_InitHeaps(void)
{
    Mem_InitHeapsStub();
    Heap_InitAll(0x400, 0x1067800, 0x80000, 0xE6666, 0x119999, 0x82000, 0xAF000, 0x500000);
    g_HeapsReady = (char *)Mem_NewFromHeap(1, 0x80000, 0x10);
}
}
