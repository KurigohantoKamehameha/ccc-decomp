#include "game/msg_dialog_task.h"
#include "game/funcs.h"

static inline unsigned char Ready(MsgDialog *m)
{
    return m->active && m->finished;
}

extern "C" void MsgDialogTask_UpdateDialog(MsgDialogTask *w)
{
    if (w->busy && Ready(&w->dialog))
        MsgDialog_Update(&w->dialog);
}
