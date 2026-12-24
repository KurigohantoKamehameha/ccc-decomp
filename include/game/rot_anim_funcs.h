#ifndef GAME_ROT_ANIM_FUNCS_H
#define GAME_ROT_ANIM_FUNCS_H

typedef struct RotKeyAnim RotKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void RotAnim_Init(RotKeyAnim *rotKeyAnim, int e);
void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f);
void RotAnim_Update(RotKeyAnim *rotKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
