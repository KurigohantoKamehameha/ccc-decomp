#include "game/dungeon_menu.h"
#include "game/item_param.h"
extern "C" ItemParam *Item_GetOwnedInCategory(int, int, int);
extern "C" int DungeonMenu_IsItemBlocked(DungeonMenu *, int, int);
extern "C" int DungeonMenu_CanApplyEffect(DungeonMenu *, int, int);

extern "C" int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu)
{
    ItemParam *r0 = Item_GetOwnedInCategory(dungeonMenu->itemRow, 0x1, 0);
    if (r0 == 0) {
        return 0;
    }
    int r1 = DungeonMenu_IsItemBlocked(dungeonMenu, r0->category, r0->id);
    if (r1 != 0) {
        return 0;
    }
    int r2 = DungeonMenu_CanApplyEffect(dungeonMenu, r0->effectOp, r0->target);
    return r2;
}
