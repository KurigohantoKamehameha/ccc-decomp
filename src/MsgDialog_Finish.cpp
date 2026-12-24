#include "game/msg_dialog.h"
#include "game/msg_dialog_funcs.h"

extern "C" {
int sceUtilityMsgDialogGetStatus(void);
int sceUtilityMsgDialogShutdownStart(void);

void MsgDialog_Finish(MsgDialog *msgDialog)
{
    if (!msgDialog->active)
        return;
    switch (sceUtilityMsgDialogGetStatus()) {
    case 1:
        break;
    case 2:
        msgDialog->finished = 1;
        break;
    case 3:
        msgDialog->finished = 0;
        sceUtilityMsgDialogShutdownStart();
        break;
    case 4:
        break;
    case 0:
        msgDialog->active = 0;
        break;
    }
}
}
