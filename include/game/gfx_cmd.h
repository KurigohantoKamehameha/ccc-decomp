#ifndef GAME_GFX_CMD_H
#define GAME_GFX_CMD_H

#include "game/vec.h"

typedef struct GfxCmd {
    int type;
    struct GfxCmd *next;
    int value;
    int fC;
    int f10;
} GfxCmd;

typedef struct GfxCmdList {
    GfxCmd *heads;
    GfxCmd **tails;
} GfxCmdList;

#endif
