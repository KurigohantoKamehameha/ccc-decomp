#include "game/msg_dialog.h"
#include "game/msg_dialog_funcs.h"

extern "C" int sceUtilityMsgDialogUpdate(int, int);

void MsgDialog_Update(MsgDialog *msgDialog)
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
