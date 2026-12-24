#include "game/task.h"
extern "C" Task *g_FieldDialog;

extern "C" void FieldDialog_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldDialog) {
        delete g_FieldDialog;
        g_FieldDialog = 0;
    }
}
