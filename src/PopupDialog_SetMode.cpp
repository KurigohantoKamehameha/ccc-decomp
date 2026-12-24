#include "game/popup_dialog.h"
#include "game/file_ref_funcs.h"
#include "game/popup_dialog_funcs.h"

extern "C" {
extern int g_DialogText, g_DialogTextSize;

void PopupDialog_SetMode(PopupDialog *menu, int mode)
{
    if (menu->mode == mode)
        return;
    menu->mode = mode;
    switch (menu->mode) {
    case 0:
        menu->choice = -1;
        break;
    case 1:
        menu->choice = -1;
        break;
    case 2:
        menu->choice = -1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        menu->choice = menu->mode != 3;
        FileRef_Set(menu, g_DialogText, g_DialogTextSize);
        break;
    }
}
}
