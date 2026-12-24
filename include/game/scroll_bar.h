#ifndef GAME_SCROLL_BAR_H
#define GAME_SCROLL_BAR_H

#include "game/vec.h"

typedef struct ScrollBarState {
    float x;
    float y;
    char pad8[0x8];
    float height;
    float contentHeight;
    float step;
    float ratio;
    float maxOffset;
    float offset;
    int barColor;
    int trackColor;
    int drawMode;
    int layer;
    int priority;
    unsigned char visible;
    unsigned char enabled;
    char pad3E[0x2];
} ScrollBarState;

typedef struct ScrollBar {
    ScrollBarState current;
    ScrollBarState saved;
    unsigned char hasSaved;
    char pad81[0xF];
} ScrollBar;

#endif
