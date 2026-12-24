#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct FieldDialog *g_FieldDialog;

bool FieldDialog_Create(int arg0, int arg1, int arg2, int arg3)
{
    if (!g_FieldDialog) {
        struct FieldDialog *r = 0;
        struct FieldDialog *p = (struct FieldDialog *)Mem_New(0x180);
        if (p) {
            FieldDialog_Ctor(p);
            r = p;
        }
        g_FieldDialog = r;
    }
    return g_FieldDialog != 0;
}
