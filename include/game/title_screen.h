#ifndef GAME_TITLE_SCREEN_H
#define GAME_TITLE_SCREEN_H

#include "game/file_ref.h"

typedef struct Title {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int state;
    char pad4C[0x4];
    int installState;
    int flags;
    char pad58[0x8];
    void * mob;
    int menuMob;
    FileRef text;
    int effects[6];
    int startEffect;
    char pad90[0x8];
    int fadeFrame;
    int fadeFrames;
    int fadeFrom;
    int fadeTo;
    int blinkFrame;
    int effectFrame;
} Title;

#endif
