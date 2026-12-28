#ifndef GAME_SHADOW_H
#define GAME_SHADOW_H

#include "game/vec.h"

#include "game/camera.h"

enum ShadowFlag {
    SHADOW_RENDERED = 1,
    SHADOW_TEXTURE_IN_EDRAM = 2
};

typedef struct Shadow {
    unsigned int flags;
    void *model;
    void *mesh;
    char padC[0x4];
    Camera camera;
    void *copyList;
    void *texture;
    char pad2E8[0x8];
} Shadow;

#endif
