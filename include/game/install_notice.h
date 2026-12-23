#ifndef GAME_INSTALL_NOTICE_H
#define GAME_INSTALL_NOTICE_H

#include "game/vec.h"

#include "game/panel_surface.h"

typedef struct InstallNotice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int state;
    char pad4C[0x4];
    Surface surface;
} InstallNotice;

#endif
