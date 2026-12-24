#include "game/field_dialog_funcs.h"

extern "C" int g_FieldDialog;

int FieldDialog_Get(int arg0, int arg1, int arg2, int arg3)
{
    return g_FieldDialog;
}
