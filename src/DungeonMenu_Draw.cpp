#include "game/dungeon_menu.h"
#include "game/mob.h"

extern "C" {
extern void Mob_Draw(void *, float, float, int);
extern void DungeonMenu_DrawItemList(DungeonMenu *);
extern void DungeonMenu_DrawSkillList(DungeonMenu *);
extern void MenuIndicator_Draw(void *);
extern void DungeonMenu_DrawHelp(DungeonMenu *);

void DungeonMenu_Draw(DungeonMenu *t)
{
    int m;
    Mob_Draw(((Mob *)t->mob)->layout, 0.0f, 0.0f, 0);
    m = t->tab;
    if (m < 2) {
        if (m > 0)
            DungeonMenu_DrawItemList(t);
    } else if (m < 3) {
        DungeonMenu_DrawSkillList(t);
    }
    MenuIndicator_Draw(t->indicator);
    DungeonMenu_DrawHelp(t);
}
}
