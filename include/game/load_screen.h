#ifndef GAME_LOAD_SCREEN_H
#define GAME_LOAD_SCREEN_H

#include "game/ref.h"


// By default the icon only appears after LOAD_SCREEN_DELAY frames of loading.
enum LoadScreenMode {
    LOAD_SCREEN_DELAYED = 0,
    LOAD_SCREEN_AT_ONCE = 1,
    LOAD_SCREEN_ALWAYS = 2
};

enum LoadScreenFlag {
    LOAD_SCREEN_NO_DELAY = 0x1,
    LOAD_SCREEN_FORCED = 0x2
};

enum LoadScreenDelay {
    LOAD_SCREEN_DELAY = 150
};

typedef struct Mob Mob;

typedef struct LoadScreen {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    int flags;
    int ticks;
} LoadScreen;

#endif
