#include "game/dungeon_menu.h"

typedef struct L { int a; void *h; } L;

extern void Mob_Draw(void *, float, float, int);
extern void DungeonMenu_DrawItemList(DungeonMenu *);
extern void DungeonMenu_DrawSkillList(DungeonMenu *);
extern void MenuIndicator_Draw(void *);
extern void DungeonMenu_DrawHelp(DungeonMenu *);
void DungeonMenu_Draw(DungeonMenu *t)
{
    int m;
    Mob_Draw(((L *)t->mob)->h, 0.0f, 0.0f, 0);
    m = t->fBC;
    if (m < 2) {
        if (m > 0) DungeonMenu_DrawItemList(t);
    } else if (m < 3) {
        DungeonMenu_DrawSkillList(t);
    }
    MenuIndicator_Draw(t->f50);
    DungeonMenu_DrawHelp(t);
}
