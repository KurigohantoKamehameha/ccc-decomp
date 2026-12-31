#ifndef GAME_EFFECT_CONTEXT_FUNCS_H
#define GAME_EFFECT_CONTEXT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Effect Effect;

#ifdef __cplusplus
extern "C" {
#endif
void EffectContext_BeginDraw(Effect *effect);
void EffectContext_BeginUpdate(Effect *effect);
void EffectContext_BeginUpdateStub(void);
void EffectContext_ClearCounters(void);
Addr EffectContext_GetEffect(void);
void *EffectContext_GetInverseView(void);
void *EffectContext_GetRotX(void);
void *EffectContext_GetRotY(void);
void *EffectContext_GetUprightRotation(void);
void EffectContext_Init(void);
void EffectContext_SetEffect(Addr effect);
void EffectContext_UpdateFrustum(void);
void EffectContext_UpdateInverse(void);
void EffectContext_UpdateWorldView(void);
#ifdef __cplusplus
bool EffectContext_IsOutsideView(float x, float y, float z, float radius);
}
#endif

#endif
