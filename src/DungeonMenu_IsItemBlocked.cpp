#include "game/dungeon_menu_funcs.h"

int DungeonMenu_IsItemBlocked(DungeonMenu *dungeonMenu, int a, int b)
{
    if (DungeonMenu_IsBlockedByFlag3E(a, b))
        return 1;
    if (DungeonMenu_IsBlockedByFlag42(a, b))
        return 1;
    return 0;
}
