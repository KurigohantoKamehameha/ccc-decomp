#include "game/msg_dialog.h"

extern "C" int sceUtilityMsgDialogUpdate(int, int);

extern "C" void MsgDialog_Update(MsgDialog *msgDialog)
{
    if (msgDialog->active == 0) {
        return;
    }
    if (msgDialog->finished == 0) {
        return;
    }
    sceUtilityMsgDialogUpdate(0x2, msgDialog->active);
    return;
}
