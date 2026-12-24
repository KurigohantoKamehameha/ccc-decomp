#include "game/funcs.h"
#include "game/msg_dialog.h"
extern "C" char MsgDialog_vtable[1];

extern "C" void MsgDialog_Dtor(struct MsgDialog *t, int f)
{
    if (t) {
        t->vtable = MsgDialog_vtable;
        if (f & 1)
            Mem_Free(t);
    }
}
