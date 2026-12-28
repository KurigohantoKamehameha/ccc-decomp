#ifndef GAME_FORCE_ANIM_FUNCS_H
#define GAME_FORCE_ANIM_FUNCS_H

typedef struct ForceKey ForceKey;
typedef struct ForceKeyAnim ForceKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void ForceAnim_Init(void *anim, void *keys);
void ForceAnim_Interpolate(ForceKeyAnim *forceKeyAnim, void *out, void *keys, unsigned char stride, ForceKey *forceKey, float ratio);
void ForceAnim_Update(ForceKeyAnim *forceKeyAnim, char *keys);
#ifdef __cplusplus
}
#endif

#endif
