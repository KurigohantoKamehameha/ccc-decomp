#ifndef GAME_EFFECT_LISTS_FUNCS_H
#define GAME_EFFECT_LISTS_FUNCS_H

#include "game/addr.h"

typedef struct EffectPack EffectPack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectLists_Contains(Addr effect);
void EffectLists_Create(int isBattle);
void EffectLists_Delete(Addr effect);
void EffectLists_Destroy(int isBattle);
void EffectLists_DrawBack(int isBattle);
void EffectLists_DrawFront(int isBattle);
void EffectLists_DrawOverlay(int isBattle);
int EffectLists_GetCount(int arg0, int arg1);
void *EffectLists_GetCurrent(void);
void *EffectLists_NewEffect(Addr data, Addr list, EffectPack *effectPack, int flag);
void EffectLists_Update(float dt);
#ifdef __cplusplus
}
#endif

#endif
