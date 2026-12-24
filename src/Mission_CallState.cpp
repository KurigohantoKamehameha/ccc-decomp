#include "game/mission_funcs.h"

struct O;
typedef void (O::*Fn)();

void Mission_CallState(const Mission *mission, Mission *mission2)
{
    if (*((const Fn *)mission))
        (((O *)mission2)->**((const Fn *)mission))();
}
