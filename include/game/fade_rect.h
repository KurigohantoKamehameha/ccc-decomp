#ifndef GAME_FADE_RECT_H
#define GAME_FADE_RECT_H


enum FadeRectFlag {
    FADE_RECT_IN = 1,
    FADE_RECT_OUT = 2
};

typedef struct FadeRect {
    float left;
    float top;
    float right;
    float bottom;
    int color;
    int baseColor;
    int frame;
    int duration;
    int flags;
    int layer;
    int priority;
    char pad2C[0x4];
} FadeRect;

#endif
