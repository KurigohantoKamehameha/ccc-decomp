#ifndef GAME_EFFECT_PACK_POOL_FUNCS_H
#define GAME_EFFECT_PACK_POOL_FUNCS_H

typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectPackPool_Contains(int id);
int EffectPackPool_FindEffect(EffectPack **out, int *res, int k);
char *EffectPackPool_Init(char *base, int n);
int EffectPackPool_Load(int a, int b, int c);
void EffectPackPool_PrepareModels(void);
#ifdef __cplusplus
}
#endif

#endif
