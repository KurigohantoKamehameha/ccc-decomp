#ifndef GAME_EFFECT_FUNCS_H
#define GAME_EFFECT_FUNCS_H

#include "game/addr.h"

typedef struct Effect Effect;
typedef struct EffectView EffectView;
typedef struct Vec2 Vec2;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Effect_AddLight(Effect *effect, Vec3 *position, Vec3 *color, float radiusSquared);
void Effect_ApplySpawnParams(Effect *effect);
Addr Effect_ClearTracks(Effect *effect);
void Effect_ClearTracksOf(EffectView *effectView);
void Effect_CreateTracks(Effect *effect);
Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *range);
void Effect_Delete(Effect *effect);
void Effect_Draw(Effect *effect);
void Effect_FreeTracks(Effect *effect);
float Effect_GetMaxLife(Effect *effect);
Addr Effect_Init(Effect *effect);
unsigned int Effect_NeedsUnitMatrix(int id, int kind);
void Effect_Release(Effect *effect);
void Effect_RequestEnd(Effect *effect);
void Effect_ResetTransform(Effect *effect);
void Effect_SetMatrix(Effect *effect, void *matrix);
int Effect_Setup(Effect *effect, Addr data, Addr list, Addr id, int flag);
void Effect_Update(Effect *effect, float dt);
void Effect_UpdateFlags(Effect *effect);
void Effect_UpdateMatrix(Effect *effect);
#ifdef __cplusplus
}
#endif

#endif
