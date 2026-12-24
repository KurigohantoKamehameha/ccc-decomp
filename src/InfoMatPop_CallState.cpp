#include "game/info_mat_pop_funcs.h"

struct O;
typedef void (O::*Fn)();

void InfoMatPop_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
