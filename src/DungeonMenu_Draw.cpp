#include "game/dungeon_menu.h"
#include "game/mob.h"
#include "game/dungeon_menu_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
void DungeonMenu_Draw(DungeonMenu *dungeonMenu)
{
    int m;
    Mob_Draw(((Mob *)dungeonMenu->mob)->layout, 0.0f, 0.0f, 0);
    m = dungeonMenu->tab;
    if (m < 2) {
        if (m > 0)
            DungeonMenu_DrawItemList(dungeonMenu);
    } else if (m < 3) {
        DungeonMenu_DrawSkillList(dungeonMenu);
    }
    MenuIndicator_Draw((Layout *)dungeonMenu->indicator);
    DungeonMenu_DrawHelp(dungeonMenu);
}
}
