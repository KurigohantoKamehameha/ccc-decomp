#ifndef GAME_SYSTEM_DIALOG_H
#define GAME_SYSTEM_DIALOG_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct SystemDialog {
    char pad0[0x44];
    REF(void) vtable;
    REF(struct SaveDialogTask) saveDialog;
    REF(void) msgDialog;
} SystemDialog;

#endif
