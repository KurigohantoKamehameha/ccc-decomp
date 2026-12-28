#ifndef GAME_EFFECT_PACK_POOL_FUNCS_H
#define GAME_EFFECT_PACK_POOL_FUNCS_H

typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectPackPool_Contains(int id);
int EffectPackPool_FindEffect(EffectPack **out, int *outEffect, int name);
char *EffectPackPool_Init(char *base, int capacity);
int EffectPackPool_Load(int data, int b1, int tagged);
void EffectPackPool_PrepareModels(void);
#ifdef __cplusplus
}
#endif

#endif
