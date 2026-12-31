#ifndef GAME_SCALE_ANIM_FUNCS_H
#define GAME_SCALE_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct ScaleKeyAnim ScaleKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, Addr keys, int each);
void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio);
void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
