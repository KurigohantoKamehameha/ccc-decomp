#ifndef GAME_EFFECT_LIST_FUNCS_H
#define GAME_EFFECT_LIST_FUNCS_H

struct EffectList;

extern "C" {
int EffectList_Contains(void *g, void *p);
void EffectList_Create(unsigned int *param_1, int param_2);
void EffectList_Destroy(EffectList *effectList);
void EffectList_DrawBack(EffectList *effectList);
void EffectList_DrawFront(EffectList *effectList);
void EffectList_DrawOverlay(EffectList *effectList);
int EffectList_GetCount(EffectList *effectList);
unsigned short EffectList_GetLightOffset(void *arg0);
void EffectList_Update(EffectList *effectList, float t);
}

#endif
