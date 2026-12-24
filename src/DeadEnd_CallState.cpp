#include "game/dead_end_funcs.h"

struct O;
typedef void (O::*Fn)();

void DeadEnd_CallState(const void *f, DeadEnd *deadEnd)
{
    if (*((const Fn *)f))
        (((O *)deadEnd)->**((const Fn *)f))();
}
