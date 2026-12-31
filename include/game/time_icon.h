#ifndef GAME_TIME_ICON_H
#define GAME_TIME_ICON_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/panel_surface.h"

typedef struct TimeIcon {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Surface digits[3];
} TimeIcon;

#endif
