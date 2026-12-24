#ifndef GAME_SAVE_DIALOG_TASK_H
#define GAME_SAVE_DIALOG_TASK_H

#include "game/vec.h"

typedef struct SaveDialogTask {
    char pad0[0x44];
    void *vtable;
    char dialog[1];
    char pad49[0x7];
    unsigned char busy;
    char pad51[0x63B];
    int mode;
    unsigned char locked;
    char pad691[0x3];
} SaveDialogTask;

#endif
