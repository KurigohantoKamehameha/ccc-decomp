#ifndef GAME_ROT_ANIM_FUNCS_H
#define GAME_ROT_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct RotKeyAnim RotKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void RotAnim_Init(RotKeyAnim *rotKeyAnim, Addr keys);
void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio);
void RotAnim_Update(RotKeyAnim *rotKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
