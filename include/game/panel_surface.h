#ifndef GAME_PANEL_SURFACE_H
#define GAME_PANEL_SURFACE_H

#include "game/dispatch.h"
#include "game/surface_globals.h"
#include "game/vec.h"

enum SurfaceFlag {
    SURFACE_TILED = 1,
    SURFACE_PLAIN = 2,
    SURFACE_FLIP_HORIZONTAL = 4,
    SURFACE_FLIP_VERTICAL = 8,
    SURFACE_HIDDEN = 0x10,
    SURFACE_ADDITIVE = 0x20
};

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
#ifdef __cplusplus
    VTABLE
    VIRTUAL_DTOR(Surface);
    VIRTUAL(2, void, Draw, (), (void *), (self));
#else
    void *vtable;
    char pad48[0x8];
#endif
#ifdef __cplusplus
    void Hide() { flags |= g_SurfaceHidden; }
    void Show() { flags &= ~g_SurfaceHidden; }
#endif
} Surface;

#endif
