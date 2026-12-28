#ifndef GAME_MATERIAL_KEY_H
#define GAME_MATERIAL_KEY_H

#include "game/vec.h"
#include "game/model_data.h"

typedef struct MaterialKey {
    float time;
    int textureIndex;
    int f8;
} MaterialKey;

typedef struct MaterialTrack {
    int w[8];
    int keyCount;
    int f24;
    MaterialKey *keys;
    int f2C;
} MaterialTrack;

typedef struct MaterialAnimData {
    int trackCount;
    int textureCount;
    float length;
    int flags;
    ModelTexture *textures;
    MaterialTrack *tracks;
} MaterialAnimData;

#endif
