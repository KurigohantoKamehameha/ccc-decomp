#ifndef GAME_TEXT_SCROLL_H
#define GAME_TEXT_SCROLL_H

#include "game/vec.h"

typedef struct TextScroll {
    int align;
    int fadeSpan;
    int charDelay;
    int position;
    int wrap;
    int width;
    int height;
} TextScroll;

#endif
