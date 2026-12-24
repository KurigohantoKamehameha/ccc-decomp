#ifndef GAME_EFFECT_SLOTS_FUNCS_H
#define GAME_EFFECT_SLOTS_FUNCS_H

typedef struct Effect Effect;
typedef struct EffectSlot EffectSlot;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void EffectSlots_Add(void *p);
Effect *EffectSlots_Attach(int p0, int p1, int p2, int p3, float f0);
void EffectSlots_Clear(void);
int EffectSlots_CountByActor(int a);
int EffectSlots_CountById(int id);
void EffectSlots_Delete(void *o);
void EffectSlots_DeleteById(int key);
void EffectSlots_DeleteByKey2(int key);
void EffectSlots_DeleteByTarget(int key);
void EffectSlots_DeleteEventEffects(void);
void EffectSlots_DeleteFirstByActor(char *name, int arg1);
EffectSlot *EffectSlots_Find(Effect *k);
void *EffectSlots_FindById(int arg0);
void *EffectSlots_FindByKey2(int arg0);
Effect *EffectSlots_GetByActor(int a, int nth);
Effect *EffectSlots_GetById(int key, int n);
void EffectSlots_InitGlobal(void);
int EffectSlots_IsEventEffect(void *arg0);
void EffectSlots_RemoveFinished(void);
int EffectSlots_Spawn(void *arg);
void EffectSlots_SpawnAt(int key, Vec3 *v);
#ifdef __cplusplus
}
#endif

#endif
