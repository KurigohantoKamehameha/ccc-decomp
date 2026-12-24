#include "game/dungeon_menu.h"
#include "game/item_param.h"
extern "C" ItemParam *Item_GetOwnedInCategory(int, int, int);
extern "C" int DungeonMenu_IsItemBlocked(DungeonMenu *, int, int);
extern "C" int DungeonMenu_CanApplyEffect(DungeonMenu *, int, int);

extern "C" int DungeonMenu_CanUseItem(DungeonMenu *p0)
{
    ItemParam *r0 = Item_GetOwnedInCategory(p0->itemRow, 0x1, 0);
    if (r0 == 0) {
        return 0;
    }
    int r1 = DungeonMenu_IsItemBlocked(p0, r0->category, r0->id);
    if (r1 != 0) {
        return 0;
    }
    int r2 = DungeonMenu_CanApplyEffect(p0, r0->effectOp, r0->target);
    return r2;
}
