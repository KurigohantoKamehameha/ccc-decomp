#include "game/save_menu.h"

extern "C" {
extern void SaveMenu_UpdateMain(SaveMenu *);
extern void SaveMenu_UpdateTwoEntryMain(SaveMenu *);
extern void SaveMenu_UpdateAutoSave(SaveMenu *);

void SaveMenu_Update(SaveMenu *menu)
{
    int m = menu->view;
    if (m == 1)
        SaveMenu_UpdateMain(menu);
    else if (m == 0)
        SaveMenu_UpdateTwoEntryMain(menu);
    else if (m == 2)
        SaveMenu_UpdateAutoSave(menu);
}
}
