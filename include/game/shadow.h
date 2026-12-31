#ifndef GAME_SHADOW_H
#define GAME_SHADOW_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/camera.h"

enum ShadowFlag {
    SHADOW_RENDERED = 1,
    SHADOW_TEXTURE_IN_EDRAM = 2
};

typedef struct Shadow {
    unsigned int flags;
    REF(void) model;
    REF(void) mesh;
    char padC[0x4];
    Camera camera;
    REF(void) copyList;
    REF(void) texture;
    char pad2E8[0x8];
} Shadow;

#endif
