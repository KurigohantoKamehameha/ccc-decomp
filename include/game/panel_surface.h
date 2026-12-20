#ifndef GAME_PANEL_SURFACE_H
#define GAME_PANEL_SURFACE_H

typedef struct {
    float f0;
    float f4;
    char pad8[0x8];
    float f10;
    float f14;
    char pad18[0x8];
    int color;
    int pad24;
    int layer;
    int f2C;
    float f30;
    int f34;
    int enabled;
    int f3C;
    int f40;
    int f44;
    char pad48[0x8];
} Surface;

extern void Surface_SetResource(Surface *, int);

static inline void SetupSurface(Surface *surface, int id, int layer)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
    surface->layer = layer;
    int color = surface->color;
    int red = (color >> 16) & 255;
    int green = (color >> 8) & 255;
    surface->color = (red << 16) | (green << 8) | (color & 255);
}

#endif
