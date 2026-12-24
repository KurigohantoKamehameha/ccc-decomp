#include "game/msg_dialog_task.h"
#include "game/funcs.h"
extern "C" void MsgDialogTask_End(MsgDialogTask *);

extern "C" void MsgDialogTask_Update(MsgDialogTask *w)
{
    if (w->busy) {
        MsgDialog_Finish(&w->dialog);
        if (!w->dialog.active)
            MsgDialogTask_End(w);
    }
}
