#include "game/dungeon_menu.h"
#include "game/mob.h"

extern "C" {
extern void Mob_Draw(void *, float, float, int);
extern void DungeonMenu_DrawItemList(DungeonMenu *);
extern void DungeonMenu_DrawSkillList(DungeonMenu *);
extern void MenuIndicator_Draw(void *);
extern void DungeonMenu_DrawHelp(DungeonMenu *);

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
