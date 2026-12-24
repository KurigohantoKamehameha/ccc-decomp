#include "game/advice_funcs.h"

struct O;
typedef void (O::*Fn)();

void Advice_CallState(const Advice *advice, Advice *advice2)
{
    if (*((const Fn *)advice))
        (((O *)advice2)->**((const Fn *)advice))();
}
