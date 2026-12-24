#include "game/save_menu_funcs.h"

struct O;
typedef void (O::*Fn)();

void SaveMenu_CallState(const void *f, Panel *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
