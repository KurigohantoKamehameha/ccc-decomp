#ifndef GAME_SURFACE_SETUP_H
#define GAME_SURFACE_SETUP_H

#include "game/panel_surface.h"

extern void Surface_SetResource(Surface *, int);

static inline void SetupSurface(Surface *surface, int id, int layer)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
    surface->priority = layer;
    int color = surface->color;
    int red = (color >> 16) & 255;
    int green = (color >> 8) & 255;
    surface->color = (red << 16) | (green << 8) | (color & 255);
}

#endif
