#ifndef GAME_GFX_CMD_H
#define GAME_GFX_CMD_H

#include "game/ref.h"
#include "game/vec.h"

enum GfxCmdType {
    GFX_CMD_SPRITE = 1,
    GFX_CMD_POLY,
    GFX_CMD_SCISSOR,
    GFX_CMD_GLYPHS,
    GFX_CMD_CIRCLE,
    GFX_CMD_RING,
    GFX_CMD_RECT_OUTLINE,
    GFX_CMD_LINE,
    GFX_CMD_TRIANGLE = 10,
    GFX_CMD_TILED_IMAGE,
    GFX_CMD_CALLBACK = 13,
    GFX_CMD_RECOLOR
};

// How a 2D command mixes with the screen; the low byte is a palette offset.
enum GfxBlend {
    GFX_BLEND_ALPHA = 0,
    GFX_BLEND_ADD = 0x100,
    GFX_BLEND_SUBTRACT = 0x200,
    GFX_BLEND_SUBTRACT_SCREEN = 0x300
};

enum GfxFlip {
    GFX_FLIP_HORIZONTAL = 1,
    GFX_FLIP_VERTICAL = 2,
    GFX_FLIP_BOTH = 3
};

// What is done to palettes before they are drawn.
enum GfxRecolor {
    GFX_RECOLOR_OFF = -1,
    GFX_RECOLOR_FILL = 1,
    GFX_RECOLOR_SEPIA,
    GFX_RECOLOR_GRAY
};

// Texture ids are the bank in the upper half and the index in the lower; bank 1 is built in.
enum GfxTextureId {
    GFX_TEXTURE_NONE = -1,
    GFX_TEXTURE_SCREEN = 0x10000,
    GFX_TEXTURE_PRIM_FILTER = 0x10003
};

typedef struct GfxCmd {
    int type;
    REF(struct GfxCmd) next;
    int value;
    int fC;
    int f10;
} GfxCmd;

typedef struct GfxCmdLink {
    int type;
    REF(GfxCmd) next;
} GfxCmdLink;

typedef struct GfxCmdList {
    REF(GfxCmdLink) heads;
    REF(REF(GfxCmdLink)) tails;
} GfxCmdList;

#endif
