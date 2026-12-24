#ifndef GAME_FIELD_EFFECT_FUNCS_H
#define GAME_FIELD_EFFECT_FUNCS_H

struct Actor;
struct Effect;
struct Vec3WA;

extern "C" {
void FieldEffect_Add(int a, int b, int c, int d);
int FieldEffect_Attach(Actor *actor, int b, int c, int d, float arg4);
void FieldEffect_Clear(int a, int b, int c, int d);
int FieldEffect_CountByActor(int a, int b, int c, int d);
int FieldEffect_CountById(int a, int b, int c, int d);
int FieldEffect_Delete(int a, int b, int c, int d);
void FieldEffect_DeleteById(int a, int b, int c, int d);
void FieldEffect_DeleteByKey2(int a, int b, int c, int d);
int FieldEffect_DeleteByTarget(int a, int b, int c, int d);
int FieldEffect_DeleteEventEffects(int a, int b, int c, int d);
void FieldEffect_DeleteFirstByActor(int a, int b, int c, int d);
void FieldEffect_FadeByRange(int a, int b, int c, int d);
int FieldEffect_FadeByRangeOnce(void);
int FieldEffect_FindById(int a, int b, int c, int d);
int FieldEffect_FindByKey2(int a, int b, int c, int d);
int FieldEffect_FollowActor(Effect *a0, Actor *a1);
int FieldEffect_FollowActorAlways(Effect *a0, Actor *a1);
int FieldEffect_FollowObj(Effect *d, void *sArg);
int FieldEffect_GetByActor(int a, int b, int c, int d);
int FieldEffect_GetById(int a, int b, int c, int d);
int FieldEffect_IsVisible(void);
int FieldEffect_MoveParticles(void *mdl, int arg1);
int FieldEffect_PlaceOnBone(Effect *o, int arg1);
void FieldEffect_RemoveFinished(int a, int b, int c, int d);
void FieldEffect_SetScaleById(float f, float arg1);
void FieldEffect_SetScaleByKey2(float f, float arg1);
int FieldEffect_Spawn(int a, int b, int c, int d);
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
}

#endif
