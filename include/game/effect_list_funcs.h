#ifndef GAME_EFFECT_LIST_FUNCS_H
#define GAME_EFFECT_LIST_FUNCS_H

#include "game/addr.h"

typedef struct Effect Effect;
typedef struct EffectList EffectList;

#ifdef __cplusplus
extern "C" {
#endif
int EffectList_Contains(void *effectList, void *effect);
void EffectList_Create(unsigned int *effectList, int count);
void EffectList_Delete(EffectList *effectList, Effect *effect);
void EffectList_Destroy(EffectList *effectList);
void EffectList_DrawBack(EffectList *effectList);
void EffectList_DrawFront(EffectList *effectList);
void EffectList_DrawOverlay(EffectList *effectList);
int EffectList_GetCount(EffectList *effectList);
unsigned short EffectList_GetLightOffset(void *entry);
Effect *EffectList_New(EffectList *effectList, Addr data, Addr list, Addr pack, int flag);
void EffectList_Update(EffectList *effectList, float dt);
#ifdef __cplusplus
}
#endif

#endif
