#ifndef GAME_MATERIAL_KEY_H
#define GAME_MATERIAL_KEY_H

#include "game/ref.h"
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
    REF(MaterialKey) keys;
    int f2C;
} MaterialTrack;

typedef struct MaterialAnimData {
    int trackCount;
    int textureCount;
    float length;
    int flags;
    REF(ModelTexture) textures;
    REF(MaterialTrack) tracks;
} MaterialAnimData;

#endif
