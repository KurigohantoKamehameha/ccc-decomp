#ifndef GAME_EFFECT_PACK_POOL_FUNCS_H
#define GAME_EFFECT_PACK_POOL_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"

typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectPackPool_Contains(Addr id);
int EffectPackPool_FindEffect(EffectPack **out, int *outEffect, Addr name);
char *EffectPackPool_Init(char *base, int capacity);
int EffectPackPool_Load(Addr data, int b1, int tagged);
void EffectPackPool_PrepareModels(void);
#ifdef __cplusplus
}
#endif

#endif
