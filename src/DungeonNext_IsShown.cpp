#include "game/dungeon_next.h"
#include "game/dungeon_next_funcs.h"

unsigned char DungeonNext_IsShown(DungeonNext *next)
{
    return next->visible;
}
