#include "game/dungeon_menu_funcs.h"
#include "game/flag_funcs.h"
#include "game/item_funcs.h"
#include "game/story_flags.h"

int DungeonMenu_IsBlockedByFlag42(int arg0, int arg1)
{
    int r0 = Item_IsInFlag42List(arg0, arg1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Flag_Get(FLAG_ITEMS_LOCKED);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}
