#ifndef GAME_INSTALL_TASK_H
#define GAME_INSTALL_TASK_H

#include "game/ref.h"
#include "game/vec.h"
#include "game/install.h"

typedef struct InstallTask {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    Install install;
    char pad5EC[0x4];
} InstallTask;

#endif
