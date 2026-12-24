#include "game/funcs.h"
extern "C" {
typedef struct Cfg { int v[7]; } Cfg;
typedef struct Save { char p[0x40]; Cfg cfg; char p5C[0xAC - 0x5C]; int lang; } Save;
extern void Mem_InitHeapsStub(void);
extern void *Mem_NewFromHeap(int, unsigned int, int);
extern void *g_HeapsReady;

void Mem_InitHeaps(void)
{
    Mem_InitHeapsStub();
    Heap_InitAll(0x400, 0x1067800, 0x80000, 0xE6666, 0x119999, 0x82000, 0xAF000, 0x500000);
    g_HeapsReady = Mem_NewFromHeap(1, 0x80000, 0x10);
}

}
