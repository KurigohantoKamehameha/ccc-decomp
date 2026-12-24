#ifndef GAME_FIELD_EFFECT_FUNCS_H
#define GAME_FIELD_EFFECT_FUNCS_H

typedef struct Actor Actor;
typedef struct Effect Effect;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void FieldEffect_Add(int a);
int FieldEffect_Attach(Actor *actor, int b, int c, int d, float arg4);
void FieldEffect_Clear(void);
int FieldEffect_CountByActor(int a);
int FieldEffect_CountById(int a);
int FieldEffect_Delete(int a);
void FieldEffect_DeleteById(int a);
void FieldEffect_DeleteByKey2(int a);
int FieldEffect_DeleteByTarget(int a);
int FieldEffect_DeleteEventEffects(void);
void FieldEffect_DeleteFirstByActor(int a, int b);
void FieldEffect_FadeByRange(void);
int FieldEffect_FadeByRangeOnce(void);
int FieldEffect_FindById(int a);
int FieldEffect_FindByKey2(int a);
int FieldEffect_FollowActor(Effect *a0, Actor *a1);
int FieldEffect_FollowActorAlways(Effect *a0, Actor *a1);
int FieldEffect_FollowObj(Effect *d, void *sArg);
int FieldEffect_GetByActor(int a, int b);
int FieldEffect_GetById(int a, int b);
int FieldEffect_IsVisible(void);
int FieldEffect_MoveParticles(void *mdl, int arg1);
int FieldEffect_PlaceOnBone(Effect *o, int arg1);
void FieldEffect_RemoveFinished(void);
void FieldEffect_SetScaleById(float f, float arg1);
void FieldEffect_SetScaleByKey2(float f, float arg1);
int FieldEffect_Spawn(int a);
void FieldEffect_SpawnAt(int a, Vec3WA *b, int c, int d);
void FieldEffect_SpawnWithAlpha(int n);
int FieldEffect_UpdateDistanceFade(void *o, int kind, float dist);
int FieldEffect_UpdateFadeRange(Effect *o, void *arg, int arg2, int arg3);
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
