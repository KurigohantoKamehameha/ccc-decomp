#ifndef GAME_ROT_ANIM_FUNCS_H
#define GAME_ROT_ANIM_FUNCS_H

struct RotKeyAnim;
struct Vec3;

extern "C" {
void RotAnim_Init(RotKeyAnim *rotKeyAnim, int e);
void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f);
void RotAnim_Update(RotKeyAnim *rotKeyAnim, int k);
}

#endif
