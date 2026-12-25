#include "game/msg_dialog.h"

extern "C" {
typedef struct Params {
    int w[0x29C / 4];
} Params;

void MsgDialog_SetupParams(MsgDialog *d, void *params, Params p);
int sceUtilityMsgDialogInitStart(void *params);

int MsgDialog_Start(MsgDialog *msgDialog, Params params)
{
    msgDialog->pressedButton = 0;
    if (msgDialog->active)
        return 0;
    MsgDialog_SetupParams(msgDialog, msgDialog->params, params);
    if (sceUtilityMsgDialogInitStart(msgDialog->params) != 0)
        return 0;
    {
        int active = 1;
        msgDialog->active = active;
        return active;
    }
}
}
