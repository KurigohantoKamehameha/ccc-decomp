#ifndef GAME_GFX_VERTEX_H
#define GAME_GFX_VERTEX_H

#include "game/vec.h"

typedef struct TexColorVertex {
    float u;
    float v;
    unsigned int color;
    float x;
    float y;
    float z;
} TexColorVertex;

typedef struct TexVertex {
    float u;
    float v;
    float x;
    float y;
    float z;
} TexVertex;

typedef struct ColorVertex {
    unsigned int color;
    float x;
    float y;
    float z;
} ColorVertex;

#endif
