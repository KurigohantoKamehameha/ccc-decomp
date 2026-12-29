#ifndef GAME_SCROLL_BAR_H
#define GAME_SCROLL_BAR_H

#include "game/vec.h"

typedef struct ScrollBarState {
    // The words make a copy of the struct move these as integers, as the original does.
    union {
        struct {
            float x;
            float y;
        };
        int posWords[4];
    };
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
    union {
        int stateWord;
        struct {
            unsigned char visible;
            unsigned char enabled;
        };
    };
} ScrollBarState;

typedef struct ScrollBar {
    ScrollBarState current;
    ScrollBarState saved;
    unsigned char hasSaved;
    char pad81[0xF];
} ScrollBar;

#endif
