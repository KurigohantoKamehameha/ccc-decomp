#ifndef GAME_GFX_CMDS_H
#define GAME_GFX_CMDS_H

#include "game/vec.h"

#include "game/gfx_vertex.h"

typedef struct GfxPolyCmd {
    int type;
    struct GfxPolyCmd *next;
    float dx;
    float dy;
    int f10;
    int f14;
    int f18;
    TexColorVertex *vertices;
} GfxPolyCmd;

typedef struct GfxCircleCmd {
    int type;
    struct GfxCircleCmd *next;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    int f1C;
    int f20;
    int f24;
    unsigned int f28;
    unsigned int f2C;
} GfxCircleCmd;

typedef struct GfxRingCmd {
    int type;
    struct GfxRingCmd *next;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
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
