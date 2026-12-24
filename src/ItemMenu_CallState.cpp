#include "game/item_menu_funcs.h"

struct O;
typedef void (O::*Fn)();

void ItemMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
