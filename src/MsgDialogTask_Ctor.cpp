#include "game/funcs.h"
#include "game/msg_dialog_task.h"

struct M {
    unsigned char b0, b1;
    char p[2];
};

extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Ctor(M *);

extern "C" MsgDialogTask *MsgDialogTask_Ctor(MsgDialogTask *w)
{
    Task_Ctor(w, 0);
    w->vtable = MsgDialogTask_vtable;
    MsgDialog_Ctor(((M *)&w->dialog));
    w->busy = 0;
    return w;
}
