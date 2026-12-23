#ifndef GAME_MSG_DIALOG_TASK_H
#define GAME_MSG_DIALOG_TASK_H

#include "game/vec.h"

typedef struct MsgDialogTask {
    char pad0[0x44];
    void *vtable;
    unsigned char state;
    char pad49[0x2CB];
    unsigned char busy;
    char pad315[0x3];
} MsgDialogTask;

#endif
