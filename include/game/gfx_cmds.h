#ifndef GAME_GFX_CMDS_H
#define GAME_GFX_CMDS_H

#include "game/vec.h"

#include "game/gfx_vertex.h"

typedef struct GfxPolyCmd {
    int type;
    struct GfxPolyCmd *next;
    float dx;
    float dy;
    int flip;
    int texture;
    int blend;
    TexColorVertex *vertices;
} GfxPolyCmd;

typedef struct GfxCircleCmd {
    int type;
    struct GfxCircleCmd *next;
    float centerX;
    float centerY;
    float scaleX;
    float scaleY;
    float radius;
    int segments;
    int texture;
    int blend;
    unsigned int centerColor;
    unsigned int edgeColor;
} GfxCircleCmd;

typedef struct GfxRingCmd {
    int type;
    struct GfxRingCmd *next;
    float centerX;
    float centerY;
    float scaleX;
    float scaleY;
    float radius;
    float radius2;
    int segments;
    int texture;
    int blend;
    int color;
    int color2;
} GfxRingCmd;

typedef struct GfxRectCmd {
    int type;
    struct GfxRectCmd *next;
    int x0;
    int y0;
    int x1;
    int y1;
} GfxRectCmd;

#endif
