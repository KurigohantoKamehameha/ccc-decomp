#ifndef GAME_EFFECT_TIME_FUNCS_H
#define GAME_EFFECT_TIME_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
float EffectTime_GetParticleStep(void);
float EffectTime_GetStep(void);
int EffectTime_GetTag(void);
void EffectTime_SetKind(int x);
void EffectTime_SetParticleStep(float x);
void EffectTime_SetStep(float x);
void EffectTime_SetTag(int x);
#ifdef __cplusplus
}
#endif

#endif
