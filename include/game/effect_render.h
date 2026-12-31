#ifndef GAME_EFFECT_RENDER_H
#define GAME_EFFECT_RENDER_H

#include "game/ref.h"


typedef struct EffectPack EffectPack;
typedef struct Emitter Emitter;

typedef struct EffectRenderContext {
    REF(Emitter) emitter;
    REF(EffectPack) pack;
    int mode;
    int kind;
    int space;
    unsigned char follow;
    char pad15[0x3];
    int noScale;
    int ofsScale;
    int onScreen;
    int needsMatrix;
    REF(void) color;
} EffectRenderContext;

#endif
