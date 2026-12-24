#ifndef GAME_INSTALL_TASK_H
#define GAME_INSTALL_TASK_H

#include "game/vec.h"

typedef struct InstallTask {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x2D0];
} InstallTask;

#endif
