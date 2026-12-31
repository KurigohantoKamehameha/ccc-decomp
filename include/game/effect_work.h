#ifndef GAME_EFFECT_WORK_H
#define GAME_EFFECT_WORK_H

#include "game/ref.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"

enum EffectWorkFlag {
    EFFECT_WORK_FLARE_VISIBLE = 1
};

typedef struct LensFlareQuad {
    TexVertex v[4];
} LensFlareQuad;

typedef struct EffectWork {
    REF(void) buffer;
    Vec3 pos;
    char pad10[0x30];
    unsigned char count;
    char pad41[0x3];
    LensFlareQuad quads[10];
    unsigned int colors[10];
    float rotation;
    float screenX;
    float screenY;
    char pad398[0x4];
    char flags;
    char pad39D[0x3];
} EffectWork;

#ifdef __cplusplus
extern "C" {
#endif
extern EffectWork g_EffectWorkBuffer;
#ifdef __cplusplus
}
#endif

#endif
