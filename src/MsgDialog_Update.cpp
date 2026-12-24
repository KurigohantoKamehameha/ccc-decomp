#include "game/msg_dialog.h"

extern "C" int sceUtilityMsgDialogUpdate(int, int);

extern "C" void MsgDialog_Update(MsgDialog *p0)
{
    if (p0->active == 0) {
        return;
    }
    if (p0->finished == 0) {
        return;
    }
    sceUtilityMsgDialogUpdate(0x2, p0->active);
    return;
}
