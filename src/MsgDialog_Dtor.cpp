#include "game/funcs.h"
#include "game/msg_dialog.h"
extern "C" char MsgDialog_vtable[1];

extern "C" void MsgDialog_Dtor(MsgDialog *msgDialog, int f)
{
    if (msgDialog) {
        msgDialog->vtable = MsgDialog_vtable;
        if (f & 1)
            Mem_Free(msgDialog);
    }
}
