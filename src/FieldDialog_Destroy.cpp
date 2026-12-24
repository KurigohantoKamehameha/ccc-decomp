#include "game/task.h"
#include "game/field_dialog_funcs.h"
#include "game/field_dialog_globals.h"

void FieldDialog_Destroy(void)
{
    if (((Task *)g_FieldDialog)) {
        delete ((Task *)g_FieldDialog);
        g_FieldDialog = 0;
    }
}
