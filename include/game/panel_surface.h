#ifndef GAME_PANEL_SURFACE_H
#define GAME_PANEL_SURFACE_H

typedef struct {
    float x;
    float y;
    char pad8[0x8];
    float scaleX;
    float scaleY;
    char pad18[0x8];
    int color;
    int layer;
    int priority;
    int image;
    float f30;
    int flags;
    int enabled;
    int width;
    int height;
    int vtable;
    char pad48[0x8];
} Surface;

#endif
