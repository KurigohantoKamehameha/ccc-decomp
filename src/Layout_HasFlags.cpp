#include "game/layout_funcs.h"

extern "C" int Layout_HasFlags(Layout *layout, unsigned int flags)
{
    return (layout->flags & flags) != 0;
}
