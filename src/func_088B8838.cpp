#include "game/layout_funcs.h"

extern "C" int func_088B8838(Layout *l, unsigned int flags)
{
    return (l->flags & flags) != 0;
}
