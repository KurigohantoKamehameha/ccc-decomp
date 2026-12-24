#include "game/funcs.h"
extern "C" int InfoMatrixRules_Dtor(int, int);

extern "C" void InfoMatrixGroups_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    InfoMatrixRules_Dtor((p0 + 548), 2);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}
