#ifndef GAME_MSG_DIALOG_TASK_H
#define GAME_MSG_DIALOG_TASK_H

#include "game/ref.h"
#include "game/vec.h"
#include "game/msg_dialog.h"

typedef struct MsgDialogTask {
    char pad0[0x44];
    REF(void) vtable;
    MsgDialog dialog;
    unsigned char busy;
    char pad315[0x3];
} MsgDialogTask;

#endif
