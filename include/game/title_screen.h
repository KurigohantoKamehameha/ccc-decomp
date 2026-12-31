#ifndef GAME_TITLE_SCREEN_H
#define GAME_TITLE_SCREEN_H

#include "game/ref.h"
#include "game/file_ref.h"
#include "game/mob.h"
#include "game/effect.h"

typedef struct Title {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int state;
    int step;
    int installState;
    int flags;
    int idleTimer;
    int bgm;
    REF(Mob) mob;
    REF(Mob) menuMob;
    FileRef text;
    REF(Effect) effects[6];
    REF(Effect) startEffect;
    int cursor;
    int stateFrame;
    int fadeFrame;
    int fadeFrames;
    int fadeFrom;
    int fadeTo;
    int blinkFrame;
    int effectFrame;
} Title;

#endif
