#include "game/msg_dialog.h"
#include "game/funcs.h"
#include "game/msg_dialog_task.h"
extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Dtor(MsgDialog *, int);

extern "C" void MsgDialogTask_Dtor(MsgDialogTask *w, int flag)
{
    if (w) {
        w->vtable = MsgDialogTask_vtable;
        MsgDialog_Dtor(&w->dialog, 2);
        Task_Dtor(w, 0);
        if (flag & 1)
            Mem_Free(w);
    }
}
