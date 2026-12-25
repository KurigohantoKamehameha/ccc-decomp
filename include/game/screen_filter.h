#ifndef GAME_SCREEN_FILTER_H
#define GAME_SCREEN_FILTER_H

typedef struct ScreenFilter {
    int enabled;
    int blend;
    unsigned int colors[12];
} ScreenFilter;

#endif
