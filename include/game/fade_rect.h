#ifndef GAME_FADE_RECT_H
#define GAME_FADE_RECT_H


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
