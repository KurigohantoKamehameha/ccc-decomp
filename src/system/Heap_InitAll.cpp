#include "game/libc_funcs.h"
#include "game/heap_globals.h"

extern "C" {
void Heap_Create(char *, const char *, int, int);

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
}
