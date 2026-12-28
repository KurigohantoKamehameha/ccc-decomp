#ifndef GAME_SCALE_ANIM_FUNCS_H
#define GAME_SCALE_ANIM_FUNCS_H

typedef struct ScaleKeyAnim ScaleKeyAnim;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void ScaleAnim_Init(ScaleKeyAnim *scaleKeyAnim, int keys, int each);
void ScaleAnim_Interpolate(ScaleKeyAnim *scaleKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio);
void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int keys);
#ifdef __cplusplus
}
#endif

#endif
