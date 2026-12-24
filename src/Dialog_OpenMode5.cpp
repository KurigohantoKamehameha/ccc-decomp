#include "game/dialog_funcs.h"

extern "C" int FieldDialog_Get();
extern "C" int FieldDialog_OpenMode5(int, int, int);

void Dialog_OpenMode5(int p0, int p1)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_OpenMode5(r0, p0, p1);
    return;
}
