#include "game/task.h"
#include "game/field_dialog_funcs.h"
extern "C" Task *g_FieldDialog;

void FieldDialog_Destroy(void)
{
    if (g_FieldDialog) {
        delete g_FieldDialog;
        g_FieldDialog = 0;
    }
}
