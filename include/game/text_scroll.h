#ifndef GAME_TEXT_SCROLL_H
#define GAME_TEXT_SCROLL_H

#include "game/vec.h"

typedef struct TextScroll {
    int f0;
    int f4;
    int f8;
    int position;
    int wrap;
    int width;
    int height;
} TextScroll;

#endif
