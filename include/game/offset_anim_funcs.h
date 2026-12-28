#ifndef GAME_OFFSET_ANIM_FUNCS_H
#define GAME_OFFSET_ANIM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void OffsetAnim_Init(void *anim, int keys);
void OffsetAnim_Interpolate(void *anim, float *out, void *keys, unsigned char stride, void *key, float ratio);
void OffsetAnim_Update(void *anim, int keys);
#ifdef __cplusplus
}
#endif

#endif
