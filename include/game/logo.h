#ifndef GAME_LOGO_H
#define GAME_LOGO_H


#include "game/ref.h"
#include "game/panel_surface.h"

enum LogoFlag {
    LOGO_DONE = 0x1
};

enum LogoStep {
    LOGO_START = 0,
    LOGO_FADE_IN = 10,
    LOGO_WAIT_FADE_IN = 11,
    LOGO_SHOW = 12,
    LOGO_FADE_OUT = 13,
    LOGO_WAIT_FADE_OUT = 14,
    LOGO_END = 20
};

enum LogoCount {
    LOGO_COUNT = 5
};

typedef struct Logo {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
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
