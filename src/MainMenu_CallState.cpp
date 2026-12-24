#include "game/main_menu_funcs.h"

struct O;
typedef void (O::*Fn)();

void MainMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
