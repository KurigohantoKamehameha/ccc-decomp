#include "game/save.h"
#include "game/field_dialog.h"
extern "C" int PopupDialog_SetNoPause(void *, int);
extern "C" int PopupDialog_SetMode(void *, int);
extern "C" int PopupDialog_SetText(void *, int, int);

extern "C" int FieldDialog_Open(FieldDialog *p0, int p1, int p2, int p3)
{
    PopupDialog_SetNoPause(((char *)p0 + 80), p2);
    PopupDialog_SetMode(((char *)p0 + 80), p3);
    int r2 = PopupDialog_SetText(((char *)p0 + 80), p1, 0);
    p0->f168 = -1;
    p0->f16C = -1;
    g_GameState.flags = (g_GameState.flags | 0x100000);
    return r2;
}
