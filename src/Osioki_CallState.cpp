#include "game/osioki_funcs.h"

struct O;
typedef void (O::*Fn)();

void Osioki_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
