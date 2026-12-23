#include "game/layout_funcs.h"

extern "C" int Layout_HasFlags(Layout *l, unsigned int flags)
{
    return (l->flags & flags) != 0;
}
