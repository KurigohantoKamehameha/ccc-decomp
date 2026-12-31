#ifndef GAME_EMITTER_POS_ANIM_FUNCS_H
#define GAME_EMITTER_POS_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct PosKeyAnim PosKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int keys);
void EmitterPosAnim_Interpolate(PosKeyAnim *posKeyAnim, void *out, void *keys, unsigned char stride, void *current, float ratio);
void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
