#ifndef GAME_EMITTER_RATE_ANIM_FUNCS_H
#define GAME_EMITTER_RATE_ANIM_FUNCS_H

struct RateKeyAnim;

extern "C" {
void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int p1);
void EmitterRateAnim_Update(RateKeyAnim *rateKeyAnim, int k);
}

#endif
