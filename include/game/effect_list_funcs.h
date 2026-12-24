#ifndef GAME_EFFECT_LIST_FUNCS_H
#define GAME_EFFECT_LIST_FUNCS_H

typedef struct Effect Effect;
typedef struct EffectList EffectList;

#ifdef __cplusplus
extern "C" {
#endif
int EffectList_Contains(void *g, void *p);
void EffectList_Create(unsigned int *param_1, int param_2);
void EffectList_Delete(EffectList *effectList, Effect *e);
void EffectList_Destroy(EffectList *effectList);
void EffectList_DrawBack(EffectList *effectList);
void EffectList_DrawFront(EffectList *effectList);
void EffectList_DrawOverlay(EffectList *effectList);
int EffectList_GetCount(EffectList *effectList);
unsigned short EffectList_GetLightOffset(void *arg0);
Effect *EffectList_New(EffectList *p, int a, int b, int c, int d);
void EffectList_Update(EffectList *effectList, float t);
#ifdef __cplusplus
}
#endif

#endif
