#include "game/dungeon_menu.h"
#include "game/mob.h"
#include "game/item_param.h"
#include "game/actor_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/item_funcs.h"
#include "game/master_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
extern "C" char D_089BBAEC[1];

void DungeonMenu_DrawHelp(DungeonMenu *shop)
{
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, D_089BBAEC);
    if (part == -1)
        return;
    switch (shop->helpMode) {
    case 1: {
        ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(shop->itemRow, 1, 0);
        if (!item)
            return;
        DungeonMenu_DrawTextAtPart(shop, ((Mob *)shop->mob), -1, part, 0.0f, 0.0f, item->help, -1, 0);
        break;
    }
    case 2: {
        int id = Master_GetEquipSkill(Actor_FindByKind(0), shop->skillRow, 1);
        DungeonMenu_DrawTextAtPart(shop, ((Mob *)shop->mob), -1, part, 0.0f, 0.0f, ChaData_Text4(id), -1, 0);
        break;
    }
    }
}
