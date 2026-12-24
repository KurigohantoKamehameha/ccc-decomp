#include "game/status_menu_funcs.h"

struct O;
typedef void (O::*Fn)();

void StatusMenu_CallState(const void *f, StatusMenu *statusMenu)
{
    if (*((const Fn *)f))
        (((O *)statusMenu)->**((const Fn *)f))();
}
