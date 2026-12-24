#ifndef GAME_EMITTER_RATE_ANIM_FUNCS_H
#define GAME_EMITTER_RATE_ANIM_FUNCS_H

typedef struct RateKeyAnim RateKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int p1);
void EmitterRateAnim_Update(RateKeyAnim *rateKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
