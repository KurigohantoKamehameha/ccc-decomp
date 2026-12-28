#ifndef GAME_ROT_ANIM_FUNCS_H
#define GAME_ROT_ANIM_FUNCS_H

typedef struct RotKeyAnim RotKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void RotAnim_Init(RotKeyAnim *rotKeyAnim, int keys);
void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio);
void RotAnim_Update(RotKeyAnim *rotKeyAnim, int keys);
#ifdef __cplusplus
}
#endif

#endif
