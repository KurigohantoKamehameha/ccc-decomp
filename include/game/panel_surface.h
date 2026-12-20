#ifndef GAME_PANEL_SURFACE_H
#define GAME_PANEL_SURFACE_H

typedef struct {
    char pad00[0x20];
    int color;
    int pad24;
    int layer;
    char pad2C[12];
    int enabled;
    char pad3C[0x14];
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
