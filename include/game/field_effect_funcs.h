#ifndef GAME_FIELD_EFFECT_FUNCS_H
#define GAME_FIELD_EFFECT_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;
typedef struct Effect Effect;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void FieldEffect_Add(Effect *effect);
Effect *FieldEffect_Attach(Actor *actor, int id, int bone, int mode, float range);
void FieldEffect_Clear(void);
int FieldEffect_CountByActor(const char *name);
int FieldEffect_CountById(int id);
void FieldEffect_Delete(Addr effect);
void FieldEffect_DeleteById(int id);
void FieldEffect_DeleteByKey2(int key);
void FieldEffect_DeleteByTarget(Addr target);
void FieldEffect_DeleteEventEffects(void);
void FieldEffect_DeleteFirstByActor(const char *name, int id);
void FieldEffect_FadeByRange(Effect *effect, void *arg);
int FieldEffect_FadeByRangeOnce(Effect *effect, void *arg);
Effect *FieldEffect_FindById(int id);
Effect *FieldEffect_FindByKey2(int key);
int FieldEffect_FollowActor(Effect *effect, Actor *actor);
int FieldEffect_FollowActorAlways(Effect *effect, Actor *actor);
int FieldEffect_FollowObj(Effect *effect, void *obj);
Effect *FieldEffect_GetByActor(const char *name, int index);
Effect *FieldEffect_GetById(int id, int index);
int FieldEffect_SkipDraw(void);
int FieldEffect_MoveParticles(void *effect, int arg1);
int FieldEffect_PlaceOnBone(Effect *effect, int arg1);
void FieldEffect_RemoveFinished(void);
void FieldEffect_SetScaleById(int id, float scale);
void FieldEffect_SetScaleByKey2(int key, float scale);
void FieldEffect_Spawn(Addr id);
void FieldEffect_SpawnAt(int id, Vec3WA *pos);
void FieldEffect_SpawnWithAlpha(int alphaStep);
int FieldEffect_UpdateDistanceFade(void *effect, int kind, float dist);
int FieldEffect_UpdateFadeRange(Effect *effect, void *arg);
int FieldEffect_UpdateMode3(Addr effect, float *range);
int FieldEffect_UpdateMode4(Addr effect, float *range);
int FieldEffect_UpdateMode5(Addr effect, float *range);
int FieldEffect_UpdateMode6(Addr effect, float *range);
int FieldEffect_UpdateMode7(Addr effect, float *range);
int FieldEffect_UpdateTimeScale(Effect *effect, void *scale);
#ifdef __cplusplus
}
#endif

#endif
