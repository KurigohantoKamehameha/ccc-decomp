#ifndef GAME_EFFECT_FOLLOW_FUNCS_H
#define GAME_EFFECT_FOLLOW_FUNCS_H

extern "C" {
void EffectFollow_ClearTarget(void);
int EffectFollow_Init(void);
void EffectFollow_SetTarget(int x);
int EffectFollow_Update(void *eff);
}

#endif
