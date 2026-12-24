#ifndef GAME_SCALE_ANIM_FUNCS_H
#define GAME_SCALE_ANIM_FUNCS_H

typedef struct ScaleKeyAnim ScaleKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int e, int each);
void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f);
void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
