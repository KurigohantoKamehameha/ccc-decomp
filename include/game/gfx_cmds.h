#ifndef GAME_GFX_CMDS_H
#define GAME_GFX_CMDS_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/gfx_vertex.h"

typedef struct GfxPolyCmd {
    int type;
    REF(struct GfxPolyCmd) next;
    float dx;
    float dy;
    int flip;
    int texture;
    int blend;
    REF(TexColorVertex) vertices;
} GfxPolyCmd;

typedef struct GfxCircleCmd {
    int type;
    REF(struct GfxCircleCmd) next;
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
    REF(struct GfxRingCmd) next;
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
    REF(struct GfxRectCmd) next;
    int x0;
    int y0;
    int x1;
    int y1;
} GfxRectCmd;

typedef struct GfxSpriteCmd {
    int type;
    REF(struct GfxSpriteCmd) next;
    float centerX;
    float centerY;
    float scaleX;
    float scaleY;
    float rotation;
    int flip;
    int texture;
    int blend;
    int color;
} GfxSpriteCmd;

typedef struct GfxQuadCmd {
    int type;
    REF(struct GfxQuadCmd) next;
    float offsetX;
    float offsetY;
    int flip;
    int texture;
    int blend;
    TexColorVertex vertices[4];
    int pad7C;
} GfxQuadCmd;

typedef struct GfxTextCmd {
    int type;
    int next;
    float x;
    float y;
    float scaleX;
    float scaleY;
    int blend;
    int image;
    int glyphCount;
    int wrap;
    int align;
    int color;
    int fadeSpan;
    int charDelay;
    int time;
    int charWidth;
    int charHeight;
    REF(int) charTimes;
    REF(char) text;
    REF(TexColorVertex) vertices;
    REF(struct Font) font;
    REF(struct Font) rubyFont;
} GfxTextCmd;

#endif
