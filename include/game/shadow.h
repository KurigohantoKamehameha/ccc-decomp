#ifndef GAME_SHADOW_H
#define GAME_SHADOW_H

#include "game/vec.h"

#include "game/camera.h"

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
