#include "game/save_menu.h"

extern void SaveMenu_UpdateMain(SaveMenu *);
extern void SaveMenu_UpdateTwoEntryMain(SaveMenu *);
extern void SaveMenu_UpdateAutoSave(SaveMenu *);
void SaveMenu_Update(SaveMenu *o)
{
    int m = o->f2A4;
    if (m == 1) SaveMenu_UpdateMain(o);
    else if (m == 0) SaveMenu_UpdateTwoEntryMain(o);
    else if (m == 2) SaveMenu_UpdateAutoSave(o);
}
