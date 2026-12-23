#ifndef GAME_PAD_REPEAT_H
#define GAME_PAD_REPEAT_H

#include "game/vec.h"

typedef struct PadRepeatButton {
    int state;
    unsigned int time;
} PadRepeatButton;

typedef struct PadRepeat {
    unsigned char enabled;
    char pad1[0x3];
    int f4;
    int f8;
    PadRepeatButton buttons[16];
} PadRepeat;

#endif
