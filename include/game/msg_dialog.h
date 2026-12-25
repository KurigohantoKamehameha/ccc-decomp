#ifndef GAME_MSG_DIALOG_H
#define GAME_MSG_DIALOG_H

#include "game/vec.h"

typedef struct MsgDialogInfo {
    int hasMessage;
    int error;
    char message[0x200];
    int isNormal;
    unsigned char hasSound;
    char pad20D[0x3];
    int buttonType;
    unsigned char canCancel;
    char pad215[0x3];
    int defaultButton;
    char left[0x40];
    char right[0x40];
} MsgDialogInfo;

typedef struct MsgDialogParam {
    int size;
    char pad4[0x30];
    int mode;
    int err;
    char msg[0x200];
    int flags;
    char pad240[4];
    char left[0x40];
    char right[0x40];
} MsgDialogParam;

typedef struct MsgDialog {
    unsigned char active;
    unsigned char finished;
    char pad2[0x2];
    char params[576];
    int pressedButton;
    char pad248[0x80];
    void *vtable;
} MsgDialog;

#endif
