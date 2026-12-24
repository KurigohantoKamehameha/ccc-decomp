#ifndef GAME_EFFECT_LISTS_FUNCS_H
#define GAME_EFFECT_LISTS_FUNCS_H

typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectLists_Contains(int p0, int arg1, int arg2, int arg3);
int EffectLists_Create(int p0);
void EffectLists_Delete(int p0);
int EffectLists_Destroy(int p0);
int EffectLists_DrawBack(int p0);
int EffectLists_DrawFront(int p0);
int EffectLists_DrawOverlay(int p0);
int EffectLists_GetCount(int arg0, int arg1);
void *EffectLists_GetCurrent(void);
void *EffectLists_NewEffect(int p0, int p1, EffectPack *effectPack, int p3);
void EffectLists_Update(float v);
#ifdef __cplusplus
}
#endif

#endif
