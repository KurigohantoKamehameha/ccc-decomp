#ifndef GAME_TUTORIAL_H
#define GAME_TUTORIAL_H

#include "game/ref.h"


typedef struct Tutorial {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int tutorialId;
    int state;
    int page;
    int pageCount;
    int fadeMode;
    int fadeTime;
    int fadeFrom;
    int fadeTo;
    int fadeColor;
} Tutorial;

#endif
