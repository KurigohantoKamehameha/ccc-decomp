#ifndef GAME_OSIOKI_SCREEN_H
#define GAME_OSIOKI_SCREEN_H

#include "game/layout.h"

typedef struct OsiokiValue {
    struct { int first, second; } fields;
    unsigned char enabled;
    unsigned char kind;
} OsiokiValue;

typedef struct OsiokiProperty {
    char pad[0x14];
    OsiokiValue current;
} OsiokiProperty;

typedef struct OsiokiScreen {
    char pad[0x1D0];
    Layout layout1D0;
    Layout layout230;
    Layout layout290;
    char pad2F0[0xC];
    OsiokiProperty property;
} OsiokiScreen;

#endif
