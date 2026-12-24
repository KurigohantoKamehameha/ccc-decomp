#include "game/dungeon_menu.h"
#include "game/item_param.h"
#include "game/dungeon_menu_funcs.h"
#include "game/item_funcs.h"

int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu)
{
    ItemParam *r0 = (ItemParam *)Item_GetOwnedInCategory(dungeonMenu->itemRow, 0x1, 0);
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
