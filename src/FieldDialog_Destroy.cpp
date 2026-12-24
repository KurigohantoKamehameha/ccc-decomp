#include "game/task.h"
extern "C" Task *g_FieldDialog;

extern "C" void FieldDialog_Destroy(void)
{
    if (g_FieldDialog) {
        delete g_FieldDialog;
        g_FieldDialog = 0;
    }
}
