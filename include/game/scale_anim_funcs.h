#ifndef GAME_SCALE_ANIM_FUNCS_H
#define GAME_SCALE_ANIM_FUNCS_H

struct ScaleKeyAnim;
struct Vec3;

extern "C" {
void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int e, int each);
void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f);
void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int k);
}

#endif
