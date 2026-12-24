#include "game/save.h"
#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
extern "C" int PopupDialog_SetNoPause(void *, int);
extern "C" int PopupDialog_SetMode(void *, int);
extern "C" int PopupDialog_SetText(void *, int, int);

int FieldDialog_Open(FieldDialog *fieldDialog, int p1, int p2, int p3)
{
    PopupDialog_SetNoPause(((char *)fieldDialog + 80), p2);
    PopupDialog_SetMode(((char *)fieldDialog + 80), p3);
    int r2 = PopupDialog_SetText(((char *)fieldDialog + 80), p1, 0);
    fieldDialog->f168 = -1;
    fieldDialog->f16C = -1;
    g_GameState.flags = (g_GameState.flags | 0x100000);
    return r2;
}
