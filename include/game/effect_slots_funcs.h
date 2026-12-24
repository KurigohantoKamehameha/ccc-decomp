#ifndef GAME_EFFECT_SLOTS_FUNCS_H
#define GAME_EFFECT_SLOTS_FUNCS_H

typedef struct Effect Effect;
typedef struct EffectSlot EffectSlot;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void EffectSlots_Add(void *p, int arg1, int arg2, int arg3);
Effect *EffectSlots_Attach(int p0, int p1, int p2, int p3, float f0);
void EffectSlots_Clear(int arg0, int arg1, int arg2, int arg3);
int EffectSlots_CountByActor(int a, int arg1, int arg2, int arg3);
int EffectSlots_CountById(int id, int arg1, int arg2, int arg3);
void EffectSlots_Delete(void *o, int arg1, int arg2, int arg3);
void EffectSlots_DeleteById(int key, int arg1, int arg2, int arg3);
void EffectSlots_DeleteByKey2(int key, int arg1, int arg2, int arg3);
void EffectSlots_DeleteByTarget(int key, int arg1, int arg2, int arg3);
void EffectSlots_DeleteEventEffects(int arg0, int arg1, int arg2, int arg3);
void EffectSlots_DeleteFirstByActor(char *name, int arg1, int arg2, int arg3);
EffectSlot *EffectSlots_Find(Effect *k);
void *EffectSlots_FindById(int arg0, int arg1, int arg2, int arg3);
void *EffectSlots_FindByKey2(int arg0, int arg1, int arg2, int arg3);
Effect *EffectSlots_GetByActor(int a, int nth, int arg2, int arg3);
Effect *EffectSlots_GetById(int key, int n, int arg2, int arg3);
int EffectSlots_InitGlobal(void);
int EffectSlots_IsEventEffect(void *arg0);
void EffectSlots_RemoveFinished(int arg0, int arg1, int arg2, int arg3);
int EffectSlots_Spawn(void *arg, int arg1, int arg2, int arg3);
void EffectSlots_SpawnAt(int key, Vec3 *v, int arg2, int arg3);
#ifdef __cplusplus
}
#endif

#endif
