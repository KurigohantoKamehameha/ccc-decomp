#ifndef GAME_EFFECT_CONTEXT_FUNCS_H
#define GAME_EFFECT_CONTEXT_FUNCS_H

struct Effect;

extern "C" {
void EffectContext_BeginDraw(Effect *effect);
void EffectContext_BeginUpdate(Effect *effect);
void EffectContext_BeginUpdateStub(void);
void EffectContext_ClearCounters(void);
int EffectContext_GetEffect(void);
void *EffectContext_GetInverseView(void);
void *EffectContext_GetRotX(void);
void *EffectContext_GetRotY(void);
void *EffectContext_GetWorldView(void);
void EffectContext_Init(void);
bool EffectContext_IsOutsideView(float x, float y, float z, float r);
void EffectContext_SetEffect(int p0);
void EffectContext_UpdateFrustum(void);
void EffectContext_UpdateInverse(void);
void EffectContext_UpdateWorldView(void);
}

#endif
