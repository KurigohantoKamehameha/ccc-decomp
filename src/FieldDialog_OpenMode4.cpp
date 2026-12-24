#include "game/save.h"
#include "game/field_dialog_funcs.h"
extern "C" int PopupDialog_SetNoPause(int, int);
extern "C" int PopupDialog_SetMode(int, int);
extern "C" int PopupDialog_SetText(int, int, int);

int FieldDialog_OpenMode4(int p0, int p1)
{
    PopupDialog_SetNoPause((p0 + 80), 0);
    PopupDialog_SetMode((p0 + 80), 0x4);
    int r2 = PopupDialog_SetText((p0 + 80), p1, 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
    return r2;
}
