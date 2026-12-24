#include "game/shop_funcs.h"

struct O;
typedef void (O::*Fn)();

void Shop_CallState(const void *f, Menu *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
