#ifndef GAME_SAVE_DIALOG_TASK_H
#define GAME_SAVE_DIALOG_TASK_H

#include "game/ref.h"
#include "game/save_dialog.h"

typedef struct SaveDialogTask {
    char pad0[0x44];
    REF(void) vtable;
    SaveDialog dialog;
    int mode;
    unsigned char locked;
    char pad691[0x3];
} SaveDialogTask;

#endif
