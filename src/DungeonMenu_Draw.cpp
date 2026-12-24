#include "game/dungeon_menu.h"
#include "game/mob.h"
#include "game/dungeon_menu_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
extern void MenuIndicator_Draw(void *);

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
    MenuIndicator_Draw(dungeonMenu->indicator);
    DungeonMenu_DrawHelp(dungeonMenu);
}
}
