#include "game/dungeon_menu.h"
#include "game/mob.h"
#include "game/item_param.h"
#include "game/actor_funcs.h"
extern "C" char D_089BBAEC[1];
extern "C" int Mob_FindPart(void *, const char *);
extern "C" ItemParam *Item_GetOwnedInCategory(int, int, int *);
extern "C" int Master_GetEquipSkill(void *, int, int);
extern "C" const char *ChaData_Text4(int);
extern "C" void DungeonMenu_DrawTextAtPart(DungeonMenu *, Mob *, int, int, float, float, const char *, int, int);

extern "C" void DungeonMenu_DrawHelp(DungeonMenu *shop)
{
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, D_089BBAEC);
    if (part == -1)
        return;
    switch (shop->helpMode) {
    case 1: {
        ItemParam *item = Item_GetOwnedInCategory(shop->itemRow, 1, 0);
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
