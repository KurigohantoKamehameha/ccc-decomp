#include "game/save.h"
#include "game/field_dialog_funcs.h"
extern "C" int PopupDialog_SetNoPause(int, int);
extern "C" int PopupDialog_SetMode(int, int);
extern "C" int PopupDialog_SetText(int, int, int);

int FieldDialog_OpenMode6(int p0, int p1, int p2)
{
    PopupDialog_SetNoPause((p0 + 80), 0);
    PopupDialog_SetMode((p0 + 80), 0x6);
    PopupDialog_SetText((p0 + 80), p1, 0);
    int r3 = PopupDialog_SetText((p0 + 80), p2, 0x1);
    g_GameState.flags = (g_GameState.flags | 0x100000);
    return r3;
}
