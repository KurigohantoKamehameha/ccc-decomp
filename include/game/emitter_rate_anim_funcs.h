#ifndef GAME_EMITTER_RATE_ANIM_FUNCS_H
#define GAME_EMITTER_RATE_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct RateKeyAnim RateKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterRateAnim_Init(RateKeyAnim *rateKeyAnim, int keys);
void EmitterRateAnim_Update(RateKeyAnim *rateKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
