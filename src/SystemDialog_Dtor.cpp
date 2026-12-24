#include "game/funcs.h"
#include "game/system_dialog.h"
extern "C" char SystemDialog_vtable[1];
extern "C" int g_SystemDialog;

extern "C" void SystemDialog_Dtor(struct SystemDialog *t, int f)
{
    if (t) {
        t->vtable = (void *)SystemDialog_vtable;
        g_SystemDialog = 0;
        t->saveDialog = (void *)0;
        t->msgDialog = (void *)0;
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
