#ifndef GAME_CHARA_VIEWER_H
#define GAME_CHARA_VIEWER_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct CharaViewer {
    char pad0[0x44];
    REF(void) vtable;
    char pad48[0x8];
    float scaleX;
    float scaleY;
    float scaleZ;
    float scaleW;
    float x;
    float y;
    float z;
    float w;
    float angle;
    unsigned char active;
    char pad75[0xB];
} CharaViewer;

#endif
