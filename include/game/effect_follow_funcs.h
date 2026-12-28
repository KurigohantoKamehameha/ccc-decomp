#ifndef GAME_EFFECT_FOLLOW_FUNCS_H
#define GAME_EFFECT_FOLLOW_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void EffectFollow_ClearTarget(void);
int EffectFollow_Init(void);
void EffectFollow_SetTarget(int target);
int EffectFollow_Update(void *effect);
#ifdef __cplusplus
}
#endif

#endif
