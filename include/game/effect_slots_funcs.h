#ifndef GAME_EFFECT_SLOTS_FUNCS_H
#define GAME_EFFECT_SLOTS_FUNCS_H

#include "game/addr.h"

typedef struct Effect Effect;
typedef struct EffectSlot EffectSlot;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void EffectSlots_Add(Effect *effect);
Effect *EffectSlots_Attach(Actor *actor, int id, int bone, int mode, float range);
void EffectSlots_Clear(void);
int EffectSlots_CountByActor(const char *name);
int EffectSlots_CountById(int id);
void EffectSlots_Delete(void *effect);
void EffectSlots_DeleteById(int key);
void EffectSlots_DeleteByKey2(int key);
void EffectSlots_DeleteByTarget(Addr target);
void EffectSlots_DeleteEventEffects(void);
void EffectSlots_DeleteFirstByActor(const char *name, int id);
EffectSlot *EffectSlots_Find(Effect *effect);
Effect *EffectSlots_FindById(int id);
Effect *EffectSlots_FindByKey2(int key);
Effect *EffectSlots_GetByActor(const char *name, int nth);
Effect *EffectSlots_GetById(int key, int nth);
void EffectSlots_InitGlobal(void);
int EffectSlots_IsEventEffect(void *effect);
void EffectSlots_RemoveFinished(void);
int EffectSlots_Spawn(void *arg);
void EffectSlots_SpawnAt(int key, Vec3 *position);
#ifdef __cplusplus
}
#endif

#endif
