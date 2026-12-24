#include "game/msg_dialog.h"

extern "C" {
typedef struct Params {
    int w[0x29C / 4];
} Params;

void MsgDialog_SetupParams(MsgDialog *d, void *params, Params p);
int sceUtilityMsgDialogInitStart(void *params);

int MsgDialog_Start(MsgDialog *msgDialog, Params p)
{
    msgDialog->pressedButton = 0;
    if (msgDialog->active)
        return 0;
    MsgDialog_SetupParams(msgDialog, msgDialog->params, p);
    if (sceUtilityMsgDialogInitStart(msgDialog->params) != 0)
        return 0;
    {
        int r = 1;
        msgDialog->active = r;
        return r;
    }
}
}
