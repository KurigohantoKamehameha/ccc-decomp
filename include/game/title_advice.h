#ifndef GAME_TITLE_ADVICE_H
#define GAME_TITLE_ADVICE_H

#include "game/ref.h"


typedef struct TitleAdvice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int mob;
    int state;
    int step;
    int stepFrames;
} TitleAdvice;

#endif
