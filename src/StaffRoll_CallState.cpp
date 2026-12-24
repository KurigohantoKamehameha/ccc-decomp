#include "game/staff_roll_funcs.h"

struct O;
typedef void (O::*Fn)();

void StaffRoll_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
