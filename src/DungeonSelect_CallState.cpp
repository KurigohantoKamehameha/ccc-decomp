#include "game/dungeon_select_funcs.h"

struct O;
typedef void (O::*Fn)();

void DungeonSelect_CallState(const void *f, DungeonSelect *dungeonSelect)
{
    if (*((const Fn *)f))
        (((O *)dungeonSelect)->**((const Fn *)f))();
}
