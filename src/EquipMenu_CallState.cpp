#include "game/equip_menu_funcs.h"

struct O;
typedef void (O::*Fn)();

void EquipMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
