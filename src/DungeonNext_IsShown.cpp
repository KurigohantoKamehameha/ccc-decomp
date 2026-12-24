#include "game/dungeon_next.h"

extern "C" unsigned char DungeonNext_IsShown(DungeonNext *next)
{
    return next->visible;
}
