#ifndef GAME_INSTALL_NOTICE_H
#define GAME_INSTALL_NOTICE_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/panel_surface.h"

enum InstallNoticeState {
    INSTALL_NOTICE_CLOSED = 0,
    INSTALL_NOTICE_OPENING = 1,
    INSTALL_NOTICE_OPEN = 2,
    INSTALL_NOTICE_CLOSING = 3
};

typedef struct InstallNotice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int state;
    char pad4C[0x4];
    Surface surface;
} InstallNotice;

#endif
