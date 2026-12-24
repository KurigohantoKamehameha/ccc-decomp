#include "game/dialog_funcs.h"

extern "C" int FieldDialog_Get();
extern "C" int FieldDialog_Open(int, int, int, int);
extern "C" int FieldDialog_SetText(int, int, int);

void Dialog_OpenMode2(int p0, int p1, int p2)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_Open(r0, p0, p2, 0x2);
    FieldDialog_SetText(r0, p1, 0x1);
    return;
}
