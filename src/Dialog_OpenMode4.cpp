#include "game/dialog_funcs.h"

extern "C" void *FieldDialog_Get(int);
extern "C" void FieldDialog_OpenMode4(void *, int);

void Dialog_OpenMode4(int a)
{
    void *p = FieldDialog_Get(a);
    if (p)
        FieldDialog_OpenMode4(p, a);
}
