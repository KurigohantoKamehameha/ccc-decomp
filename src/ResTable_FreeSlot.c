#include "game/funcs.h"
#include "game/protos.h"
typedef struct E { int file; int f4; int f8; int fC; } E;
extern E g_ResTable[];

void ResTable_FreeSlot(int i)
{
    E *e = &g_ResTable[i];
    if (e->fC) {
        Mem_FreeHeap3(e->fC);
        if (e->file) {
            E *f = e;
            File_Free(f->file);
        }
        e->fC = 0;
        e->f4 = -1;
        e->f8 = 0;
    }
}
