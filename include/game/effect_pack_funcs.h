#ifndef GAME_EFFECT_PACK_FUNCS_H
#define GAME_EFFECT_PACK_FUNCS_H

typedef struct Chunk Chunk;
typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
void EffectPack_BindTexture(EffectPack *effectPack, int id, int unused, int wrap);
void EffectPack_Clear(EffectPack *effectPack);
unsigned int EffectPack_CloneModel(int effectPack, int index);
int EffectPack_FindEffect(EffectPack *effectPack, const char *name);
int EffectPack_IsMagicValid(void *data);
int EffectPack_IsValid(int p0, Chunk *chunk);
int EffectPack_Load(EffectPack *effectPack, void *data, unsigned int b1, unsigned int isBattle, int tagged);
void EffectPack_PrepareModels(EffectPack *effectPack);
void EffectPack_Release(EffectPack *effectPack);
void EffectPack_ReleaseIfUnused(EffectPack *effectPack);
#ifdef __cplusplus
}
#endif

#endif
