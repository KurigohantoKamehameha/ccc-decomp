#define LAYOUT_BOOL
#include "game/layout_funcs.h"

extern "C" bool Layout_ShowPart(Layout *l, int part, bool show)
{
    MobPart *task = Layout_GetPart(l, part);
    if (!task)
        return false;
    if (show == true)
        task->flags &= ~4;
    else
        task->flags |= 4;
    return true;
}
