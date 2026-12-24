#include "game/heap_funcs.h"

extern "C" char g_HeapSound[], g_HeapNewWork[], g_HeapSystem[], g_HeapGame[], g_HeapMaster[], g_HeapServant[],
    g_HeapCri[];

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
