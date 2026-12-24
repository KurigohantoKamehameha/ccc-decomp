#include "game/day_end_funcs.h"

struct O;
typedef void (O::*Fn)();

void DayEnd_CallState(const void *f, DayEnd *dayEnd)
{
    if (*((const Fn *)f))
        (((O *)dayEnd)->**((const Fn *)f))();
}
