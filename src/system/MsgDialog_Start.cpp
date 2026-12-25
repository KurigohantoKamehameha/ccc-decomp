#include "game/msg_dialog.h"
#include "game/msg_dialog_funcs.h"

extern "C" {
int sceUtilityMsgDialogInitStart(void *params);

int MsgDialog_Start(MsgDialog *msgDialog, MsgDialogInfo params)
{
    msgDialog->pressedButton = 0;
    if (msgDialog->active)
        return 0;
    MsgDialog_SetupParams(msgDialog, (MsgDialogParam *)msgDialog->params, params);
    if (sceUtilityMsgDialogInitStart(msgDialog->params) != 0)
        return 0;
    {
        int active = 1;
        msgDialog->active = active;
        return active;
    }
}
}
