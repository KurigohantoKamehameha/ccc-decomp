#ifndef GAME_LOGO_H
#define GAME_LOGO_H


#include "game/panel_surface.h"

typedef struct Logo {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Surface surface;
    int step;
    int flags;
    int timer;
    int fadeTime;
    int fadeLength;
    int fadeFrom;
    int fadeTo;
    int index;
} Logo;

#endif
