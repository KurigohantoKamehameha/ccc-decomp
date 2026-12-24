#include "game/layout.h"
#include "game/dungeon_select.h"

extern "C" {
typedef struct Sub {
    char p[8];
    unsigned char on;
} Sub;

extern void DungeonSelect_CallState(void *, DungeonSelect *);
extern void FadeRect_Update(void *);
extern void PopupDialog_Update(void *);
extern void Layout_Update(Layout *);
extern void MenuIndicator_Update(void *);
extern void DungeonSelect_Detach(void);

void DungeonSelect_Update(DungeonSelect *dungeonSelect)
{
    Sub *s;
    DungeonSelect_CallState((char *)dungeonSelect + 0x110, dungeonSelect);
    FadeRect_Update((char *)dungeonSelect + 0x2C0);
    PopupDialog_Update((char *)dungeonSelect + 0x190);
    Layout_Update((Layout *)((char *)dungeonSelect + 0x50));
    Layout_Update((Layout *)((char *)dungeonSelect + 0xB0));
    MenuIndicator_Update((char *)dungeonSelect + 0x130);
    s = ((Sub *)&dungeonSelect->cursor);
    if (s->on == 1)
        DungeonSelect_Detach();
}
}
