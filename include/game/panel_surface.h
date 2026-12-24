#ifndef GAME_PANEL_SURFACE_H
#define GAME_PANEL_SURFACE_H

#include "game/vec.h"

#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
#include "game/vec_copy.h"
typedef Pos2W SurfacePos;
#else
typedef Vec2WA SurfacePos;
#endif

typedef struct Surface {
    SurfacePos pos;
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
    void *vtable;
    char pad48[0x8];
} Surface;

#endif
