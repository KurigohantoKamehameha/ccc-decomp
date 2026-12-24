#include "game/install.h"
#include "game/install_funcs.h"
#include "game/mem_funcs.h"

void Install_Dtor(Install *p0, int p1)
{
    if (!(p0 == 0)) {
        if (!(((int)p0->entries) == 0)) {
            Mem_FreeHeap3(p0->entries);
            p0->entries = (void *)(0);
        }
        if (!((p1 & 0x1) == 0)) {
            Mem_Free(p0);
        }
    }
    return;
}
