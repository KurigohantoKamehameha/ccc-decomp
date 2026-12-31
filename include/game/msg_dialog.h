#ifndef GAME_MSG_DIALOG_H
#define GAME_MSG_DIALOG_H

#include "game/ref.h"
#include "game/vec.h"

enum MsgButtons {
    MSG_BUTTONS_NONE = 0,
    MSG_BUTTONS_YES_NO = 1,
    MSG_BUTTONS_OK = 2
};

enum MsgDialogMode {
    MSG_DIALOG_ERROR = 0,
    MSG_DIALOG_TEXT = 1
};

// Option bits of the PSP's message dialog
enum MsgDialogFlag {
    MSG_DIALOG_NORMAL = 0x1,
    MSG_DIALOG_NO_SOUND = 0x2,
    MSG_DIALOG_YES_NO = 0x10,
    MSG_DIALOG_OK = 0x20,
    MSG_DIALOG_NO_CANCEL = 0x80,
    MSG_DIALOG_DEFAULT_NO = 0x100
};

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
    int pressedButton;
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
    REF(void) vtable;
} MsgDialog;

#endif
