#ifndef GAME_OFFSET_ANIM_FUNCS_H
#define GAME_OFFSET_ANIM_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void OffsetAnim_Init(void *anim, Addr keys);
void OffsetAnim_Interpolate(void *anim, float *out, void *keys, unsigned char stride, void *key, float ratio);
void OffsetAnim_Update(void *anim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
