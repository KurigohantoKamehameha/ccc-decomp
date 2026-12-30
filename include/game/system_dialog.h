#ifndef GAME_SYSTEM_DIALOG_H
#define GAME_SYSTEM_DIALOG_H

#include "game/vec.h"

typedef struct SystemDialog {
    char pad0[0x44];
    void *vtable;
    struct SaveDialogTask *saveDialog;
    void *msgDialog;
} SystemDialog;

#endif
