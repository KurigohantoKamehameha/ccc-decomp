#include "game/dialog_funcs.h"

extern "C" int FieldDialog_Get();
extern "C" int FieldDialog_OpenItem(int, int, int, int);

void Dialog_OpenItem(int p0, int p1, int p2)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_OpenItem(r0, p0, p1, p2);
    return;
}
