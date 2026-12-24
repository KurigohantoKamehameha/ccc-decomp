#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    char pad00[0xFC];
    int mode;
    int field100;
    int selection;
} Menu;

extern int g_DialogText, g_DialogTextSize;

void PopupDialog_SetMode(Menu *menu, int mode)
{
    if (menu->mode == mode) return;
    menu->mode = mode;
    switch (menu->mode) {
    case 0:
        menu->selection = -1;
        break;
    case 1:
        menu->selection = -1;
        break;
    case 2:
        menu->selection = -1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        menu->selection = menu->mode != 3;
        FileRef_Set(menu, g_DialogText, g_DialogTextSize);
        break;
    }
}
