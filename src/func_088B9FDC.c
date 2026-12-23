#include "game/layout_funcs.h"

void func_088B9FDC(Mob *mob, const char *name, const MobPart *task)
{
    if (task) {
        MobPart *p = Layout_FindPartPtr(mob, name);
        if (p)
            *p = *task;
    }
}
