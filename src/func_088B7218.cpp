#include "game/layout_funcs.h"

extern "C" int func_088B7218(Layout *l, const char *name, const Vec2 *offset)
{
    int part = Layout_FindPart(l, name);
    if (part < 0)
        return 0;
    return func_088B71E4(l, part, offset);
}
