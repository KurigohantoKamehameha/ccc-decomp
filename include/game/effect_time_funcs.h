#ifndef GAME_EFFECT_TIME_FUNCS_H
#define GAME_EFFECT_TIME_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
float EffectTime_GetParticleStep(void);
float EffectTime_GetStep(void);
int EffectTime_GetTag(void);
void EffectTime_SetKind(int kind);
void EffectTime_SetParticleStep(float step);
void EffectTime_SetStep(float step);
void EffectTime_SetTag(int tag);
#ifdef __cplusplus
}
#endif

#endif
