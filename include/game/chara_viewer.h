#ifndef GAME_CHARA_VIEWER_H
#define GAME_CHARA_VIEWER_H

#include "game/vec.h"

typedef struct CharaViewer {
    char pad0[0x44];
    void *vtable;
    char pad48[0x8];
    float f50;
    float f54;
    float f58;
    float f5C;
    float x;
    float y;
    float z;
    float f6C;
    float angle;
    unsigned char active;
    char pad75[0xB];
} CharaViewer;

#endif
