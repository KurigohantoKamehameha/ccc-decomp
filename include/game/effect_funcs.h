#ifndef GAME_EFFECT_FUNCS_H
#define GAME_EFFECT_FUNCS_H

typedef struct Effect Effect;
typedef struct EffectView EffectView;
typedef struct Vec2 Vec2;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Effect_AddLight(Effect *o, Vec3 *a, Vec3 *b, float f);
void Effect_ApplySpawnParams(Effect *a0);
int Effect_ClearTracks(Effect *p0);
void Effect_ClearTracksOf(EffectView *effectView, int b, int c, int d);
void Effect_CreateTracks(Effect *effect);
Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *v);
int Effect_Delete(Effect *p0);
void Effect_Draw(Effect *o);
void Effect_FreeTracks(Effect *effect);
float Effect_GetMaxLife(void *actorEffect);
int Effect_Init(Effect *p0);
unsigned int Effect_NeedsUnitMatrix(int param_1, int param_2);
void Effect_Release(Effect *effect);
void Effect_RequestEnd(Effect *s);
void Effect_ResetTransform(Effect *effect);
void Effect_SetMatrix(Effect *p0, void *p1);
int Effect_Setup(Effect *effect, int a, int b, int c, int d);
void Effect_Update(Effect *o, float dt);
void Effect_UpdateFlags(Effect *a0);
void Effect_UpdateMatrix(Effect *n);
#ifdef __cplusplus
}
#endif

#endif
