#include "game/prop_table_funcs.h"

extern "C" int FieldModel_SetLoop(int, int);

void PropTable_SetModelLoop(int p0, int p1, int arg2, int arg3)
{
    int r0 = PropTable_Get(p0);
    if (r0 == 0) {
        return;
    }
    FieldModel_SetLoop(r0, p1);
    return;
}
