#include "game/msg_dialog.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_globals.h"
#include "game/save_data_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {
int sceUtilityMsgDialogGetStatus(void);
int sceUtilityMsgDialogShutdownStart(void);
extern int sceUtilityMsgDialogUpdate(int, int);
}

void *MsgDialog_Ctor(void *msgDialog)
{
    (*(int **)((char *)msgDialog + 0x2C8)) = (int *)&MsgDialog_vtable;
    (*(signed char *)((char *)msgDialog + 0)) = 0;
    (*(signed char *)((char *)msgDialog + 1)) = 0;
    return msgDialog;
}

void MsgDialog_Dtor(MsgDialog *msgDialog, int flag)
{
    if (msgDialog) {
        msgDialog->vtable = MsgDialog_vtable;
        if (flag & 1)
            Mem_Free(msgDialog);
    }
}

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

void MsgDialog_Update(MsgDialog *msgDialog)
{
    if (msgDialog->active == 0) {
        return;
    }
    if (msgDialog->finished == 0) {
        return;
    }
    sceUtilityMsgDialogUpdate(0x2, msgDialog->active);
}

struct MsgDialog;

typedef struct Info {
    int hasMessage, error;
    char message[0x200];
    int isNormal;
    unsigned char hasSound;
    int buttonType;
    unsigned char canCancel;
    int defaultButton;
    char left[0x40];
    char right[0x40];
} Info;

typedef struct Param {
    int size;
    char p4[0x30];
    int mode;
    int err;
    char msg[0x200];
    int flags;
    char p240[4];
    char left[0x40];
    char right[0x40];
} Param;

void MsgDialog_SetupParams(MsgDialog *unused, Param *param, Info info)
{
    int size = sizeof(Param);
    memset(param, 0, sizeof(Param));
    SaveData_SetSystemParams((int)g_SystemDialog, param);
    param->size = size;
    if (info.hasMessage == 0) {
        param->mode = 0;
        param->err = info.error;
    } else {
        param->mode = 1;
        strcpy(param->msg, info.message);
        if (param->left[0])
            strcpy(param->left, info.left);
        if (param->right[0])
            strcpy(param->right, info.right);
    }
    int isNormal = info.isNormal;
    Param *paramPtr = param;
    int flags = paramPtr->flags;
    unsigned char hasSound = info.hasSound;
    int buttonType = info.buttonType;
    unsigned char canCancel = info.canCancel;
    int defaultButton = info.defaultButton;
    if (isNormal) {
        flags |= 1;
        paramPtr->flags = flags;
    }
    if (!hasSound) {
        flags |= 2;
        paramPtr->flags = flags;
    }
    if (buttonType) {
        if (buttonType == 1)
            flags |= 0x10;
        else
            flags |= 0x20;
        paramPtr->flags = flags;
    }
    if (!canCancel) {
        flags |= 0x80;
        paramPtr->flags = flags;
    }
    if (defaultButton == 0) {
    } else if (defaultButton == 1) {
    } else if (defaultButton == 2) {
        flags |= 0x100;
        paramPtr->flags = flags;
    }
}
