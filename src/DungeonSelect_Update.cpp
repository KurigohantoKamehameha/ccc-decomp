#include "game/layout.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Sub {
    char p[8];
    unsigned char on;
} Sub;

extern void MenuIndicator_Update(void *);

void DungeonSelect_Update(DungeonSelect *dungeonSelect)
{
    Sub *s;
    DungeonSelect_CallState((char *)dungeonSelect + 0x110, dungeonSelect);
    FadeRect_Update((Rect *)((char *)dungeonSelect + 0x2C0));
    PopupDialog_Update((SvtSelect *)((char *)dungeonSelect + 0x190));
    Layout_Update((Layout *)((char *)dungeonSelect + 0x50));
    Layout_Update((Layout *)((char *)dungeonSelect + 0xB0));
    MenuIndicator_Update((char *)dungeonSelect + 0x130);
    s = ((Sub *)&dungeonSelect->cursor);
    if (s->on == 1)
        DungeonSelect_Detach();
}
}
