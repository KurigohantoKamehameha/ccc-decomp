#include "game/msg_dialog.h"

extern "C" {
typedef struct Params {
    int w[0x29C / 4];
} Params;

void MsgDialog_SetupParams(MsgDialog *d, void *params, Params p);
int sceUtilityMsgDialogInitStart(void *params);

int MsgDialog_Start(MsgDialog *d, Params p)
{
    d->pressedButton = 0;
    if (d->active)
        return 0;
    MsgDialog_SetupParams(d, d->params, p);
    if (sceUtilityMsgDialogInitStart(d->params) != 0)
        return 0;
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
}
