#ifndef GAME_SPEED_ANIM_FUNCS_H
#define GAME_SPEED_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct SpeedKeyAnim SpeedKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, Addr keys);
void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *out, void *keys, unsigned char stride, void *key, float ratio);
void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
