#ifndef GAME_FIELD_EFFECT_FUNCS_H
#define GAME_FIELD_EFFECT_FUNCS_H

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
int FieldEffect_CountById(int a);
void FieldEffect_Delete(int a);
void FieldEffect_DeleteById(int a);
void FieldEffect_DeleteByKey2(int a);
void FieldEffect_DeleteByTarget(int a);
void FieldEffect_DeleteEventEffects(void);
void FieldEffect_DeleteFirstByActor(const char *name, int id);
void FieldEffect_FadeByRange(Effect *effect, void *arg);
int FieldEffect_FadeByRangeOnce(Effect *effect, void *arg);
Effect *FieldEffect_FindById(int id);
Effect *FieldEffect_FindByKey2(int key);
int FieldEffect_FollowActor(Effect *a0, Actor *a1);
int FieldEffect_FollowActorAlways(Effect *a0, Actor *a1);
int FieldEffect_FollowObj(Effect *d, void *sArg);
Effect *FieldEffect_GetByActor(const char *name, int index);
Effect *FieldEffect_GetById(int id, int index);
int FieldEffect_IsVisible(void);
int FieldEffect_MoveParticles(void *mdl, int arg1);
int FieldEffect_PlaceOnBone(Effect *o, int arg1);
void FieldEffect_RemoveFinished(void);
void FieldEffect_SetScaleById(int id, float scale);
void FieldEffect_SetScaleByKey2(int key, float scale);
void FieldEffect_Spawn(int a);
void FieldEffect_SpawnAt(int a, Vec3WA *b);
void FieldEffect_SpawnWithAlpha(int n);
int FieldEffect_UpdateDistanceFade(void *o, int kind, float dist);
int FieldEffect_UpdateFadeRange(Effect *o, void *arg);
int FieldEffect_UpdateMode3(int x, float *p);
int FieldEffect_UpdateMode4(int x, float *p);
int FieldEffect_UpdateMode5(int x, float *p);
int FieldEffect_UpdateMode6(int x, float *p);
int FieldEffect_UpdateMode7(int x, float *p);
int FieldEffect_UpdateTimeScale(Effect *p0, void *p1Arg);
#ifdef __cplusplus
}
#endif

#endif
