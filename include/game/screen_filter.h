#ifndef GAME_SCREEN_FILTER_H
#define GAME_SCREEN_FILTER_H


typedef struct ScreenFilter {
    int on;
    int blend;
    char colors[0x30];
} ScreenFilter;

#endif
