#include "game/system_dialog.h"
#include "game/mem_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/task_funcs.h"
extern "C" char SystemDialog_vtable[1];
extern "C" int g_SystemDialog;

void SystemDialog_Dtor(SystemDialog *systemDialog, int f)
{
    if (systemDialog) {
        systemDialog->vtable = (void *)SystemDialog_vtable;
        g_SystemDialog = 0;
        systemDialog->saveDialog = (void *)0;
        systemDialog->msgDialog = (void *)0;
        Task_Dtor((Task *)systemDialog, 0);
        if (f & 1)
            Mem_Free(systemDialog);
    }
}
