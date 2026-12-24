#include "game/funcs.h"
extern "C" int Script_Release(int);

extern "C" void Script_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Script_Release(p0);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}
